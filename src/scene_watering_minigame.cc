#include "config.h"
#include "constants/animations.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "scene_minigames.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "scene_watering_minigame.hh"
#include "harvest_sprite.hh"
#include "harvest_sprite_minigame_graphics.hh"
#include "hardware_input.hh"
#include <string.h>
#include <stddef.h>
#include "gbaio.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include "decimal_text.hh"
#include "hardware_dma_queue.hh"
#include "hardware_display_state.hh"
#include "hardware_context.hh"
#include "thumb_register_scope.h"

#ifdef UNIFY_REGIONS
#include FOMT_TEXT_INCLUDE(scene_watering_minigame_2.cc)
#endif

extern HarvestSpriteInstructionPortraitOrder const gWateringInstructionPortraitOrder;

HarvestSpriteWateringCore::HarvestSpriteWateringCore(HarvestSpriteWateringSetup const & setup)
    : HardwareContext(),
      ui_state(new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      start_banner_archive(new IndexedResourceArchive(&gMinigameStartBannerArchive)),
      pause_banner_archive(new IndexedResourceArchive(&gMinigamePauseBannerArchive)),
      golden_swirl_archive(new IndexedResourceArchive(&gMinigameGoldenSwirlArchive)),
      actor_archive(new IndexedResourceArchive(&gActorIndexedResourceArchive)),
      soil_tile_archive(new IndexedResourceArchive(&gWateringMinigameSoilTileArchive)),
      seedling_archive(new IndexedResourceArchive(&gWateringMinigameSeedlingArchive)),
      emotion_bubble_archive(new IndexedResourceArchive(&gCharacterEmotionBubbleArchive)),
      clear_banner_archive(new IndexedResourceArchive(&gMinigameClearBannerArchive)),
      miss_banner_archive(new IndexedResourceArchive(&gMinigameMissBannerArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state))),
      round_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      golden_swirl_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      player_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      actor_shadow_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      cell_effect_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      soil_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      seedling_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      emotion_bubble_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_actor_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_seedling_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_emotion_bubble_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      music_player_0(0),
      music_player_1(1),
      music_player_2(2),
      music_player_3(3),
      music_player_4(4),
      score(0),
      sprite_variant(setup.sprite_variant),
      experience(setup.experience)
{
}

bool HarvestSpriteWateringCore::Succeeded()
{
    return succeeded;
}

extern "C" void LoadWateringMinigameGraphics(HarvestSpriteWateringCore * core);
extern "C" void InitializeWateringMinigameDisplay(HarvestSpriteWateringCore * core);
extern "C" void DrawWateringMinigameFrame(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameInstructions(HarvestSpriteWateringCore * core);
extern "C" void ShowWateringMinigameTargetScore(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameDemonstration(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameRound(HarvestSpriteWateringCore * core);
extern "C" void RunWateringMinigameTimeUp(HarvestSpriteWateringCore * core);
extern "C" void ShowWateringMinigameResults(HarvestSpriteWateringCore * core);

SceneTransitionOwner HarvestSpriteWateringCore::Run()
{
    PrepareDisplay();
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);
    blend.object->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    ConfigureDifficulty();
    ResetState();
    LoadWateringMinigameGraphics(this);
    InitializeWateringMinigameDisplay(this);
    music_player_0.Start(AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
    while (phase != WATERING_EXIT) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case WATERING_INSTRUCTIONS:
            RunWateringMinigameInstructions(this);
            break;
        case WATERING_TARGET_SCORE:
            ShowWateringMinigameTargetScore(this);
            break;
        case WATERING_DEMONSTRATION:
            RunWateringMinigameDemonstration(this);
            break;
        case WATERING_ROUND_SETUP:
            PrepareRound();
            break;
        case WATERING_PLAYING:
            RunWateringMinigameRound(this);
            break;
        case WATERING_TIME_UP:
            RunWateringMinigameTimeUp(this);
            break;
        case WATERING_RESULTS:
            ShowWateringMinigameResults(this);
            break;
        }
    }
    if (!blend.object->IsLinked()) {
        {
            HardwareBlendObject & fade = *blend.object;
            i16 step = BLEND_STEP_NORMAL;
            fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
        }
        GetHardwareCommandList(&this->state)->Append(blend.object);
    }
    while (blend.IsQueued()) {
        GameSceneTalkWindowOwner const & window_owner = ui_state;
        HardwareMusicPlayerSlot & music = music_player_1;
        UpdateHardwareFrame(this);
        UiStateOwner * window = window_owner.Get();
        HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
        window->Update(input, sprites, display, commands, interrupts, &music);
        DrawWateringMinigameFrame(this);
    }
    return SceneTransitionOwner();
}

void HarvestSpriteWateringCore::PrepareDisplay()
{
    EnableHardwareForcedBlank(this);
}

EC void ResetWateringMinigameTiles(HarvestSpriteWateringCore * core)
{
    core->tiles.timer.Reset(3);
    core->tiles.round_banner.Reset(6);
    core->tiles.cell_effect.Reset(3);
    core->tiles.seedlings.Reset(2);
    core->tiles.soil.Reset(2);
    core->tiles.golden_swirl.Reset(5);
    core->tiles.emotion_bubble.Reset(2);
    core->tiles.player.Reset(3);
    core->tiles.actor_shadow.Reset(2);
    core->tiles.result_banner.Reset(6);
    core->tiles.result_score.Reset(5);
    core->tiles.result_actor.Reset(3);
}

extern "C" void LoadWateringMinigameGraphics(HarvestSpriteWateringCore * core)
{
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    Unpack(gWateringMinigameBg2TilemapLz, BG_SCREEN_BLOCKS[31]);
    Unpack(gWateringMinigameBg1TilemapLz, BG_SCREEN_BLOCKS[30]);
    Unpack(gWateringMinigameBgTilesLz, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gWateringMinigameBgPalettes, BG_PLTT_BANKS[1], BG_PLTT_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
}

extern "C" void InitializeWateringMinigameDisplay(HarvestSpriteWateringCore * core)
{
    i32 row, column, index;

    CopyHardwareDma3(gUiSharedPalette, OBJ_PLTT_BANKS[11],
        PLTT_SIZE_4BPP);
    ResetWateringMinigameTiles(core);

    volatile u16 * timer_palette = &OBJ_PLTT_BANKS[2][5];
    *timer_palette++ = static_cast<volatile u16 &>(OBJ_PLTT_BANKS[11][1]);
    *timer_palette++ = static_cast<volatile u16 &>(OBJ_PLTT_BANKS[11][2]);
    *timer_palette++ = RGB(31, 0, 0);
    *timer_palette = RGB(30, 26, 25);
    FillHardwareDma3(0, &core->timer_sprite, sizeof(core->timer_sprite));

    char countdown_text[3 * MENU_DIGIT_WIDTH + 1];
    FormatMenuDecimal(core->seconds_remaining, countdown_text, 0);
    const u32 timer_x = 216 - 8 * MENU_DIGIT_WIDTH;
    timer_palette = OBJ_PLTT_BANKS[2];
    *timer_palette++ = RGB(0, 31, 0);
    *timer_palette++ = RGB(3, 24, 0);
    *timer_palette++ = RGB(21, 24, 19);
    *timer_palette++ = RGB(31, 31, 31);
    *timer_palette = RGB(24, 23, 20);

    core->timer_tiles.Clear();
    core->timer_tiles.DrawStringExt(0, 0, countdown_text, 0, 1);
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->timer_tiles.TileData(),
        core->tiles.timer.GetTileIndex(), 0, core->timer_tiles.TileBytes());
    core->timer_sprite = InitializeMosaicSpriteOam(timer_x, 8,
        core->tiles.timer.GetTileIndex(), 2, 0, ST_OAM_SIZE_2, ST_OAM_H_RECTANGLE);

    core->round_banner_handle = new IndexedResourceHandle(core->start_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->round_banner_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->round_banner_handle.Get(), 0);
    core->round_banner_parameters->x = 64;
    core->round_banner_parameters->y = 64;
    core->round_banner_parameters->tile_offset = core->tiles.round_banner.GetTileIndex();
    core->round_banner_parameters->palette_offset = WATERING_ROUND_BANNER_PALETTE;
    core->round_banner_parameters->mosaic = 1;
    core->round_banner_group = core->round_banner_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, 3);

    core->golden_swirl_handle = new IndexedResourceHandle(core->golden_swirl_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->golden_swirl_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->golden_swirl_handle.Get(), 0);
    core->golden_swirl_parameters->x = 192;
    core->golden_swirl_parameters->y = 0;
    core->golden_swirl_parameters->tile_offset = core->tiles.golden_swirl.GetTileIndex();
    core->golden_swirl_parameters->palette_offset = WATERING_GOLDEN_SWIRL_PALETTE;
    core->golden_swirl_parameters->priority = 1;
    core->golden_swirl_parameters->mosaic = 1;
    core->golden_swirl_group = core->golden_swirl_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->golden_swirl_group, core->tiles.golden_swirl, WATERING_GOLDEN_SWIRL_PALETTE);

    core->emotion_bubble_handle = new IndexedResourceHandle(core->emotion_bubble_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->emotion_bubble_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->emotion_bubble_handle.Get(), 6);
    core->emotion_bubble_parameters->tile_offset = core->tiles.emotion_bubble.GetTileIndex();
    core->emotion_bubble_parameters->palette_offset = WATERING_EMOTION_PALETTE;
    core->emotion_bubble_parameters->mosaic = 1;
    core->emotion_bubble_group = core->emotion_bubble_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->emotion_bubble_group, core->tiles.emotion_bubble, WATERING_EMOTION_PALETTE);

    core->player_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    IndexedResourceSpriteParameters * actor = new IndexedResourceSpriteParameters;
    core->player_parameters = actor;
    actor->x = core->sprite_x;
    actor->y = core->sprite_y;
    actor->tile_offset = core->tiles.player.GetTileIndex();
    core->player_parameters->palette_offset = WATERING_PLAYER_PALETTE;
    core->player_parameters->priority = 1;
    core->player_parameters->mosaic = 1;

    core->actor_shadow_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->actor_shadow_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->actor_shadow_handle.Get(), ANIMATION_SHADOW_SMALL_ANIMAL);
    core->actor_shadow_parameters->tile_offset = core->tiles.actor_shadow.GetTileIndex();
    core->actor_shadow_parameters->palette_offset = WATERING_SHADOW_PALETTE;
    core->actor_shadow_parameters->priority = 1;
    core->actor_shadow_parameters->mosaic = 1;
    core->actor_shadow_group = core->actor_shadow_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->actor_shadow_group, core->tiles.actor_shadow, WATERING_SHADOW_PALETTE);

    core->cell_effect_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->cell_effect_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->cell_effect_handle.Get(),
        ANIMATION_STAID_WORK_EFFECT + core->sprite_variant * SPRITE_GAME_ANIMATION_STRIDE);
    core->cell_effect_parameters->x = core->sprite_x;
    core->cell_effect_parameters->y = core->sprite_y;
    core->cell_effect_parameters->tile_offset = core->tiles.cell_effect.GetTileIndex();
    core->cell_effect_parameters->palette_offset = WATERING_CELL_EFFECT_PALETTE;
    core->cell_effect_parameters->priority = 1;
    core->cell_effect_parameters->mosaic = 1;

    IndexedResourceHandle * foreground_cells = new IndexedResourceHandle(core->seedling_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->seedling_handle = foreground_cells;
    ResolveIndexedResourceHandle(foreground_cells, 0);
    for (row = 0; row < HarvestSpriteWateringCore::GRID_WIDTH; ++row) {
        ObjTileCollectionEntry const * row_tiles;
        for (column = 0; column < HarvestSpriteWateringCore::GRID_WIDTH; ++column) {
            index = row * HarvestSpriteWateringCore::GRID_WIDTH + column;
            core->seedling_parameters[index] = new IndexedResourceSpriteParameters;
            core->seedling_parameters[index]->x = 80 + column * 16;
            core->seedling_parameters[index]->y = 40 + row * 16;
            IndexedResourceSpriteParameters * cell = core->seedling_parameters[index].Get();
            row_tiles = &core->tiles.seedlings;
            cell->tile_offset = row_tiles->GetTileIndex();
            core->seedling_parameters[index]->palette_offset = WATERING_SEEDLING_PALETTE;
            core->seedling_parameters[index]->priority = 1;
            core->seedling_parameters[index]->mosaic = 1;
        }
        core->seedling_group = core->seedling_handle->GetGroupData();
        UPLOAD_MINIGAME_GROUP(&core->state, core->seedling_group, *row_tiles, WATERING_SEEDLING_PALETTE);
    }

    IndexedResourceHandle * background_cells = new IndexedResourceHandle(core->soil_tile_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->soil_handle = background_cells;
    ResolveIndexedResourceHandle(background_cells, 0);
    for (row = 0; row < HarvestSpriteWateringCore::GRID_WIDTH; ++row) {
        ObjTileCollectionEntry const * row_tiles;
        for (column = 0; column < HarvestSpriteWateringCore::GRID_WIDTH; ++column) {
            index = row * HarvestSpriteWateringCore::GRID_WIDTH + column;
            core->soil_parameters[index] = new IndexedResourceSpriteParameters;
            core->soil_parameters[index]->x = 80 + column * 16;
            core->soil_parameters[index]->y = 40 + row * 16;
            IndexedResourceSpriteParameters * cell = core->soil_parameters[index].Get();
            row_tiles = &core->tiles.soil;
            cell->tile_offset = row_tiles->GetTileIndex();
            core->soil_parameters[index]->palette_offset = WATERING_SOIL_PALETTE;
            core->soil_parameters[index]->priority = 1;
            core->soil_parameters[index]->mosaic = 1;
        }
        core->soil_group = core->soil_handle->GetGroupData();
        UPLOAD_MINIGAME_GROUP(&core->state, core->soil_group, *row_tiles, WATERING_SOIL_PALETTE);
    }
}

extern "C" u16 GetWateringSpriteResourceIndex(HarvestSpriteWateringCore * core);

extern "C" void DrawWateringMinigameFrame(HarvestSpriteWateringCore * core)
{
    if (core->show_score_summary) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->result_actor_group.sprites.Data(),
            core->result_actor_group.sprites.Count(), core->result_actor_parameters.Get());
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->result_seedling_group.sprites.Data(),
            core->result_seedling_group.sprites.Count(), core->result_seedling_parameters.Get());
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->result_emotion_bubble_group.sprites.Data(),
            core->result_emotion_bubble_group.sprites.Count(), core->result_emotion_bubble_parameters.Get());
        for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->result_sprites)); ++i)
            GetHardwareSpriteBuffer(&core->state)->AppendSprite(core->result_sprites[i]);
    }

    DrawMinigameTimer(core);

    u32 phase = core->phase;
    if ((phase == WATERING_PLAYING && core->animations_paused == SPRITE_GAME_PAUSED)
        || (phase == WATERING_ROUND_SETUP && core->demonstration_state != WATERING_FADE_OUT))
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->round_banner_group.sprites.Data(),
            core->round_banner_group.sprites.Count(), core->round_banner_parameters.Get());
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->golden_swirl_group.sprites.Data(),
        core->golden_swirl_group.sprites.Count(), core->golden_swirl_parameters.Get());
    if (core->show_result_banner)
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->result_banner_group.sprites.Data(),
            core->result_banner_group.sprites.Count(), core->result_banner_parameters.Get());

    if (core->motion_state == HarvestSpriteWateringCore::MOTION_WATER_MISS) {
        core->emotion_bubble_parameters->x = core->sprite_x - 8;
        core->emotion_bubble_parameters->y = core->sprite_y - 32;
        {
            IndexedResourceUpdateResult update = UpdateIndexedResourceHandle(core->emotion_bubble_handle.Get());
            if (update.flags.group_changed) {
                if (update.flags.wrapped)
                    core->emotion_bubble_handle->SetPlaybackStep(0);
                core->emotion_bubble_group = core->emotion_bubble_handle->GetGroupData();
                UPLOAD_MINIGAME_GROUP(&core->state, core->emotion_bubble_group,
                    core->tiles.emotion_bubble, WATERING_EMOTION_PALETTE);
            }
        }
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->emotion_bubble_group.sprites.Data(),
            core->emotion_bubble_group.sprites.Count(), core->emotion_bubble_parameters.Get());
    }

    if (core->show_cell_effect) {
        u32 effect_phase = core->phase;
        if (effect_phase != WATERING_DEMONSTRATION && effect_phase != WATERING_INSTRUCTIONS) {
            core->cell_effect_parameters->x = core->sprite_x;
            core->cell_effect_parameters->y = core->sprite_y + 15;
        } else {
            core->cell_effect_parameters->x = core->cell_effect_x;
            core->cell_effect_parameters->y = core->cell_effect_y;
        }
        {
            SmartPtr<IndexedResourceHandle> & handle = core->cell_effect_handle;
            if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
                core->cell_effect_group = handle->GetGroupData();
                UPLOAD_MINIGAME_GROUP(&core->state, core->cell_effect_group,
                    core->tiles.cell_effect, WATERING_CELL_EFFECT_PALETTE);
            }
        }
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->cell_effect_group.sprites.Data(),
            core->cell_effect_group.sprites.Count(), core->cell_effect_parameters.Get());
    }

    core->player_parameters->x = core->sprite_x;
    core->player_parameters->y = core->sprite_y;
    if (core->direction_changed) {
        IndexedResourceHandle * handle = core->player_handle.Get();
        u16 index = GetWateringSpriteResourceIndex(core);
        ResolveIndexedResourceHandle(handle, index);
        core->direction_changed = 0;
    }
    {
        SmartPtr<IndexedResourceHandle> & handle = core->player_handle;
        if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
            core->player_group = handle->GetGroupData();
            UPLOAD_MINIGAME_GROUP(&core->state, core->player_group,
                core->tiles.player, WATERING_PLAYER_PALETTE);
        }
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->player_group.sprites.Data(),
        core->player_group.sprites.Count(), core->player_parameters.Get());

    {
        SmartPtr<IndexedResourceSpriteParameters> const * cell = core->seedling_parameters;
        u8 const * sparkling = &core->cell_animations[0].sparkling;
        i32 remaining = ARRAY_COUNT(core->cell_animations) - 1;
        do {
            if (*sparkling)
                DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                    core->seedling_group.sprites.Data(),
                    core->seedling_group.sprites.Count(), cell->Get());
            ++cell;
            sparkling += sizeof(WateringMinigameCellAnimationState);
            // Keep the countdown in the original low register around each draw.
            THUMB_REGISTER_SCOPE(2, --remaining);
        } while (remaining >= 0);
    }
    if (core->show_actor_shadow) {
        core->actor_shadow_parameters->x = core->sprite_x;
        core->actor_shadow_parameters->y = core->sprite_y;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->actor_shadow_group.sprites.Data(),
            core->actor_shadow_group.sprites.Count(), core->actor_shadow_parameters.Get());
    }
    {
        SmartPtr<IndexedResourceSpriteParameters> const * cell = core->soil_parameters;
        WateringMinigameCellAnimationState const * animation = core->cell_animations;
        i32 remaining = ARRAY_COUNT(core->cell_animations) - 1;
        do {
            if (animation->watered)
                DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                    core->soil_group.sprites.Data(),
                    core->soil_group.sprites.Count(), cell->Get());
            ++cell;
            ++animation;
            // Keep the countdown in the original low register around each draw.
            THUMB_REGISTER_SCOPE(2, --remaining);
        } while (remaining >= 0);
    }
}

struct WateringMinigameDifficulty {
    u8 reveal_interval;
    u8 plant_count;
    u16 finish_wait;
};

extern WateringMinigameDifficulty const gWateringMinigameDifficulties[SPRITE_GAME_LEVEL_COUNT] ALIGN(4) = {
    { 60,  3, 120 },
    { 60,  4, 120 },
    { 50,  5,  90 },
    { 50,  6,  90 },
    { 40,  7,  60 },
    { 40,  8,  60 },
    { 30,  9,  30 },
    { 30, 10,  30 },
};

extern "C" void UpdateWateringCountdown(HarvestSpriteWateringCore * core, i32 frame)
{
    if (frame == 60) {
        --core->seconds_remaining;
        if (core->seconds_remaining == 9)
            core->music_player_0.SetTempo(384);
        char text[3 * MENU_DIGIT_WIDTH + 1];
        FormatMenuDecimal(core->seconds_remaining, text, 0);
        if (core->seconds_remaining <= 9) {
#if MENU_DIGIT_WIDTH == 2
            char const zero[] = "０";
            text[2] = text[0];
            text[3] = text[1];
            text[0] = zero[0];
            text[1] = zero[1];
#elif MENU_DIGIT_WIDTH == 1
            char const zero[] = "0";
            text[1] = text[0];
            text[0] = zero[0];
#endif
        }
        core->timer_tiles.Clear();
        if (core->seconds_remaining > 9) {
            core->timer_tiles.DrawStringExt(0, 0, text, 0, 1);
        } else {
            core->timer_tiles.DrawStringExt(0, 0, text, 0, 3);
        }
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->timer_tiles.tiles, OBJ_VRAM_TILES[core->tiles.timer.GetTileIndex()],
            core->timer_tiles.TileBytes());
        if (core->seconds_remaining == 0) {
            core->watered_count = 0;
            core->phase = WATERING_TIME_UP;
            core->music_player_0.SetTempo(256);
            core->music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
        }
    }
}

void HarvestSpriteWateringCore::ConfigureDifficulty()
{
    HarvestSpriteInstructionPortraitOrder order = gWateringInstructionPortraitOrder;
    instruction_portrait_index = order.by_sprite_variant[sprite_variant];
    if (experience < SPRITE_GAME_LEVEL_2_MIN_WINS)
        difficulty_index = 0;
    else if (experience >= SPRITE_GAME_LEVEL_2_MIN_WINS && experience < SPRITE_GAME_LEVEL_3_MIN_WINS)
        difficulty_index = 1;
    else if (experience >= SPRITE_GAME_LEVEL_3_MIN_WINS && experience < SPRITE_GAME_LEVEL_4_MIN_WINS)
        difficulty_index = 2;
    else if (experience >= SPRITE_GAME_LEVEL_4_MIN_WINS && experience < SPRITE_GAME_LEVEL_5_MIN_WINS)
        difficulty_index = 3;
    else if (experience >= SPRITE_GAME_LEVEL_5_MIN_WINS && experience < SPRITE_GAME_LEVEL_6_MIN_WINS)
        difficulty_index = 4;
    else if (experience >= SPRITE_GAME_LEVEL_6_MIN_WINS && experience < SPRITE_GAME_LEVEL_7_MIN_WINS)
        difficulty_index = 5;
    else if (experience >= SPRITE_GAME_LEVEL_7_MIN_WINS && experience < SPRITE_GAME_LEVEL_8_MIN_WINS)
        difficulty_index = 6;
    else
        difficulty_index = 7;
    target_score = gWateringMinigameDifficulties[difficulty_index].plant_count * 3;
}

void HarvestSpriteWateringCore::ResetState()
{
    motion_state = MOTION_IDLE_UP;
    direction_changed = 1;
    show_cell_effect = 0;
    phase = WATERING_INSTRUCTIONS;
    animations_paused = SPRITE_GAME_RUNNING;
    demonstration_state = WATERING_REVEAL_CELLS;
    result_phase = SPRITE_GAME_BEFORE_SUMMARY;
    round_index = 0;
    input_enabled = 1;
    watering_order_broken = 0;
    succeeded = 0;
    show_score_summary = 0;
    show_actor_shadow = 1;
    show_result_banner = 0;
    ordered_watering_count = 0;
    watering_attempt_count = 0;
    total_watering_attempt_count = 0;
    mistake_count = 0;
    miss_frame = 0;
    watering_frame = 0;
    sprite_x = 120;
    sprite_y = 152;
    cursor_row = 0;
    cursor_column = 0;
    cell_offset_y = 0;
    cell_offset_x = 0;
    seconds_remaining = WATERING_ROUND_SECONDS;
    cell_effect_y = 0;
    cell_effect_x = 0;
    watered_count = 0;
}

extern "C" u16 GetWateringInstructionPortrait(HarvestSpriteWateringCore * core);

static inline void ClearWateringInstructionCells(HarvestSpriteWateringCore * core)
{
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->cell_animations)); ++i) {
        WateringMinigameCellAnimationState & cell = core->cell_animations[i];
        cell.watered = 0;
        cell.sparkling = 0;
    }
}

static inline void PointAtWateringInstructionCell(HarvestSpriteWateringCore * core, u8 cell)
{
    core->cell_effect_x = core->GetCellPosition(cell).x + 8;
    core->cell_effect_y = core->GetCellPosition(cell).y + 24;
}

// The fade-out sign test keeps the link load in r0 before setting next_frame.
extern "C" void RunWateringMinigameInstructions(HarvestSpriteWateringCore * core)
{
    typedef HarvestSpriteWateringCore Watering;
    i32 page = WATERING_LESSON_ASK_FOR_INSTRUCTIONS;
    i32 frame = 0;
    i32 action_frame = 0;
    i32 show_basic = 0;
    i32 basic_done = 0;
    i32 show_ordered = 0;
    i32 ordered_done = 0;
    i32 show_mistakes = 0;
    i32 mistakes_done = 0;

    ClearWateringInstructionCells(core);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    UiStateOwner * window = core->ui_state.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    window->Update(&hardware->input, sprites, display, commands, interrupts, music);

    window = core->ui_state.Get();
    window->ShowPortrait(GetWateringInstructionPortrait(core));

    while (core->phase == WATERING_INSTRUCTIONS) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        GameSceneTalkWindowOwner const & owner = core->ui_state;
        i32 previous_state = owner->GetState();
        UiStateOwner * window = owner.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music)) {
        case UI_WINDOW_HIDDEN:
            if (page == WATERING_LESSON_START_GAME) {
                core->phase = WATERING_TARGET_SCORE;
            } else if (page == WATERING_LESSON_MISTAKE_DEMO) {
                show_mistakes = 1;
                if (mistakes_done) {
                    OpenUiWindow(core->ui_state.Get());
                    page = WATERING_LESSON_ASK_TO_REPEAT;
                    frame = 0;
                    core->ResetState();
                    ClearWateringInstructionCells(core);
                    if (!core->blend.IsQueued()) {
                        core->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&core->state)->Append(core->blend.object);
                    }
                    while (core->blend.IsQueued())
                        UpdateHardwareFrame(core);
                    HardwareBlendObject * fade = core->blend.object;
                    i16 step = BLEND_STEP_NORMAL;
                    fade->Begin(step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&core->state)->Append(core->blend.object);
                }
            } else if (page == WATERING_LESSON_ORDERED_WATERING) {
                show_ordered = 1;
                if (ordered_done) {
                    OpenUiWindow(core->ui_state.Get());
                    page = WATERING_LESSON_MISTAKE_DEMO;
                    frame = 0;
                }
            } else if (page == WATERING_LESSON_BASIC_WATERING) {
                show_basic = 1;
                if (basic_done) {
                    OpenUiWindow(core->ui_state.Get());
                    page = WATERING_LESSON_ORDERED_WATERING;
                    frame = 0;
                }
            } else {
                OpenUiWindow(core->ui_state.Get());
                if (page != WATERING_LESSON_ASK_FOR_INSTRUCTIONS && page != WATERING_LESSON_ASK_TO_REPEAT)
                    ++page;
            }
            break;
        case UI_WINDOW_READY:
            switch (previous_state) {
            default:
                CloseUiWindow(core->ui_state.Get());
                break;
            case UI_WINDOW_OPENING:
                switch (page) {
                case WATERING_LESSON_ASK_FOR_INSTRUCTIONS:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_ExplanationQuestion,
                        gText_HarvestSpriteMiniGame_Watering_Yes,
                        gText_HarvestSpriteMiniGame_Watering_No, nullptr, nullptr, nullptr);
                    break;
                case WATERING_LESSON_INTRODUCTION:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_Introduction);
                    break;
                case WATERING_LESSON_BASIC_WATERING:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_Instructions);
                    break;
                case WATERING_LESSON_ORDERED_WATERING:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_SuccessInstructions);
                    break;
                case WATERING_LESSON_MISTAKE_DEMO:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_MistakeWarning);
                    break;
                case WATERING_LESSON_ASK_TO_REPEAT:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_UnderstandQuestion,
                        gText_HarvestSpriteMiniGame_Watering_UnderstandYes,
                        gText_HarvestSpriteMiniGame_Watering_UnderstandAgain, nullptr, nullptr, nullptr);
                    break;
                case WATERING_LESSON_START_GAME:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Watering_Start);
                    break;
                }
                break;
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
                break;
            case UI_WINDOW_CHOICES: {
                i32 choice = core->ui_state->GetChoiceResult();
                switch (choice) {
                case CHOICE_OPTION_1:
                    if (page == WATERING_LESSON_ASK_FOR_INSTRUCTIONS)
                        page = WATERING_LESSON_INTRO_TRANSITION;
                    else if (page == WATERING_LESSON_ASK_TO_REPEAT)
                        page = WATERING_LESSON_START_TRANSITION;
                    break;
                case CHOICE_OPTION_2:
                    if (page == WATERING_LESSON_ASK_FOR_INSTRUCTIONS) {
                        page = WATERING_LESSON_START_TRANSITION;
                    } else if (page == WATERING_LESSON_ASK_TO_REPEAT) {
                        page = WATERING_LESSON_INTRO_TRANSITION;
                        frame = 0;
                        show_basic = 0;
                        basic_done = 0;
                        show_ordered = 0;
                        ordered_done = 0;
                        show_mistakes = 0;
                        mistakes_done = 0;
                    }
                    break;
                }
                break;
            }
            }
            break;
        case UI_WINDOW_OPENING:
        case UI_WINDOW_CLOSING:
        case UI_WINDOW_PRINTING:
        case UI_WINDOW_WAITING:
        case UI_WINDOW_CHOICES:
            break;
        }

        i32 next_frame;

        switch (page) {
        case WATERING_LESSON_BASIC_WATERING:
            if (!show_basic)
                break;
            if (frame == 0) {
                core->show_cell_effect = 1;
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                PointAtWateringInstructionCell(core, 1);
                next_frame = 1;
            } else if (frame == 20) {
                core->cell_animations[1].watered = 1;
                next_frame = 21;
            } else if (frame == 30) {
                core->show_cell_effect = 1;
                PointAtWateringInstructionCell(core, 23);
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                next_frame = 31;
            } else if (frame == 50) {
                core->cell_animations[23].watered = 1;
                next_frame = 51;
            } else if (frame == 60) {
                core->show_cell_effect = 0;
                core->cell_animations[1].watered = 0;
                core->cell_animations[23].watered = 0;
                RESTART_WATERING_PREVIEW(core, basic, next_frame, 61);
            } else {
                // Keep the fallback tick in its own register scope until a motion branch advances the frame.
                i32 step;
                do {
                    step = 1;
                } while (0);
                next_frame = frame + step;
                if (frame > 60) {
                    switch (core->motion_state) {
                    case Watering::MOTION_IDLE_LEFT:
                        core->watering_motion_state = Watering::MOTION_IDLE_UP;
                        core->motion_state = Watering::MOTION_WATER;
                        core->direction_changed = 1;
                        core->sprite_y -= 10;
                        core->show_cell_effect = 1;
                        core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        PointAtWateringInstructionCell(core, 1);
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_IDLE_UP:
                        core->motion_state = Watering::MOTION_RIGHT;
                        core->direction_changed = 1;
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_IDLE_DOWN:
                        core->watering_motion_state = Watering::MOTION_UP;
                        core->motion_state = Watering::MOTION_WATER;
                        core->direction_changed = 1;
                        core->sprite_y -= 10;
                        core->show_cell_effect = 1;
                        core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        PointAtWateringInstructionCell(core, 23);
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_LEFT: {
                        u8 position = --core->sprite_x;
                        next_frame = frame + 1;
                        if (position == 104) {
                            core->motion_state = Watering::MOTION_IDLE_LEFT;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_RIGHT: {
                        u8 position = ++core->sprite_x;
                        next_frame = frame + 1;
                        if (position == 136) {
                            core->motion_state = Watering::MOTION_DOWN;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_UP: {
                        u8 position = --core->sprite_y;
                        next_frame = frame + 1;
                        if (position == 49) {
                            core->motion_state = Watering::MOTION_LEFT;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_DOWN: {
                        u8 position = ++core->sprite_y;
                        next_frame = frame + 1;
                        if (position == 113) {
                            core->motion_state = Watering::MOTION_IDLE_DOWN;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_WATER:
                        ++action_frame;
                        if (action_frame == 20) {
                            i32 resume_motion = core->watering_motion_state;
                            if (resume_motion == Watering::MOTION_UP) {
                                core->cell_animations[23].watered = 1;
                                next_frame = frame + 1;
                            } else {
                                next_frame = frame + 1;
                                if (resume_motion == Watering::MOTION_IDLE_UP)
                                    core->cell_animations[1].watered = 1;
                            }
                        } else {
                            next_frame = frame + 1;
                            if (action_frame == 60) {
                                action_frame = 0;
                                core->show_cell_effect = 0;
                                core->motion_state = core->watering_motion_state;
                                core->direction_changed = 1;
                                core->sprite_y += 10;
                                if (core->watering_motion_state == Watering::MOTION_IDLE_UP) {
                                    basic_done = 1;
                                    core->cell_animations[1].watered = 0;
                                    core->cell_animations[23].watered = 0;
                                    core->motion_state = Watering::MOTION_IDLE_UP;
                                    core->direction_changed = 1;
                                    core->sprite_x = 120;
                                    core->sprite_y = 152;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            frame = next_frame;
            break;
        case WATERING_LESSON_ORDERED_WATERING:
            if (!show_ordered)
                break;
            if (frame == 0) {
                core->show_cell_effect = 1;
                PointAtWateringInstructionCell(core, 3);
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                next_frame = 1;
            } else if (frame == 20) {
                core->cell_animations[3].watered = 1;
                next_frame = 21;
            } else if (frame == 30) {
                core->show_cell_effect = 1;
                PointAtWateringInstructionCell(core, 20);
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                next_frame = 31;
            } else if (frame == 50) {
                core->cell_animations[20].watered = 1;
                next_frame = 51;
            } else if (frame == 60) {
                core->show_cell_effect = 0;
                core->cell_animations[3].watered = 0;
                core->cell_animations[20].watered = 0;
                RESTART_WATERING_PREVIEW(core, ordered, next_frame, 61);
            } else {
                // Keep the fallback tick in its own register scope until a motion branch advances the frame.
                i32 step;
                do {
                    step = 1;
                } while (0);
                next_frame = frame + step;
                if (frame > 60) {
                    switch (core->motion_state) {
                    case Watering::MOTION_IDLE_LEFT:
                        core->watering_motion_state = Watering::MOTION_LEFT;
                        core->motion_state = Watering::MOTION_WATER;
                        core->direction_changed = 1;
                        core->sprite_y -= 10;
                        core->show_cell_effect = 1;
                        PointAtWateringInstructionCell(core, 3);
                        core->music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                        core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_IDLE_UP:
                        core->motion_state = Watering::MOTION_RIGHT;
                        core->direction_changed = 1;
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_IDLE_DOWN:
                        core->watering_motion_state = Watering::MOTION_IDLE_UP;
                        core->motion_state = Watering::MOTION_WATER;
                        core->direction_changed = 1;
                        core->sprite_y -= 10;
                        core->show_cell_effect = 1;
                        PointAtWateringInstructionCell(core, 20);
                        core->music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                        core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_LEFT: {
                        u8 position = --core->sprite_x;
                        next_frame = frame + 1;
                        if (position == 88) {
                            core->motion_state = Watering::MOTION_DOWN;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_RIGHT: {
                        u8 position = ++core->sprite_x;
                        next_frame = frame + 1;
                        if (position == 136) {
                            core->motion_state = Watering::MOTION_UP;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_UP: {
                        u8 position = --core->sprite_y;
                        next_frame = frame + 1;
                        if (position == 49) {
                            core->motion_state = Watering::MOTION_IDLE_LEFT;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_DOWN: {
                        u8 position = ++core->sprite_y;
                        next_frame = frame + 1;
                        if (position == 113) {
                            core->motion_state = Watering::MOTION_IDLE_DOWN;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_WATER:
                        ++action_frame;
                        if (action_frame == 20) {
                            i32 resume_motion = core->watering_motion_state;
                            if (resume_motion == Watering::MOTION_LEFT) {
                                core->cell_animations[3].watered = 1;
                                next_frame = frame + 1;
                            } else {
                                next_frame = frame + 1;
                                if (resume_motion == Watering::MOTION_IDLE_UP)
                                    core->cell_animations[20].watered = 1;
                            }
                        } else if (action_frame == 50) {
                            core->music_player_4.Start(AUDIO_SFX_THROW_ITEM);
                            i32 resume_motion = core->watering_motion_state;
                            if (resume_motion == Watering::MOTION_LEFT) {
                                core->cell_animations[3].sparkling = 1;
                                next_frame = frame + 1;
                            } else {
                                next_frame = frame + 1;
                                if (resume_motion == Watering::MOTION_IDLE_UP)
                                    core->cell_animations[20].sparkling = 1;
                            }
                        } else {
                            next_frame = frame + 1;
                            if (action_frame == 60) {
                                action_frame = 0;
                                core->show_cell_effect = 0;
                                core->motion_state = core->watering_motion_state;
                                core->direction_changed = 1;
                                core->sprite_y += 10;
                                if (core->watering_motion_state == Watering::MOTION_IDLE_UP) {
                                    ordered_done = 1;
                                    core->cell_animations[3].watered = 0;
                                    core->cell_animations[20].watered = 0;
                                    core->cell_animations[3].sparkling = 0;
                                    core->cell_animations[20].sparkling = 0;
                                    core->motion_state = Watering::MOTION_IDLE_UP;
                                    core->direction_changed = 1;
                                    core->sprite_x = 120;
                                    core->sprite_y = 152;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            frame = next_frame;
            break;
        case WATERING_LESSON_MISTAKE_DEMO:
            if (!show_mistakes)
                break;
            if (frame == 0) {
                core->show_cell_effect = 1;
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                PointAtWateringInstructionCell(core, 5);
                next_frame = 1;
            } else if (frame == 20) {
                core->cell_animations[5].watered = 1;
                next_frame = 21;
            } else if (frame == 30) {
                core->show_cell_effect = 1;
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                PointAtWateringInstructionCell(core, 23);
                next_frame = 31;
            } else if (frame == 50) {
                core->cell_animations[23].watered = 1;
                next_frame = 51;
            } else if (frame == 60) {
                core->show_cell_effect = 1;
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                PointAtWateringInstructionCell(core, 13);
                next_frame = 61;
            } else if (frame == 80) {
                core->cell_animations[13].watered = 1;
                next_frame = 81;
            } else if (frame == 90) {
                core->show_cell_effect = 0;
                core->cell_animations[5].watered = 0;
                core->cell_animations[13].watered = 0;
                core->cell_animations[23].watered = 0;
                RESTART_WATERING_PREVIEW(core, mistakes, next_frame, 91);
            } else {
                // Keep the fallback tick in its own register scope until a motion branch advances the frame.
                i32 step;
                do {
                    step = 1;
                } while (0);
                next_frame = frame + step;
                if (frame > 90) {
                    switch (core->motion_state) {
                    case Watering::MOTION_IDLE_RIGHT:
                        core->watering_motion_state = Watering::MOTION_UP;
                        core->motion_state = Watering::MOTION_WATER_MISS;
                        core->direction_changed = 1;
                        core->music_player_4.Start(AUDIO_SFX_ERROR);
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_IDLE_UP:
                        core->motion_state = Watering::MOTION_UP;
                        core->direction_changed = 1;
                        next_frame = frame + 1;
                        break;
                    case Watering::MOTION_LEFT: {
                        u8 position = --core->sprite_x;
                        next_frame = frame + 1;
                        if (position == 88) {
                            core->watering_motion_state = Watering::MOTION_DOWN;
                            core->motion_state = Watering::MOTION_WATER;
                            core->direction_changed = 1;
                            core->sprite_y -= 10;
                            core->show_cell_effect = 1;
                            PointAtWateringInstructionCell(core, 5);
                            core->music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                            core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        }
                    } break;
                    case Watering::MOTION_RIGHT: {
                        u8 position = ++core->sprite_x;
                        if (position == 104) {
                            core->watering_motion_state = core->motion_state;
                            core->motion_state = Watering::MOTION_WATER_MISS;
                            core->music_player_4.Start(AUDIO_SFX_ERROR);
                            core->direction_changed = 1;
                            next_frame = frame + 1;
                        } else {
                            next_frame = frame + 1;
                            if (position == 136) {
                                core->watering_motion_state = Watering::MOTION_IDLE_RIGHT;
                                core->motion_state = Watering::MOTION_WATER;
                                core->direction_changed = 1;
                                core->sprite_y -= 10;
                                core->show_cell_effect = 1;
                                PointAtWateringInstructionCell(core, 23);
                                core->music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                            }
                        }
                    } break;
                    case Watering::MOTION_UP: {
                        u8 position = --core->sprite_y;
                        if (position == 65) {
                            core->motion_state = Watering::MOTION_LEFT;
                            core->direction_changed = 1;
                            next_frame = frame + 1;
                        } else {
                            next_frame = frame + 1;
                            if (position == 81) {
                                core->watering_motion_state = Watering::MOTION_IDLE_UP;
                                core->motion_state = Watering::MOTION_WATER;
                                core->direction_changed = 1;
                                core->sprite_y -= 10;
                                core->show_cell_effect = 1;
                                PointAtWateringInstructionCell(core, 13);
                                core->music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                            }
                        }
                    } break;
                    case Watering::MOTION_DOWN: {
                        u8 position = ++core->sprite_y;
                        next_frame = frame + 1;
                        if (position == 113) {
                            core->motion_state = Watering::MOTION_RIGHT;
                            core->direction_changed = 1;
                        }
                    } break;
                    case Watering::MOTION_WATER:
                        ++action_frame;
                        if (action_frame == 20) {
                            i32 target_y = core->sprite_y + 10;
                            if (target_y == 65) {
                                core->cell_animations[5].watered = 1;
                                next_frame = frame + 1;
                            } else if (target_y == 81) {
                                core->cell_animations[13].watered = 1;
                                next_frame = frame + 1;
                            } else {
                                next_frame = frame + 1;
                                if (target_y == 113)
                                    core->cell_animations[23].watered = 1;
                            }
                        } else if (action_frame == 50) {
                            i32 current_y = core->sprite_y;
                            next_frame = frame + 1;
                            if (current_y == 55) {
                                core->cell_animations[5].sparkling = 1;
                                core->music_player_4.Start(AUDIO_SFX_THROW_ITEM);
                            }
                        } else {
                            next_frame = frame + 1;
                            if (action_frame == 60) {
                                action_frame = 0;
                                core->show_cell_effect = 0;
                                core->motion_state = core->watering_motion_state;
                                core->direction_changed = 1;
                                u8 position = (core->sprite_y += 10);
                                if (position == 81) {
                                    mistakes_done = 1;
                                    core->cell_animations[5].watered = 0;
                                    core->cell_animations[13].watered = 0;
                                    core->cell_animations[23].watered = 0;
                                    core->cell_animations[13].sparkling = 0;
                                    core->motion_state = Watering::MOTION_IDLE_UP;
                                    core->direction_changed = 1;
                                    core->sprite_x = 120;
                                    core->sprite_y = 152;
                                }
                            }
                        }
                        break;
                    case Watering::MOTION_IDLE_LEFT:
                    case Watering::MOTION_IDLE_DOWN:
                        break;
                    case Watering::MOTION_WATER_MISS:
                        ++action_frame;
                        next_frame = frame + 1;
                        if (action_frame == 60) {
                            core->motion_state = core->watering_motion_state;
                            core->direction_changed = 1;
                            action_frame = 0;
                            core->emotion_bubble_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
                            ResolveIndexedResourceHandle(core->emotion_bubble_handle.Get(), 6);
                        }
                        break;
                    }
                }
            }
            frame = next_frame;
            break;
        }

        DrawWateringMinigameFrame(core);
    }
}

extern "C" void ShowWateringMinigameTargetScore(HarvestSpriteWateringCore * core)
{
#ifdef UNIFY_REGIONS
    char digits[3 * MENU_DIGIT_WIDTH + 1];
    char buffer[sizeof(gText_HarvestSpriteMiniGame_Watering_ScorePrefix) - 1
        + 3 * MENU_DIGIT_WIDTH + sizeof(gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix)];
    u16 display_flags;

    FormatMenuDecimal(core->target_score, digits, 0);
    strcpy(buffer, gText_HarvestSpriteMiniGame_Watering_ScorePrefix);
    strcat(buffer, digits);
    strcat(buffer, gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix);
#else
    char digits[WATERING_TARGET_DIGIT_CAPACITY];
    char prefix_copy[WATERING_TARGET_PREFIX_CAPACITY];
    char suffix_copy[WATERING_TARGET_SUFFIX_CAPACITY];
    char buffer[36] ALIGN(4);
    u16 display_flags;

    FormatMenuDecimal(core->target_score, digits, 0);

    {
        // Form the stack-buffer arguments before loading the text symbols.
        char * const prefix_buffer = prefix_copy;
        char const * prefix = gText_HarvestSpriteMiniGame_Watering_ScorePrefix;
        memcpy(prefix_buffer, prefix, WATERING_TARGET_PREFIX_BYTES);
        char const * const suffix = gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix;
        memcpy(suffix_copy, suffix, WATERING_TARGET_SUFFIX_BYTES);
        // The original writes the word-aligned prefix twice before appending the score.
        typedef char AlignedChar ALIGN(4);
        AlignedChar * const text = buffer;
        AlignedChar const * const control = prefix;
        memcpy(text, control, WATERING_TARGET_PREFIX_BYTES);
        memcpy(text, control, WATERING_TARGET_PREFIX_BYTES);
#if defined(REGION_JP)
        strcat(buffer, digits);
        strcat(buffer, suffix);
#elif defined(REGION_US)
        strcat(buffer, suffix);
        strcat(buffer, digits);
#endif
    }
#endif
    char const * const message = buffer;

    i32 elapsed_frames = 0;
    u16 * flags = &display_flags;
    i32 clear = 0;
    WateringMinigameCellAnimationState * cell = core->cell_animations;
    for (i32 index = ARRAY_COUNT(core->cell_animations) - 1; index >= 0; --index)
    {
        cell->watered = clear;
        cell->sparkling = clear;
        ++cell;
    }

    i32 pending_score = 1;
    {
        u16 * shadow = &GetHardwareDisplayState(&core->state)->registers.control.dispcnt;
        u16 const value = WATERING_TARGET_DISPLAY_FLAGS;
        *flags = value;
        *shadow = value;
    }

    HideUiWindowPortrait(core->ui_state.Get());
    {
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        window->Update(&hardware->input, sprites, display, commands, interrupts, music);
    }

    DrawWateringMinigameFrame(core);
    while (core->phase == WATERING_TARGET_SCORE)
    {
        UpdateHardwareFrame(core);

        i32 previous_state = core->ui_state->GetState();
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        u32 next_state = window->Update(&hardware->input, sprites, display, commands, interrupts, music);
        switch (next_state)
        {
        case UI_WINDOW_HIDDEN:
            if (pending_score == 0)
                core->phase = WATERING_DEMONSTRATION;
            else
                OpenUiWindow(core->ui_state.Get());
            break;
        case UI_WINDOW_READY:
            if (previous_state == UI_WINDOW_OPENING)
            {
                SetUiWindowText(core->ui_state.Get(), message);
                core->ui_state->DisableResume();
                pending_score = 0;
            }
            // Fall through to the window timeout.
        case UI_WINDOW_OPENING:
        case UI_WINDOW_CLOSING:
        case UI_WINDOW_PRINTING:
        case UI_WINDOW_WAITING:
        case UI_WINDOW_CHOICES:
            if (++elapsed_frames > 120)
            {
                core->ui_state->EnableResume();
                CloseUiWindow(core->ui_state.Get());
            }
            break;
        }

        DrawWateringMinigameFrame(core);
    }
}

extern "C" void RunWateringMinigameDemonstration(HarvestSpriteWateringCore * core)
{
    u8 reserved_cells[HarvestSpriteWateringCore::GRID_CELL_COUNT];

    core->sprite_x = 120;
    core->sprite_y = 152;
    core->motion_state = HarvestSpriteWateringCore::MOTION_IDLE_UP;
    core->direction_changed = 1;
    i32 reveal_frame = 0;
    i32 wait_frame = 0;
    WateringMinigameDifficulty const * difficulties = gWateringMinigameDifficulties;
    WateringMinigameDifficulty const & difficulty = difficulties[core->difficulty_index];
    i32 const reveal_interval = difficulty.reveal_interval;
    i32 const plant_count = difficulty.plant_count;
    i32 const finish_wait = static_cast<u8>(difficulty.finish_wait);

    i32 index;
    for (index = 0; index < HarvestSpriteWateringCore::GRID_CELL_COUNT; ++index) {
        core->cell_animations[index].watered = 0;
        core->cell_animations[index].sparkling = 0;
    }
    for (index = 0; index < HarvestSpriteWateringCore::NUM_PLANT_SLOTS; ++index) {
        core->plants[index].end_of_list = 0;
        core->plants[index].watered = 0;
    }
    for (index = 0; index < HarvestSpriteWateringCore::GRID_CELL_COUNT; ++index)
        reserved_cells[index] = 0;

    // Each draw ranks a plant among the cells that are still free.
    for (index = 0; index < plant_count; ++index) {
        u16 range = HarvestSpriteWateringCore::GRID_CELL_COUNT - index;
        core->plants[index].cell_index = (static_cast<u32>(static_cast<u16>(rand())) * range) >> 16;
    }
    reserved_cells[core->plants[0].cell_index] = 1;
    i32 next;
    for (index = 0; index < plant_count - 1; index = next) {
        // Keep the next record's index live separately through the search.
        THUMB_REGISTER_SCOPE(4, next = index + 1);

        i32 remaining = core->plants[next].cell_index;
        core->plants[next].cell_index = 255;
        while (remaining >= 0) {
            ++core->plants[next].cell_index;
            if (!reserved_cells[core->plants[next].cell_index])
                --remaining;
        }
        // Preserve the separate cell reload after scanning the occupied cells.
        THUMB_REGISTER_SCOPE(4, reserved_cells[core->plants[next].cell_index] = 1);
    }
    if (plant_count < HarvestSpriteWateringCore::NUM_PLANT_SLOTS)
        core->plants[plant_count].end_of_list = 1;

    {
        u16 const visible_layers = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
        WriteHardwareDisplayRegister(GetHardwareDisplayState(&core->state)->registers.control.dispcnt,
            visible_layers);
    }
    DrawWateringMinigameFrame(core);

    i32 plant_index = 0;
    while (core->phase == WATERING_DEMONSTRATION) {
        UpdateHardwareFrame(core);
        switch (core->demonstration_state) {
        case WATERING_REVEAL_CELLS:
            if (reveal_frame == 0) {
                if (core->plants[plant_index].end_of_list) {
                    core->demonstration_state = WATERING_WAIT_AFTER_REVEAL;
                    break;
                }
                core->show_cell_effect = 1;
                core->music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                core->cell_effect_x = core->GetCellPosition(core->plants[plant_index].cell_index).x + 8;
                core->cell_effect_y = core->GetCellPosition(core->plants[plant_index].cell_index).y + 24;
            } else if (reveal_frame == 20) {
                core->cell_animations[core->plants[plant_index].cell_index].watered = 1;
            } else if (reveal_frame == reveal_interval) {
                reveal_frame = -1;
                core->show_cell_effect = 0;
                ++plant_index;
            }
            ++reveal_frame;
            break;
        case WATERING_WAIT_AFTER_REVEAL:
            if (wait_frame == finish_wait) {
                core->demonstration_state = WATERING_FADE_OUT;
                HardwareBlendObject * blend = core->blend.object;
                if (!core->blend.IsQueued()) {
                    blend->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
                    commands->Append(core->blend.object);
                }
            }
            ++wait_frame;
            break;
        case WATERING_FADE_OUT:
            if (!core->blend.IsQueued()) {
                core->demonstration_state = WATERING_REVEAL_CELLS;
                core->phase = WATERING_ROUND_SETUP;
            }
            break;
        }
        DrawWateringMinigameFrame(core);
    }
}

void HarvestSpriteWateringCore::PrepareRound()
{
    u32 frames = 0;
    for (i32 i = 0; i < GRID_CELL_COUNT; ++i) {
        cell_animations[i].watered = 0;
        cell_animations[i].sparkling = 0;
    }
    sprite_x = 120;
    sprite_y = 81;
    cursor_row = 2;
    cursor_column = 2;
    cell_offset_y = 0;
    cell_offset_x = 0;
    blend.object->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    DrawWateringMinigameFrame(this);
    music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
    while (phase == WATERING_ROUND_SETUP) {
        UpdateHardwareFrame(this);
        if (frames == 120)
            phase = WATERING_PLAYING;
        ++frames;
        DrawWateringMinigameFrame(this);
    }
}

extern "C" void RunWateringMinigameRound(HarvestSpriteWateringCore * core)
{
    i32 frame = 0;
    IndexedResourceHandle * handle = new IndexedResourceHandle(
        core->pause_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->round_banner_handle = handle;
    ResolveIndexedResourceHandle(handle, 0);
    core->round_banner_group = core->round_banner_handle->GetGroupData();

    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, SPRITE_GAME_ROUND_PALETTE);

    DrawWateringMinigameFrame(core);
    while (core->phase == WATERING_PLAYING) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->animations_paused) {
        case SPRITE_GAME_RUNNING:
            core->HandleWateringInput();
            core->UpdateDirection();
            core->UpdateMotion();
            core->TogglePause();
            ++frame;
            UpdateWateringCountdown(core, frame);
            if (frame == SPRITE_GAME_FRAMES_PER_SECOND)
                frame = 0;
            break;
        case SPRITE_GAME_PAUSED:
            core->TogglePause();
            break;
        }
        DrawWateringMinigameFrame(core);
    }
}

// Use the resource byte count width to preserve the descriptor stack slots.
static inline void QueueTimeUpDmaCopy(HardwareDmaQueue * queue,
    void const * source, void * destination, u16 size)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, size);
    queue->Append<true>(transfer);
}

extern "C" void RunWateringMinigameTimeUp(HarvestSpriteWateringCore * core)
{
    char text[3 * MENU_DIGIT_WIDTH + 1];
    i32 frame = 0;
    u32 reset = 0;
    core->cell_effect_handle->playback_step_q8 = frame;
    core->player_handle->playback_step_q8 = frame;
    core->emotion_bubble_handle->playback_step_q8 = ANIMATION_STEP_NORMAL;
    ResolveIndexedResourceHandle(core->emotion_bubble_handle.Get(), 6);
    core->show_cell_effect = 0;
    core->motion_state = HarvestSpriteWateringCore::MOTION_IDLE_DOWN;
    core->direction_changed = 1;
    DrawWateringMinigameFrame(core);

    while (core->phase == WATERING_TIME_UP) {
        UpdateHardwareFrame(core);
        if (core->round_index <= 1) {
            if (frame == WATERING_TIME_UP_FRAMES) {
                ++core->round_index;
                core->phase = WATERING_DEMONSTRATION;
                core->watering_order_broken = 0;
                core->round_banner_handle = new IndexedResourceHandle(
                    core->start_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
                ResolveIndexedResourceHandle(core->round_banner_handle.Get(), 0);
                core->round_banner_group = core->round_banner_handle->GetGroupData();

                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                    IndexedResourceTileRange const & range = core->round_banner_group.tiles;
                    IndexedResourceTileUnit const * tiles = range.GetData();
                    i32 tile = core->tiles.round_banner.GetTileIndex();
                    u32 size = range.GetByteCount();
                    QueueTimeUpDmaCopy(queue, tiles, OBJ_VRAM_TILES[tile], size);
                }
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                    IndexedResourcePaletteRange const & range = core->round_banner_group.palettes;
                    IndexedResourcePaletteBank const * palette = range.GetData();
                    u32 size = range.GetByteCount();
                    // Retain the queue across descriptor setup for the Thumb copy path.
                    HardwareDmaQueue * destination = queue;
                    QueueTimeUpDmaCopy(destination, palette, OBJ_PLTT_BANKS[SPRITE_GAME_ROUND_PALETTE], size);
                }

                core->total_watering_attempt_count += core->watering_attempt_count;
                core->watering_attempt_count = reset;
                core->watering_frame = reset;
                core->miss_frame = reset;
                core->show_cell_effect = reset;
            }
            ++frame;
        } else {
            core->phase = WATERING_RESULTS;
            core->total_watering_attempt_count += core->watering_attempt_count;
        }
        DrawWateringMinigameFrame(core);
    }

    if (core->phase == WATERING_DEMONSTRATION) {
        if (!core->blend.IsQueued()) {
            core->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&core->state)->Append(core->blend.object);
        }
        while (core->blend.IsQueued()) {
            UpdateHardwareFrame(core);
            DrawWateringMinigameFrame(core);
        }
        HardwareBlendObject * fade_in = core->blend.object;
        i16 step = BLEND_STEP_NORMAL;
        fade_in->blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
        GetHardwareCommandList(&core->state)->Append(core->blend.object);
        {
            IndexedResourceHandle * shadow = core->cell_effect_handle.Get();
            u32 delta = ANIMATION_STEP_NORMAL;
            i32 background = 0;
            shadow->playback_step_q8 = delta;
            core->player_handle->playback_step_q8 = delta;
            core->emotion_bubble_handle->playback_step_q8 = delta;
            core->seconds_remaining = WATERING_ROUND_SECONDS;
            FormatMenuDecimal(WATERING_ROUND_SECONDS, text, 0);
            core->timer_tiles.Clear();
            core->timer_tiles.DrawStringExt(0, 0, text, background, 1);
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                i32 tile = core->tiles.timer.GetTileIndex();
                // Retain the queue across descriptor setup for the Thumb copy path.
                HardwareDmaQueue * destination = queue;
                QueueTimeUpDmaCopy(destination, core->timer_tiles.TileData(),
                    OBJ_VRAM_TILES[tile], core->timer_tiles.TileBytes());
            }
        }
    }
}

struct WateringResultScores
{
    i32 values[4];

    WateringResultScores() {}

    void Clear()
    {
        i32 * row = values;
        for (i32 index = 0; index < 4; ++index)
            row[index] = 0;
    }

    WateringResultScores(i32 const & watering, u8 const & bonus, u8 const & mistakes, i32 const & total)
    {
        i32 scores[4];
        scores[0] = watering;
        scores[1] = bonus;
        scores[2] = mistakes;
        scores[3] = total;
        i32 * const destination = values;
        // Use a byte buffer to keep the library copy of all four scores.
        void const * const source = scores;
        // The label keeps both stack addresses live across the copy.
    copy_score_words:
        memcpy(destination, source, sizeof(values));
    }

    WateringResultScores & operator=(WateringResultScores const & other)
    {
        void const * const source = other.values;
        memcpy(values, source, sizeof(values));
        return *this;
    }

    i32 & operator[](u32 index) { return values[index]; }
    i32 const & operator[](u32 index) const { return values[index]; }
};

static inline void DrawWateringResultsNumber(HarvestSpriteWateringCore * const core, u32 row, i32 value, char * text)
{
    FormatMenuDecimal(value, text, 0);
    core->result_tiles[row].Clear();
    if (row != 2) {
        u32 x = 32 - strlen(text) * 8;
        core->result_tiles[row].DrawStringExt(x, 0, text, 0, 5);
    } else {
        u32 x = 32 - strlen(text) * 8;
        core->result_tiles[2].DrawStringExt(x, 0, text, 0, 7);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        u32 const * pixels = core->result_tiles[row].TileData();
        u32 tiles_offset = offsetof(HarvestSpriteWateringCore, tiles.result_score);
        u8 * slot;
        // Retain the tile handle address in its own register allocation scope.
        do {
            slot = reinterpret_cast<u8 *>(core) + tiles_offset;
        } while (0);
        u32 tile = row * UiTextTileBuffer<4>::TileCount
            + reinterpret_cast<ObjTileCollectionEntry const *>(slot)->GetTileIndex();
        u32 bytes = core->result_tiles[row].TileBytes();
        UploadMinigameTiles(queue, pixels, tile, bytes);
    }
}

extern "C" void ShowWateringMinigameResults(HarvestSpriteWateringCore * const core)
{
    i32 watering_score = core->total_watering_attempt_count - core->mistake_count;
    core->score = watering_score + core->ordered_watering_count - core->mistake_count;
    if (core->score < 0)
        core->score = 0;
    if (core->score >= core->target_score)
        core->succeeded = true;

    WateringResultScores target;
    WateringResultScores snapshot(watering_score, core->ordered_watering_count,
        core->mistake_count, core->score);
    target = snapshot;
    WriteHardwareDisplayFlags(GetHardwareDisplayState(&core->state)->registers.control.dispcnt,
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    core->ui_state = nullptr;
    core->ui_state = new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection());
    {
        UiStateOwner * dialog = core->ui_state.Get();
        HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * events = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        dialog->Update(input, sprites, display, commands, events, music);
    }

    // Declare the shared row index before banner setup to preserve spill order.
    i32 row;
    if (!core->succeeded)
        core->result_banner_handle =
            new IndexedResourceHandle(core->miss_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    else
        core->result_banner_handle =
            new IndexedResourceHandle(core->clear_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);

    core->result_banner_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->result_banner_handle.Get(), 0);
    core->result_banner_parameters->x = 64;
    core->result_banner_parameters->y = 64;
    {
        IndexedResourceSpriteParameters * banner = core->result_banner_parameters.Get();
        banner->tile_offset = core->tiles.result_banner.GetTileIndex();
    }
    core->result_banner_parameters->palette_offset = WATERING_RESULT_BANNER_PALETTE;
    core->result_banner_parameters->mosaic = true;
    {
        core->result_banner_group = core->result_banner_handle->GetGroupData();
    }
    UPLOAD_MINIGAME_GROUP(&core->state, core->result_banner_group,
        core->tiles.result_banner, WATERING_RESULT_BANNER_PALETTE);

    char text[8];
    for (row = 0; row <= 3; ++row) {
        FillHardwareDma3(0, &core->result_sprites[row], sizeof(core->result_sprites[row]));
        DrawWateringResultsNumber(core, row, 0, text);
        if (row != 3) {
            ObjTileCollectionEntry const * slot = &core->tiles.result_score;
            core->result_sprites[row] = InitializeMosaicSpriteOam(
                120, 109 + row * 16, slot->GetTileIndex() + row * 8, 2, 0, 2, 1);
        } else {
            ObjTileCollectionEntry const * slot = &core->tiles.result_score;
            core->result_sprites[3] = InitializeMosaicSpriteOam(
                200, 141, slot->GetTileIndex() + row * 8, 2, 0, 2, 1);
        }
    }

    core->result_actor_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->result_actor_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->result_actor_handle.Get(),
        core->sprite_variant * SPRITE_GAME_ANIMATION_STRIDE + ANIMATION_STAID_WORK_EFFECT);
    core->result_actor_parameters->x = 112;
    core->result_actor_parameters->y = 133;
    {
        IndexedResourceSpriteParameters * actor = core->result_actor_parameters.Get();
        actor->tile_offset = core->tiles.result_actor.GetTileIndex();
    }
    core->result_actor_parameters->palette_offset = WATERING_RESULT_ACTOR_PALETTE;
    core->result_actor_parameters->mosaic = true;
    {
        core->result_actor_group = core->result_actor_handle->GetGroupData();
    }
    UPLOAD_MINIGAME_GROUP(&core->state, core->result_actor_group,
        core->tiles.result_actor, WATERING_RESULT_ACTOR_PALETTE);

    core->result_seedling_handle = new IndexedResourceHandle(core->seedling_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    {
        IndexedResourceSpriteParameters * seedlings =
            new IndexedResourceSpriteParameters;
        core->result_seedling_parameters = seedlings;
        seedlings->x = 104;
        seedlings->y = 125;
        {
            ObjTileCollectionEntry const * slot = &core->tiles.seedlings;
            seedlings->tile_offset = slot->GetTileIndex();
        }
    }
    core->result_seedling_parameters->palette_offset = WATERING_SEEDLING_PALETTE;
    core->result_seedling_parameters->mosaic = true;
    {
        core->result_seedling_group = core->result_seedling_handle->GetGroupData();
    }
    UPLOAD_MINIGAME_GROUP(&core->state, core->result_seedling_group,
        core->tiles.seedlings, WATERING_SEEDLING_PALETTE);

    {
        IndexedResourceSpriteParameters * emotion =
            new IndexedResourceSpriteParameters;
        core->result_emotion_bubble_parameters = emotion;
        emotion->x = 104;
        emotion->y = 141;
        ObjTileCollectionEntry const * slot = &core->tiles.emotion_bubble;
        emotion->tile_offset = core->tiles.emotion_bubble.GetTileIndex();
        core->result_emotion_bubble_parameters->palette_offset = WATERING_EMOTION_PALETTE;
        core->result_emotion_bubble_parameters->mosaic = true;
        {
            IndexedResourceGroupResult * group = &core->result_emotion_bubble_group;
            *group = ResolveIndexedResourceGroup(core->emotion_bubble_archive.Get(), 6, 3);
        }
        UPLOAD_MINIGAME_GROUP(&core->state, core->result_emotion_bubble_group, *slot, WATERING_EMOTION_PALETTE);
    }

    core->music_player_0.SetVolume(205, 0xFFFF);
    DrawWateringMinigameFrame(core);
    i32 opening_frames = 0, result_frames = 0;
    WateringResultScores shown;
    shown.Clear();
    i32 current_row = 0, increment_frames = 0;
    while (core->phase == WATERING_RESULTS) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        if (core->result_phase == SPRITE_GAME_BEFORE_SUMMARY) {
            if (++opening_frames == 120) {
                opening_frames = 0;
                core->result_phase = SPRITE_GAME_COUNT_SCORES;
            }
        } else {
            u32 keys = GetHardwareRepeatedKeys(&core->state);
            u32 previous_window_state = core->ui_state->GetState();
            UiStateOwner * dialog = core->ui_state.Get();
            HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
            HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
            HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
            HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
            HardwareInterruptList * events = GetHardwareInterruptList(&core->state);
            HardwareMusicPlayerSlot * music = &core->music_player_1;
            switch (dialog->Update(input, sprites, display, commands, events, music)) {
            case UI_WINDOW_HIDDEN:
                OpenUiWindow(core->ui_state.Get());
                break;
            case UI_WINDOW_READY:
                if (previous_window_state == UI_WINDOW_OPENING) {
                    SetUiWindowText(core->ui_state.Get(), gText_HarvestSpriteMiniGame_Watering_ScoreSummary);
                    core->ui_state->DisableResume();
                    core->show_score_summary = previous_window_state;
                }
                break;
            case UI_WINDOW_OPENING:
            case UI_WINDOW_CLOSING:
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
            case UI_WINDOW_CHOICES:
                break;
            }
            switch (static_cast<i32>(core->result_phase)) {
            case SPRITE_GAME_COUNT_SCORES:
                if (core->show_score_summary) {
                    if (++increment_frames == 20) {
                        increment_frames = 0;
                        ++shown[current_row];
                        if (current_row != 2)
                            core->music_player_4.Start(AUDIO_SFX_WATERING_SCORE_TICK);
                        else
                            core->music_player_4.Start(AUDIO_SFX_QUESTION_EMOTE);
                        DrawWateringResultsNumber(core, current_row, shown[current_row], text);
                    }
                    if (shown[current_row] == target[current_row])
                        ++current_row;
                    if (keys & SPRITE_GAME_RESULT_KEYS) {
                        for (row = 0; row <= 3; ++row) {
                            shown[row] = target[row];
                            DrawWateringResultsNumber(core, row, shown[row], text);
                        }
                    }
                    {
                        i32 * scores = shown.values;
                        if (shown[0] == target[0] && scores[1] == target[1]
                            && scores[2] == target[2] && scores[3] == target[3])
                            core->result_phase = SPRITE_GAME_SHOW_BANNER;
                    }
                }
                break;
            case SPRITE_GAME_SHOW_BANNER:
                if (++result_frames == 60) {
                    core->show_result_banner = true;
                    if (!core->succeeded)
                        core->music_player_2.Start(AUDIO_SFX_MINIGAME_FAILURE);
                    else
                        core->music_player_2.Start(AUDIO_SFX_ITEM_OBTAINED);
                }
                if (result_frames == 240) {
                    result_frames = 0;
                    core->result_phase = SPRITE_GAME_WAIT_FOR_EXIT;
                }
                break;
            case SPRITE_GAME_WAIT_FOR_EXIT:
                ++result_frames;
                if ((keys & SPRITE_GAME_RESULT_KEYS) || result_frames == 600)
                    core->phase = WATERING_EXIT;
                break;
            }
        }
        DrawWateringMinigameFrame(core);
    }
}

void HarvestSpriteWateringCore::UpdateMotion()
{
    HardwareKeySnapshot keys;
    keys.value = GetHardwareHeldKeys(&this->state);
    switch (motion_state) {
    case MOTION_LEFT:
        if (sprite_x > 88) {
            sprite_x -= 2;
            i8 offset = (cell_offset_x -= 2);
            if (offset == -16) {
                cell_offset_x = 0;
                --cursor_column;
                if (keys.MaskedLowByte(DPAD_LEFT) == 0) {
                    motion_state = MOTION_IDLE_LEFT;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_LEFT) == 0) {
                    motion_state = MOTION_IDLE_LEFT;
                    direction_changed = 1;
                }
            }
        } else if (sprite_x == 88) {
            motion_state = MOTION_IDLE_LEFT;
            direction_changed = 1;
        }
        break;
    case MOTION_RIGHT:
        if (sprite_x < 152) {
            sprite_x += 2;
            i8 offset = (cell_offset_x += 2);
            if (offset == 16) {
                cell_offset_x = 0;
                ++cursor_column;
                if (keys.MaskedLowByte(DPAD_RIGHT) == 0) {
                    motion_state = MOTION_IDLE_RIGHT;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_RIGHT) == 0) {
                    motion_state = MOTION_IDLE_RIGHT;
                    direction_changed = 1;
                }
            }
        } else if (sprite_x == 152) {
            motion_state = MOTION_IDLE_RIGHT;
            direction_changed = 1;
        }
        break;
    case MOTION_UP:
        if (sprite_y > 49) {
            sprite_y -= 2;
            i8 offset = (cell_offset_y -= 2);
            if (offset == -16) {
                cell_offset_y = 0;
                --cursor_row;
                if (keys.MaskedLowByte(DPAD_UP) == 0) {
                    motion_state = MOTION_IDLE_UP;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_UP) == 0) {
                    motion_state = MOTION_IDLE_UP;
                    direction_changed = 1;
                }
            }
        } else if (sprite_y == 49) {
            motion_state = MOTION_IDLE_UP;
            direction_changed = 1;
        }
        break;
    case MOTION_DOWN:
        if (sprite_y < 113) {
            sprite_y += 2;
            i8 offset = (cell_offset_y += 2);
            if (offset == 16) {
                cell_offset_y = 0;
                ++cursor_row;
                if (keys.MaskedLowByte(DPAD_DOWN) == 0) {
                    motion_state = MOTION_IDLE_DOWN;
                    direction_changed = 1;
                }
            } else if (offset == 0) {
                if (keys.MaskedLowByte(DPAD_DOWN) == 0) {
                    motion_state = MOTION_IDLE_DOWN;
                    direction_changed = 1;
                }
            }
        } else if (sprite_y == 113) {
            motion_state = MOTION_IDLE_DOWN;
            direction_changed = 1;
        }
        break;
    case MOTION_WATER: {
        u32 cell = cursor_column + cursor_row * GRID_WIDTH;
        if (watering_frame == 0) {
            show_cell_effect = 1;
            sprite_y -= 10;
        } else if (watering_frame == 20) {
            cell_animations[cell].watered = 1;
        } else if (watering_frame == 50) {
            if (watering_order_broken == 0) {
                cell_animations[cell].sparkling = 1;
                music_player_4.Start(AUDIO_SFX_THROW_ITEM);
            }
        }
        if (++watering_frame == 60) {
            sprite_y += 10;
            show_cell_effect = 0;
            watering_frame = 0;
            motion_state = watering_motion_state;
            direction_changed = 1;
            if (keys.value & A_BUTTON)
                input_enabled = 0;
            if (watered_count == gWateringMinigameDifficulties[difficulty_index].plant_count) {
                watered_count = 0;
                phase = WATERING_TIME_UP;
                music_player_0.SetTempo(256);
                music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
            }
        }
        break;
    }
    case MOTION_WATER_MISS:
        if (++miss_frame == 60) {
            miss_frame = 0;
            motion_state = watering_motion_state;
            direction_changed = 1;
            emotion_bubble_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
            ResolveIndexedResourceHandle(emotion_bubble_handle.Get(), 6);
            if (keys.value & A_BUTTON)
                input_enabled = 0;
        }
        break;
    }
    if (input_enabled)
        return;
    if (keys.value & A_BUTTON)
        return;
    input_enabled = 1;
}

extern "C" u16 GetWateringSpriteResourceIndex(HarvestSpriteWateringCore * core)
{
    u16 const * table = gWateringSpriteAnimations;
    u16 value = table[core->motion_state];
    return (u16)(core->sprite_variant * SPRITE_GAME_ANIMATION_STRIDE + value);
}

extern "C" u16 GetWateringInstructionPortrait(HarvestSpriteWateringCore * core)
{
    return gWateringInstructionPortraits[core->instruction_portrait_index];
}

WateringMinigameCellPosition HarvestSpriteWateringCore::GetCellPosition(u8 index)
{
    WateringMinigameCellPosition position;
    position.x = index;
    position.y = 0;
    while (position.x >= GRID_WIDTH) {
        position.x -= GRID_WIDTH;
        ++position.y;
    }
    position.x = position.x * 16 + 80;
    position.y = position.y * 16 + 40;
    return position;
}

void HarvestSpriteWateringCore::HandleWateringInput()
{
    if ((GetHardwareHeldKeys(&this->state) & A_BUTTON) == 0)
        return;
    if (motion_state > MOTION_IDLE_DOWN)
        return;
    if (input_enabled == 0)
        return;

    watering_motion_state = motion_state;
    ++watering_attempt_count;
    u32 cell = cursor_column + cursor_row * GRID_WIDTH;
    i32 i;
    for (i = 0; i < NUM_PLANT_SLOTS; ++i) {
        if (plants[i].end_of_list != 0) {
            ++mistake_count;
            motion_state = MOTION_WATER_MISS;
            direction_changed = 1;
            watering_order_broken = 1;
            music_player_4.Start(AUDIO_SFX_ERROR);
            break;
        }
        if (plants[i].cell_index == cell) {
            if (plants[i].watered != 0) {
                motion_state = MOTION_WATER_MISS;
                direction_changed = 1;
                ++mistake_count;
                watering_order_broken = 1;
                music_player_4.Start(AUDIO_SFX_ERROR);
            } else {
                plants[i].watered = 1;
                if (i == watering_attempt_count - 1 && watering_order_broken == 0)
                    ++ordered_watering_count;
                else
                    watering_order_broken = 1;
                motion_state = MOTION_WATER;
                direction_changed = 1;
                music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                music_player_2.Start(AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                ++watered_count;
            }
            break;
        }
    }
    if (i == NUM_PLANT_SLOTS) {
        ++mistake_count;
        motion_state = MOTION_WATER_MISS;
        direction_changed = 1;
        watering_order_broken = 1;
        music_player_4.Start(AUDIO_SFX_ERROR);
    }
}

void HarvestSpriteWateringCore::TogglePause()
{
    if (GetHardwarePressedKeys(&this->state) & START_BUTTON) {
        music_player_3.Start(AUDIO_SFX_ATTENTION_CHIME);
        switch (animations_paused) {
        case SPRITE_GAME_RUNNING:
            animations_paused = SPRITE_GAME_PAUSED;
            cell_effect_handle->SetPlaybackStep(0);
            player_handle->SetPlaybackStep(0);
            emotion_bubble_handle->SetPlaybackStep(0);
            break;
        case SPRITE_GAME_PAUSED:
            animations_paused = SPRITE_GAME_RUNNING;
            cell_effect_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
            player_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
            emotion_bubble_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
            break;
        }
    }
}

void HarvestSpriteWateringCore::UpdateDirection()
{
    u32 keys = GetHardwareHeldKeys(&this->state);
    if (motion_state <= MOTION_DOWN) {
        if ((keys & DPAD_LEFT) && motion_state != MOTION_UP && motion_state != MOTION_DOWN && motion_state != MOTION_LEFT)
            motion_state = MOTION_LEFT;
        else if ((keys & DPAD_RIGHT) && motion_state != MOTION_UP && motion_state != MOTION_DOWN && motion_state != MOTION_RIGHT)
            motion_state = MOTION_RIGHT;
        else if ((keys & DPAD_UP) && motion_state != MOTION_LEFT && motion_state != MOTION_RIGHT && motion_state != MOTION_UP)
            motion_state = MOTION_UP;
        else if ((keys & DPAD_DOWN) && motion_state != MOTION_LEFT && motion_state != MOTION_RIGHT && motion_state != MOTION_DOWN)
            motion_state = MOTION_DOWN;
        else
            return;
        direction_changed = 1;
    }
}

HarvestSpriteWateringUiScene::HarvestSpriteWateringUiScene(HarvestSpriteWateringSetup const & setup)
{
    core = new HarvestSpriteWateringCore(setup);
}

HarvestSpriteWateringUiScene::~HarvestSpriteWateringUiScene()
{
    delete core;
}

bool HarvestSpriteWateringUiScene::Succeeded()
{
    return core->Succeeded();
}

u32 HarvestSpriteWateringUiScene::GetScore()
{
    return core->score;
}

SceneTransitionOwner HarvestSpriteWateringUiScene::Run()
{
    return core->Run();
}

HarvestSpriteInstructionPortraitOrder const gWateringInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

#ifndef UNIFY_REGIONS
#include FOMT_TEXT_INCLUDE(scene_watering_minigame_2.cc)
#endif

u16 const gWateringSpriteAnimations[HarvestSpriteWateringCore::MOTION_COUNT] = {
    ANIMATION_STAID_IDLE_LEFT,
    ANIMATION_STAID_IDLE_RIGHT,
    ANIMATION_STAID_IDLE_UP,
    ANIMATION_STAID_IDLE,
    ANIMATION_STAID_WALK_LEFT,
    ANIMATION_STAID_WALK_RIGHT,
    ANIMATION_STAID_WALK_UP,
    ANIMATION_STAID_WALK,
    ANIMATION_STAID_WORK,
    ANIMATION_STAID_IDLE_UP,
};

u16 const gWateringInstructionPortraits[SPRITE_GAME_VARIANT_COUNT] = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
