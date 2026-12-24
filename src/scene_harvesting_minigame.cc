#include "config.h"
#include <string.h>

#include "prelude.h"
#include "hardware_input.hh"
#include <iterator>
#include "scene_minigames.hh"
#include "obj_palette_collection.hh"
#include "scene_harvesting_minigame.hh"
#include "harvest_sprite.hh"
#include "harvest_sprite_minigame_graphics.hh"
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "constants/animations.h"
#include "constants/object_icons.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include "decimal_text.hh"
#include "hardware_dma_queue.hh"

#ifdef UNIFY_REGIONS
#include FOMT_TEXT_INCLUDE(scene_harvesting_minigame_2.cc)
#endif

extern HarvestSpriteInstructionPortraitOrder const gHarvestingInstructionPortraitOrder;

HarvestSpriteHarvestingCore::HarvestSpriteHarvestingCore(HarvestSpriteHarvestingSetup const & setup)
    : HardwareContext(),
      ui_state(new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      start_banner_archive(new IndexedResourceArchive(&gMinigameStartBannerArchive)),
      pause_banner_archive(new IndexedResourceArchive(&gMinigamePauseBannerArchive)),
      common_sprite_archive(new IndexedResourceArchive(&gCommonIndexedResourceArchive)),
      golden_swirl_archive(new IndexedResourceArchive(&gMinigameGoldenSwirlArchive)),
      actor_archive(new IndexedResourceArchive(&gActorIndexedResourceArchive)),
      emotion_bubble_archive(new IndexedResourceArchive(&gCharacterEmotionBubbleArchive)),
      clear_banner_archive(new IndexedResourceArchive(&gMinigameClearBannerArchive)),
      miss_banner_archive(new IndexedResourceArchive(&gMinigameMissBannerArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state))),
      round_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      summary_turnip_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      golden_swirl_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      harvesting_sprite_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      actor_shadow_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      emotion_bubble_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      result_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      music_player_0(0), music_player_1(1), music_player_2(2), music_player_3(3),
      score(0), sprite_variant(setup.sprite_variant), experience(setup.experience)
{
}

bool HarvestSpriteHarvestingCore::Succeeded()
{
    return succeeded;
}

extern "C" void DrawHarvestingMinigameFrame(HarvestSpriteHarvestingCore * core);
extern "C" void HandleHarvestingRoundInput(HarvestSpriteHarvestingCore * core);
extern "C" void InitializeHarvestingMinigameDisplay(HarvestSpriteHarvestingCore * core);
extern "C" void RunHarvestingMinigameInstructions(HarvestSpriteHarvestingCore * core);
extern "C" void ShowHarvestingMinigameTargetScore(HarvestSpriteHarvestingCore * core);
extern "C" void RunHarvestingMinigameRound(HarvestSpriteHarvestingCore * core);
extern "C" void ShowHarvestingMinigameResults(HarvestSpriteHarvestingCore * core);

SceneTransitionOwner HarvestSpriteHarvestingCore::Run()
{
    PrepareDisplay();
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);
    blend.object->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    ConfigureDifficulty();
    ResetState();
    LoadHarvestingMinigameGraphics(this);
    InitializeHarvestingMinigameDisplay(this);
    music_player_0.Start(AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
    while (phase != SPRITE_GAME_EXIT) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case SPRITE_GAME_INSTRUCTIONS:
            RunHarvestingMinigameInstructions(this);
            break;
        case SPRITE_GAME_TARGET_SCORE:
            ShowHarvestingMinigameTargetScore(this);
            break;
        case SPRITE_GAME_WAIT_FOR_START:
            WaitForStart();
            break;
        case SPRITE_GAME_PLAYING:
            RunHarvestingMinigameRound(this);
            break;
        case SPRITE_GAME_RESULTS:
            ShowHarvestingMinigameResults(this);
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
        DrawHarvestingMinigameFrame(this);
    }
    return SceneTransitionOwner();
}

void HarvestSpriteHarvestingCore::PrepareDisplay()
{
    EnableHardwareForcedBlank(this);
}

EC void ResetHarvestingMinigameTiles(HarvestSpriteHarvestingCore * core)
{
    core->tiles.timer.Reset(3);
    core->tiles.round_banner.Reset(6);
    core->tiles.summary_turnip.Reset(2);
    core->tiles.result_score.Reset(5);
    core->tiles.golden_swirl.Reset(5);
    core->tiles.emotion_bubble.Reset(2);
    core->tiles.harvesting_sprite.Reset(4);
    core->tiles.actor_shadow.Reset(2);
    core->tiles.result_banner.Reset(6);
}

extern "C" void LoadHarvestingMinigameGraphics(HarvestSpriteHarvestingCore * core)
{
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    Unpack(gHarvestingMinigameBg2TilemapLz, BG_SCREEN_BLOCKS[31]);
    Unpack(gHarvestingMinigameBg1TilemapLz, BG_SCREEN_BLOCKS[30]);
    Unpack(gHarvestingMinigameBgTilesLz, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gHarvestingMinigameBgPalettes, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
}

extern "C" void InitializeHarvestingMinigameDisplay(HarvestSpriteHarvestingCore * core)
{
    CopyHardwareDma3(gUiSharedPalette, OBJ_PLTT_BANKS[9],
        PLTT_SIZE_4BPP);
    ResetHarvestingMinigameTiles(core);

    volatile u16 * timer_palette = &OBJ_PLTT_BANKS[2][5];
    volatile u16 const * const ui_palette = OBJ_PLTT_BANKS[9];
    *timer_palette++ = ui_palette[1];
    *timer_palette++ = ui_palette[2];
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
    core->round_banner_parameters->palette_offset = 3;
    core->round_banner_group = core->round_banner_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, 3);

    core->golden_swirl_handle = new IndexedResourceHandle(core->golden_swirl_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->golden_swirl_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->golden_swirl_handle.Get(), 0);
    core->golden_swirl_parameters->x = 192;
    core->golden_swirl_parameters->y = 0;
    IndexedResourceSpriteParameters * const swirl_parameters = core->golden_swirl_parameters.Get();
    swirl_parameters->tile_offset = core->tiles.golden_swirl.GetTileIndex();
    core->golden_swirl_parameters->palette_offset = 5;
    core->golden_swirl_parameters->priority = 1;
    core->golden_swirl_parameters->mosaic = 1;
    core->golden_swirl_group = core->golden_swirl_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->golden_swirl_group.tiles.GetData(),
        core->tiles.golden_swirl.GetTileIndex(), 0, core->golden_swirl_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->golden_swirl_group.palettes.GetData(),
        OBJ_PLTT_BANKS[5], core->golden_swirl_group.palettes.GetByteCount());

    core->emotion_bubble_handle = new IndexedResourceHandle(core->emotion_bubble_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->emotion_bubble_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->emotion_bubble_handle.Get(), 0);
    core->emotion_bubble_parameters->x = 128;
    core->emotion_bubble_parameters->y = 48;
    IndexedResourceSpriteParameters * const emotion_parameters = core->emotion_bubble_parameters.Get();
    emotion_parameters->tile_offset = core->tiles.emotion_bubble.GetTileIndex();
    core->emotion_bubble_parameters->palette_offset = 6;
    core->emotion_bubble_group = core->emotion_bubble_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->emotion_bubble_group.tiles.GetData(),
        core->tiles.emotion_bubble.GetTileIndex(), 0, core->emotion_bubble_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->emotion_bubble_group.palettes.GetData(),
        OBJ_PLTT_BANKS[6], core->emotion_bubble_group.palettes.GetByteCount());

    core->harvesting_sprite_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    IndexedResourceSpriteParameters * actor = new IndexedResourceSpriteParameters;
    core->harvesting_sprite_parameters = actor;
    actor->x = 133;
    actor->y = 80;
    actor->tile_offset = core->tiles.harvesting_sprite.GetTileIndex();
    core->harvesting_sprite_parameters->palette_offset = 10;
    core->harvesting_sprite_parameters->priority = 1;
    core->harvesting_sprite_parameters->mosaic = 1;

    core->actor_shadow_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->actor_shadow_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->actor_shadow_handle.Get(), ANIMATION_SHADOW_SMALL_ANIMAL);
    IndexedResourceSpriteParameters * const actor_shadow_parameters = core->actor_shadow_parameters.Get();
    actor_shadow_parameters->tile_offset = core->tiles.actor_shadow.GetTileIndex();
    core->actor_shadow_parameters->palette_offset = 8;
    core->actor_shadow_parameters->priority = 1;
    core->actor_shadow_parameters->mosaic = 1;
    core->actor_shadow_group = core->actor_shadow_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->actor_shadow_group.tiles.GetData(),
        core->tiles.actor_shadow.GetTileIndex(), 0, core->actor_shadow_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), core->actor_shadow_group.palettes.GetData(),
        OBJ_PLTT_BANKS[8], core->actor_shadow_group.palettes.GetByteCount());
}

extern "C" u16 SelectHarvestingSpriteAnimation(HarvestSpriteHarvestingCore & core);

extern "C" void DrawHarvestingMinigameFrame(HarvestSpriteHarvestingCore * core)
{
    if (core->show_score_summary) {
        HardwareSpriteOamEntry const * sprite = core->result_sprites;
        i32 remaining = ARRAY_COUNT(core->result_sprites) - 1;
        do {
            GetHardwareSpriteBuffer(&core->state)->AppendSprite(*sprite);
            ++sprite;
            --remaining;
        } while (remaining >= 0);
    }

    DrawMinigameTimer(core);

    if (static_cast<u32>(core->activity_state) - HARVESTING_PAUSED_ACTIVE <= 1
        || core->phase == SPRITE_GAME_WAIT_FOR_START) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->round_banner_group.sprites.Data(),
            core->round_banner_group.sprites.Count(), core->round_banner_parameters.Get());
    }
    if (core->show_score_summary) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->summary_turnip_group.sprites.Data(),
            core->summary_turnip_group.sprites.Count(),
            core->summary_turnip_parameters.Get());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->golden_swirl_group.sprites.Data(),
        core->golden_swirl_group.sprites.Count(), core->golden_swirl_parameters.Get());

    if (core->phase - SPRITE_GAME_RESULTS > 1) {
        SmartPtr<IndexedResourceHandle> & handle = core->emotion_bubble_handle;
        if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
            core->emotion_bubble_group = handle->GetGroupData();
            UPLOAD_MINIGAME_GROUP(&core->state, core->emotion_bubble_group,
                core->tiles.emotion_bubble, HARVESTING_EMOTION_PALETTE);
        }
        if (core->animation_stage == HARVEST_ANIMATION_ACTION_STAGES - 1) {
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                core->emotion_bubble_group.sprites.Data(),
                core->emotion_bubble_group.sprites.Count(), core->emotion_bubble_parameters.Get());
        }
    } else if (core->show_score_summary) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->emotion_bubble_group.sprites.Data(),
            core->emotion_bubble_group.sprites.Count(), core->emotion_bubble_parameters.Get());
    }

    if (core->phase != SPRITE_GAME_PLAYING && core->phase != SPRITE_GAME_INSTRUCTIONS) {
        IndexedResourceHandle * handle = core->harvesting_sprite_handle.Get();
        ResolveIndexedResourceHandle(handle, SelectHarvestingSpriteAnimation(*core));
    } else if (core->animation_dirty) {
        IndexedResourceHandle * handle = core->harvesting_sprite_handle.Get();
        ResolveIndexedResourceHandle(handle, SelectHarvestingSpriteAnimation(*core));
        core->animation_dirty = 0;
    }

    {
        SmartPtr<IndexedResourceHandle> & handle = core->harvesting_sprite_handle;
        if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
            core->harvesting_sprite_group = handle->GetGroupData();
            UPLOAD_MINIGAME_GROUP(&core->state, core->harvesting_sprite_group,
                core->tiles.harvesting_sprite, HARVESTING_SPRITE_PALETTE);
        }
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->harvesting_sprite_group.sprites.Data(),
        core->harvesting_sprite_group.sprites.Count(), core->harvesting_sprite_parameters.Get());

    if (core->show_result_sprite) {
        SmartPtr<IndexedResourceSpriteParameters> & parameters = core->actor_shadow_parameters;
        parameters->x = core->result_sprite_x;
        parameters->y = HARVESTING_RESULT_SPRITE_Y;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->actor_shadow_group.sprites.Data(),
            core->actor_shadow_group.sprites.Count(), parameters.Get());
    }
    if (core->show_result_banner) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->result_banner_group.sprites.Data(),
            core->result_banner_group.sprites.Count(), core->result_banner_parameters.Get());
    }
}

extern "C" void UpdateHarvestingCountdown(HarvestSpriteHarvestingCore * core, i32 frame)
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
            core->phase = SPRITE_GAME_RESULTS;
            core->animation_stage = 0;
            core->music_player_0.SetTempo(256);
            core->music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
        }
    }
}

void HarvestSpriteHarvestingCore::ConfigureDifficulty()
{
    HarvestSpriteInstructionPortraitOrder order = gHarvestingInstructionPortraitOrder;
    instruction_portrait_index = order.by_sprite_variant[sprite_variant];
    if (experience < SPRITE_GAME_LEVEL_2_MIN_WINS)
        target_score = 2;
    else if (experience >= SPRITE_GAME_LEVEL_2_MIN_WINS && experience < SPRITE_GAME_LEVEL_3_MIN_WINS)
        target_score = 3;
    else if (experience >= SPRITE_GAME_LEVEL_3_MIN_WINS && experience < SPRITE_GAME_LEVEL_4_MIN_WINS)
        target_score = 4;
    else if (experience >= SPRITE_GAME_LEVEL_4_MIN_WINS && experience < SPRITE_GAME_LEVEL_5_MIN_WINS)
        target_score = 5;
    else if (experience >= SPRITE_GAME_LEVEL_5_MIN_WINS && experience < SPRITE_GAME_LEVEL_6_MIN_WINS)
        target_score = 7;
    else if (experience >= SPRITE_GAME_LEVEL_6_MIN_WINS && experience < SPRITE_GAME_LEVEL_7_MIN_WINS)
        target_score = 9;
    else if (experience >= SPRITE_GAME_LEVEL_7_MIN_WINS && experience < SPRITE_GAME_LEVEL_8_MIN_WINS)
        target_score = 10;
    else
        target_score = 11;
}

void HarvestSpriteHarvestingCore::ResetState()
{
    phase = SPRITE_GAME_INSTRUCTIONS;
    activity_state = HARVESTING_ACTIVE;
    result_stage = SPRITE_GAME_BEFORE_SUMMARY;
    animation_stage = 0;
    press_interval_frames = 0;
    press_count = 0;
    slow_press_count = 0;
    rapid_press_count = 0;
    seconds_remaining = HARVESTING_ROUND_SECONDS;
    harvested_count = 0;
    mistake_count = 0;
    result_sprite_x = 0x85;
    action_active = 0;
    harvest_succeeded = 0;
    show_score_summary = 0;
    animation_dirty = 1;
    show_result_banner = 0;
    show_result_sprite = 1;
    force_idle_animation = 0;
    succeeded = 0;
}

extern "C" u16 GetHarvestingInstructionPortrait(HarvestSpriteHarvestingCore * core);

extern "C" void RunHarvestingMinigameInstructions(HarvestSpriteHarvestingCore * core)
{
    i32 page = HARVESTING_LESSON_OFFER_EXPLANATION;
    i32 frame = 0;
    core->instruction_fatigue_animation = 0;
    core->instruction_success_animation = 0;
    i32 rested = 0;
    u16 result_x_q8 = 133 << 8;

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
    window->ShowPortrait(GetHarvestingInstructionPortrait(core));

    while (core->phase == SPRITE_GAME_INSTRUCTIONS) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);

        i32 previous_state = core->ui_state->GetState();
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music)) {
        case UI_WINDOW_HIDDEN:
            if (page == HARVESTING_LESSON_FINISHED) {
                core->phase = SPRITE_GAME_TARGET_SCORE;
            } else {
                OpenUiWindow(core->ui_state.Get());
                if (page == HARVESTING_LESSON_ASK_TO_REPEAT) {
                    if (!core->blend.IsQueued()) {
                        core->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&core->state)->Append(core->blend.object);
                    }
                    while (core->blend.IsQueued()) {
                        UpdateHardwareFrame(core);
                        DrawHarvestingMinigameFrame(core);
                    }
                    HardwareBlendObject * fade = core->blend.object;
                    i16 step = BLEND_STEP_NORMAL;
                    fade->Begin(step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&core->state)->Append(core->blend.object);
                }
            }
            break;
        case UI_WINDOW_READY:
            switch (previous_state) {
            default:
                CloseUiWindow(core->ui_state.Get());
                break;
            case UI_WINDOW_OPENING:
                switch (page) {
                case HARVESTING_LESSON_OFFER_EXPLANATION:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion,
                        gText_HarvestSpriteMiniGame_Harvest_Yes,
                        gText_HarvestSpriteMiniGame_Harvest_No, nullptr, nullptr, nullptr);
                    break;
                case HARVESTING_LESSON_INTRODUCTION:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Introduction);
                    ++page;
                    break;
                case HARVESTING_LESSON_INSTRUCTIONS:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Instructions);
                    ++page;
                    break;
                case HARVESTING_LESSON_FATIGUE_WARNING:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_FatigueWarning);
                    frame = 0;
                    ++page;
                    break;
                case HARVESTING_LESSON_REST_INSTRUCTIONS:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_RestInstructions);
                    core->ui_state->DisableResume();
                    frame = 0;
                    ++page;
                    core->instruction_fatigue_animation = 0;
                    break;
                case HARVESTING_LESSON_ASK_TO_REPEAT:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_UnderstandQuestion,
                        gText_HarvestSpriteMiniGame_Harvest_UnderstandYes,
                        gText_HarvestSpriteMiniGame_Harvest_UnderstandAgain, nullptr, nullptr, nullptr);
                    core->instruction_success_animation = 0;
                    core->animation_stage = 0;
                    core->action_active = 0;
                    core->animation_dirty = 1;
                    ++page;
                    frame = 0;
                    break;
                case HARVESTING_LESSON_START_MESSAGE:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Start);
                    ++page;
                    frame = 0;
                    break;
                }
                break;
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
                break;
            case UI_WINDOW_CHOICES:
                switch (core->ui_state->GetChoiceResult()) {
                case CHOICE_OPTION_1:
                    if (page == HARVESTING_LESSON_OFFER_EXPLANATION)
                        page = HARVESTING_LESSON_INTRODUCTION;
                    else if (page == HARVESTING_LESSON_WAIT_FOR_CHOICE)
                        page = HARVESTING_LESSON_START_MESSAGE;
                    break;
                case CHOICE_OPTION_2:
                    if (page == HARVESTING_LESSON_OFFER_EXPLANATION)
                        page = HARVESTING_LESSON_START_MESSAGE;
                    else if (page == HARVESTING_LESSON_WAIT_FOR_CHOICE) {
                        page = HARVESTING_LESSON_INTRODUCTION;
                        rested = 0;
                    }
                    break;
                }
                break;
            }
            break;
        case UI_WINDOW_PRINTING:
            if (previous_state == UI_WINDOW_WAITING && !rested && page == HARVESTING_LESSON_REST_INSTRUCTIONS)
                core->ui_state->DisableResume();
            break;
        case UI_WINDOW_OPENING:
        case UI_WINDOW_CLOSING:
        case UI_WINDOW_WAITING:
        case UI_WINDOW_CHOICES:
            break;
        }

        switch (page - 1) {
        case HARVESTING_LESSON_INSTRUCTIONS:
            if (frame == 0) {
                core->action_active = 1;
                core->animation_dirty = 1;
                frame = 1;
            }
            core->music_player_2.StartIfChangedOrPaused(AUDIO_SFX_HARVEST_MINIGAME_ACTION);
            break;
        case HARVESTING_LESSON_FATIGUE_WARNING:
            if (!core->instruction_fatigue_animation)
                core->music_player_2.StartIfChangedOrPaused(AUDIO_SFX_HARVEST_MINIGAME_ACTION);
            if (frame == 30) {
                core->animation_stage = 1;
                core->animation_dirty = 1;
            } else if (frame == 60) {
                core->animation_stage = 2;
                core->animation_dirty = 1;
            } else if (frame == 90) {
                core->animation_stage = 3;
                core->animation_dirty = 1;
            } else if (frame == 120) {
                core->instruction_fatigue_animation = 1;
                core->animation_dirty = 1;
                core->music_player_2.Start(AUDIO_SFX_ERROR);
            } else if (frame >= 121 && frame < 150) {
                result_x_q8 += 32;
                core->result_sprite_x = result_x_q8 >> 8;
            } else if (frame == 150) {
                result_x_q8 = 133 << 8;
                core->result_sprite_x = 133;
                core->instruction_fatigue_animation = 0;
                core->animation_stage = 0;
                core->animation_dirty = 1;
                frame = 0;
                rested = 1;
                core->ui_state->EnableResume();
            }
            ++frame;
            break;
        case HARVESTING_LESSON_REST_INSTRUCTIONS:
            if (!core->instruction_success_animation)
                core->music_player_2.StartIfChangedOrPaused(AUDIO_SFX_HARVEST_MINIGAME_ACTION);
            if (frame == 0) {
                core->instruction_success_animation = 0;
                core->animation_stage = 0;
                core->animation_dirty = 1;
            } else if (frame == 30) {
                core->animation_stage = 1;
                core->animation_dirty = 1;
            } else if (frame == 60) {
                core->animation_stage = 2;
                core->animation_dirty = 1;
            } else if (frame == 90) {
                core->animation_stage = 3;
                core->animation_dirty = 1;
            } else if (frame == 120) {
                core->animation_stage = 2;
                core->animation_dirty = 1;
            } else if (frame == 150) {
                core->animation_stage = 1;
                core->animation_dirty = 1;
            } else if (frame == 180) {
                core->instruction_success_animation = 1;
                core->animation_dirty = 1;
                core->music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
            } else if (frame == 210) {
                core->ui_state->EnableResume();
                frame = -1;
            }
            ++frame;
            break;
        }
        DrawHarvestingMinigameFrame(core);
    }
}

extern "C" void ShowHarvestingMinigameTargetScore(HarvestSpriteHarvestingCore * core)
{
#ifdef UNIFY_REGIONS
    char digits[3 * MENU_DIGIT_WIDTH + 1];
    char score_message[sizeof(gText_HarvestSpriteMiniGame_Harvest_ScorePrefix) - 1
        + 3 * MENU_DIGIT_WIDTH + sizeof(gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix)];

    FormatMenuDecimal(core->target_score, digits, 0);
    strcpy(score_message, gText_HarvestSpriteMiniGame_Harvest_ScorePrefix);
    strcat(score_message, digits);
    strcat(score_message, gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix);
#else
    char digits[HARVESTING_TARGET_DIGIT_CAPACITY];
    char prefix_copy[HARVESTING_TARGET_PREFIX_CAPACITY];
    char suffix_copy[HARVESTING_TARGET_SUFFIX_CAPACITY];
    char score_message[36] ALIGN(4);

    FormatMenuDecimal(core->target_score, digits, 0);

    // Form each stack-buffer argument before loading its source symbol.
    char * const prefix_copy_buffer = prefix_copy;
    char const * const & prefix = gText_HarvestSpriteMiniGame_Harvest_ScorePrefix;
    memcpy(prefix_copy_buffer, prefix, HARVESTING_TARGET_PREFIX_BYTES);
    char * const suffix_copy_buffer = suffix_copy;
    char const * suffix = gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix;
    memcpy(suffix_copy_buffer, suffix, HARVESTING_TARGET_SUFFIX_BYTES);

    // The command prefix is written twice before the score is appended.
    typedef char AlignedChar ALIGN(4);
    AlignedChar const * const control = prefix;
    memcpy(score_message, control, HARVESTING_TARGET_PREFIX_BYTES);
    memcpy(score_message, control, HARVESTING_TARGET_PREFIX_BYTES);
#if defined(REGION_JP)
    strcat(score_message, digits);
    strcat(score_message, suffix);
#elif defined(REGION_US)
    strcat(score_message, suffix);
    strcat(score_message, digits);
#endif
#endif
    bool score_pending = true;
    i32 elapsed_frames = 0;
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);

    {
        HideUiWindowPortrait(core->ui_state.Get());
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        window->Update(&hardware->input, sprites, display, commands, interrupts, music);
    }

    DrawHarvestingMinigameFrame(core);
    while (core->phase == SPRITE_GAME_TARGET_SCORE)
    {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);

        i32 previous_state = core->ui_state.Get()->GetState();
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;

        u32 next_state = window->Update(&hardware->input, sprites, display, commands, interrupts, music);

        switch (next_state) {
        case UI_WINDOW_HIDDEN:
            if (!score_pending)
                core->phase = SPRITE_GAME_WAIT_FOR_START;
            else
                OpenUiWindow(core->ui_state.Get());
            break;
        case UI_WINDOW_READY:
            if (previous_state == UI_WINDOW_OPENING) {
                SetUiWindowText(core->ui_state.Get(), score_message);
                core->ui_state->DisableResume();
                score_pending = false;
            }
            break;
        case UI_WINDOW_OPENING:
        case UI_WINDOW_CLOSING:
        case UI_WINDOW_PRINTING:
        case UI_WINDOW_WAITING:
        case UI_WINDOW_CHOICES:
            break;
        }

        if (!score_pending && ++elapsed_frames > 120) {
            core->ui_state->EnableResume();
            CloseUiWindow(core->ui_state.Get());
        }

        DrawHarvestingMinigameFrame(core);
    }
}

void HarvestSpriteHarvestingCore::WaitForStart()
{
    i32 frames = 0;
    GetHardwareDisplayState(&this->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    DrawHarvestingMinigameFrame(this);
    music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
    while (phase == SPRITE_GAME_WAIT_FOR_START) {
        UpdateHardwareFrame(this);
        DrawHarvestingMinigameFrame(this);
        if (++frames > 120)
            phase = SPRITE_GAME_PLAYING;
    }
}

extern "C" void RunHarvestingMinigameRound(HarvestSpriteHarvestingCore * core)
{
    i32 countdown_frame;
    i32 recovery_frame;
    recovery_frame = 0;
    countdown_frame = 0;
    u16 effect_x_q8 = HARVESTING_EFFECT_START_X * 256;
    IndexedResourceHandle * handle = new IndexedResourceHandle(
        core->pause_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->round_banner_handle = handle;
    ResolveIndexedResourceHandle(handle, 0);
    core->round_banner_group = core->round_banner_handle->GetGroupData();

    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, SPRITE_GAME_ROUND_PALETTE);

    DrawHarvestingMinigameFrame(core);
    while (core->phase == SPRITE_GAME_PLAYING) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->activity_state) {
        case HARVESTING_ACTIVE:
            HandleHarvestingRoundInput(core);
            ++core->press_interval_frames;
            ++countdown_frame;
            UpdateHarvestingCountdown(core, countdown_frame);
            if (countdown_frame == SPRITE_GAME_FRAMES_PER_SECOND)
                countdown_frame = 0;
            if (core->action_active != 0)
                core->music_player_2.StartIfChangedOrPaused(AUDIO_SFX_HARVEST_MINIGAME_ACTION);
            break;
        case HARVESTING_RECOVERING:
            core->TogglePause();
            if (!(GetHardwarePressedKeys(&core->state) & START_BUTTON)) {
                ++countdown_frame;
                UpdateHarvestingCountdown(core, countdown_frame);
                if (countdown_frame == SPRITE_GAME_FRAMES_PER_SECOND)
                    countdown_frame = 0;
                if (core->harvest_succeeded == 0 && recovery_frame <= 32) {
                    effect_x_q8 += HARVESTING_EFFECT_DELTA_X_Q8;
                    core->result_sprite_x = effect_x_q8 >> 8;
                }
                if (core->harvest_succeeded == 0 && recovery_frame == 33) {
                    core->force_idle_animation = 1;
                    core->animation_dirty = 1;
                    effect_x_q8 = HARVESTING_EFFECT_START_X * 256;
                    core->result_sprite_x = HARVESTING_EFFECT_START_X;
                }
                if (++recovery_frame == SPRITE_GAME_FRAMES_PER_SECOND) {
                    recovery_frame = 0;
                    core->animation_dirty = 1;
                    core->activity_state = HARVESTING_ACTIVE;
                }
            }
            break;
        case HARVESTING_PAUSED_ACTIVE:
        case HARVESTING_PAUSED_RECOVERY:
            core->TogglePause();
            break;
        }
        DrawHarvestingMinigameFrame(core);
    }
}

// Keep the score snapshots as out-of-line copies.
namespace HarvestResults
{
extern "C" void * memcpy(void *, void const *, u32);
}

struct HarvestingResultScores {
    i32 values[HARVESTING_SCORE_ROW_COUNT];

    void Set(u32 row, i32 value)
    {
        values[row] = value;
    }
};

template <HarvestScoreDrawStep Step>
static inline void DrawHarvestingResultNumber(HarvestSpriteHarvestingCore * core, u32 row, i32 value,
                                              char * text,
                                              ObjTileCollectionEntry const * tile_slot = nullptr)
{
    FormatMenuDecimal(value, text, 0);
    core->result_tiles[row].Clear();
    if (row != HARVESTING_SCORE_MISTAKES) {
        i32 x = UiTextTileBuffer<4>::TileWidth * 8 - strlen(text) * 8;
        core->result_tiles[row].DrawStringExt(x, 0, text, 0, 5);
    } else {
        i32 x = UiTextTileBuffer<4>::TileWidth * 8 - strlen(text) * 8;
        core->result_tiles[HARVESTING_SCORE_MISTAKES].DrawStringExt(x, 0, text, 0, 7);
    }
    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
    void const * pixels = core->result_tiles[row].TileData();

    // The zero high half keeps the score tile lookup inside the update loop.
    u32 offset = static_cast<u16>(row) >> 16;
    ObjTileCollectionEntry const * target =
        Step == HARVESTING_SCORE_INITIALIZE ? tile_slot : &core->tiles.result_score + offset;
    u32 tile = row * UiTextTileBuffer<4>::TileCount + target->GetTileIndex();
    u32 bytes = core->result_tiles[row].TileBytes();
    UploadMinigameTiles(queue, pixels, tile, bytes);
}

extern "C" void ShowHarvestingMinigameResults(HarvestSpriteHarvestingCore * core)
{
    core->score = core->harvested_count - core->mistake_count;
    if (core->score < 0)
        core->score = 0;

    HarvestingResultScores target;
    HarvestingResultScores snapshot;
    {
        HarvestingResultScores values;
        values.Set(HARVESTING_SCORE_HARVESTED, core->harvested_count);
        values.Set(HARVESTING_SCORE_MISTAKES, core->mistake_count);
        values.Set(HARVESTING_SCORE_TOTAL, core->score);
        HarvestResults::memcpy(snapshot.values, values.values, sizeof(values));
    }
    HarvestResults::memcpy(&target, &snapshot, sizeof(snapshot));

    i32 row;
    i32 increment_frames = 0;

    WriteHardwareDisplayFlags(GetHardwareDisplayState(&core->state)->registers.control.dispcnt,
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    core->ui_state = nullptr;
    core->ui_state = new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection());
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

    {
        IndexedResourceHandle * handle =
            new IndexedResourceHandle(core->common_sprite_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->summary_turnip_handle = handle;
        ResolveIndexedResourceHandle(handle, ICON_FOOD_TURNIP);
        IndexedResourceSpriteParameters * decoration = new IndexedResourceSpriteParameters();
        core->summary_turnip_parameters = decoration;
        decoration->x = 96;
        decoration->y = 117;
        decoration->tile_offset = core->tiles.summary_turnip.GetTileIndex();
        core->summary_turnip_parameters->palette_offset = HARVESTING_TURNIP_PALETTE;
        core->summary_turnip_parameters->mosaic = true;
        core->summary_turnip_group = core->summary_turnip_handle->GetGroupData();
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & tiles = core->summary_turnip_group.tiles;
        IndexedResourceTileUnit const * pixels = tiles.data;
        u32 index = core->tiles.summary_turnip.GetTileIndex();
        UploadMinigameTiles(queue, pixels, index, tiles.GetByteCount());
    }
    UploadMinigamePalette(GetHardwareDmaQueue(&core->state),
        core->summary_turnip_group.palettes,
                                 OBJ_PLTT_BANKS[HARVESTING_TURNIP_PALETTE]);

    core->emotion_bubble_parameters->x = 88;
    core->emotion_bubble_parameters->y = 125;
    {
        IndexedResourceSpriteParameters * emotion = core->emotion_bubble_parameters.Get();
        emotion->tile_offset = core->tiles.emotion_bubble.GetTileIndex();
    }
    core->emotion_bubble_parameters->mosaic = true;
    core->emotion_bubble_group = core->emotion_bubble_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & tiles = core->emotion_bubble_group.tiles;
        IndexedResourceTileUnit const * pixels = tiles.data;
        u32 index = core->tiles.emotion_bubble.GetTileIndex();
        UploadMinigameTiles(queue, pixels, index, tiles.GetByteCount());
    }

    char text[8];
    for (row = 0; row < HARVESTING_SCORE_ROW_COUNT; ++row) {
        FillHardwareDma3(0, &core->result_sprites[row], sizeof(core->result_sprites[row]));
        ObjTileCollectionEntry const * slot = &core->tiles.result_score;
        DrawHarvestingResultNumber<HARVESTING_SCORE_INITIALIZE>(core, row, 0, text, slot);
        // Build the OAM destination before resolving the tile, including the fixed total on the right.
        u8 * output;
        if (row != HARVESTING_SCORE_TOTAL) {
            output = reinterpret_cast<u8 *>(core) + row * sizeof(core->result_sprites[row]);
            output += offsetof(HarvestSpriteHarvestingCore, result_sprites);
            *reinterpret_cast<HardwareSpriteOamEntry *>(output) = InitializeMosaicSpriteOam(
                104, 109 + row * 16, slot->GetTileIndex() + row * 8, 2, 0, 2, 1);
        } else {
            output = reinterpret_cast<u8 *>(&core->result_sprites[HARVESTING_SCORE_TOTAL]);
            *reinterpret_cast<HardwareSpriteOamEntry *>(output) =
                InitializeMosaicSpriteOam(184, 141, slot->GetTileIndex() + row * 8, 2, 0, 2, 1);
        }
    }

    if (core->score < core->target_score) {
        core->result_banner_handle =
            new IndexedResourceHandle(core->miss_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    } else {
        core->result_banner_handle =
            new IndexedResourceHandle(core->clear_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->succeeded = true;
    }
    core->result_banner_parameters = new IndexedResourceSpriteParameters();
    ResolveIndexedResourceHandle(core->result_banner_handle.Get(), 0);
    core->result_banner_parameters->x = 64;
    core->result_banner_parameters->y = 64;
    {
        IndexedResourceSpriteParameters * banner = core->result_banner_parameters.Get();
        banner->tile_offset = core->tiles.result_banner.GetTileIndex();
    }
    core->result_banner_parameters->palette_offset = HARVESTING_BANNER_PALETTE;
    core->result_banner_parameters->mosaic = true;
    core->result_banner_group = core->result_banner_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & tiles = core->result_banner_group.tiles;
        IndexedResourceTileUnit const * pixels = tiles.data;
        u32 index = core->tiles.result_banner.GetTileIndex();
        UploadMinigameTiles(queue, pixels, index, tiles.GetByteCount());
    }
    UploadMinigamePalette(GetHardwareDmaQueue(&core->state), core->result_banner_group.palettes,
        OBJ_PLTT_BANKS[HARVESTING_BANNER_PALETTE]);

    core->music_player_0.SetVolume(205, 0xFFFF);
    DrawHarvestingMinigameFrame(core);

    i32 opening_frames = 0, result_frames = 0;
    HarvestingResultScores shown;
    for (row = 0; row < HARVESTING_SCORE_ROW_COUNT; ++row)
        shown.values[row] = 0;
    i32 current_row = HARVESTING_SCORE_HARVESTED;
    while (core->phase == SPRITE_GAME_RESULTS) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        if (core->result_stage == SPRITE_GAME_BEFORE_SUMMARY) {
            if (++opening_frames == 120) {
                opening_frames = 0;
                core->result_stage = SPRITE_GAME_COUNT_SCORES;
            }
        } else {
            u32 keys = GetHardwareRepeatedKeys(&core->state);
            GameSceneTalkWindowOwner const & owner = core->ui_state;
            u32 previous_state = owner->GetState();
            UiStateOwner * window = owner.Get();
            HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
            HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
            HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
            HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
            HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
            HardwareMusicPlayerSlot * music = &core->music_player_1;
            switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music)) {
            case UI_WINDOW_HIDDEN:
                OpenUiWindow(core->ui_state.Get());
                break;
            case UI_WINDOW_READY:
                if (previous_state == UI_WINDOW_OPENING) {
                    SetUiWindowText(core->ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_Harvest_ScoreSummary);
                    core->ui_state->DisableResume();
                    core->show_score_summary = previous_state;
                }
                break;
            case UI_WINDOW_OPENING:
            case UI_WINDOW_CLOSING:
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
            case UI_WINDOW_CHOICES:
                break;
            }
            switch (static_cast<i32>(core->result_stage)) {
            case SPRITE_GAME_COUNT_SCORES:
                if (core->show_score_summary) {
                    if (++increment_frames == 20) {
                        increment_frames = 0;
                        ++shown.values[current_row];
                        core->music_player_2.Start(AUDIO_SFX_PICK_UP_ITEM);
                        DrawHarvestingResultNumber<HARVESTING_SCORE_UPDATE>(core, current_row,
                            shown.values[current_row], text);
                    }
                    if (shown.values[current_row] == target.values[current_row])
                        ++current_row;
                    if (keys & SPRITE_GAME_RESULT_KEYS) {
                        for (row = 0; row < HARVESTING_SCORE_ROW_COUNT; ++row) {
                            shown.values[row] = target.values[row];
                            DrawHarvestingResultNumber<HARVESTING_SCORE_UPDATE>(core, row,
                                shown.values[row], text);
                        }
                    }
                    if (shown.values[HARVESTING_SCORE_HARVESTED] == target.values[HARVESTING_SCORE_HARVESTED]
                        && shown.values[HARVESTING_SCORE_MISTAKES] == target.values[HARVESTING_SCORE_MISTAKES]
                        && shown.values[HARVESTING_SCORE_TOTAL] == target.values[HARVESTING_SCORE_TOTAL])
                        core->result_stage = SPRITE_GAME_SHOW_BANNER;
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
                    core->result_stage = SPRITE_GAME_WAIT_FOR_EXIT;
                }
                break;
            case SPRITE_GAME_WAIT_FOR_EXIT:
                ++result_frames;
                if ((keys & SPRITE_GAME_RESULT_KEYS) || result_frames == 600)
                    core->phase = SPRITE_GAME_EXIT;
                break;
            }
        }
        DrawHarvestingMinigameFrame(core);
    }
}

void HarvestSpriteHarvestingCore::UpdateHarvestCompletion()
{
    if (press_count == HARVESTING_PRESSES_PER_CROP - 1) {
        if (animation_stage == HARVEST_ANIMATION_ACTION_STAGES - 1)
            harvest_succeeded = 0;
        else
            harvest_succeeded = 1;
    } else if (press_count == HARVESTING_PRESSES_PER_CROP) {
        slow_press_count = 0;
        rapid_press_count = 0;
        press_count = 0;
        action_active = 0;
        if (harvest_succeeded == 0) {
            ++mistake_count;
            music_player_2.Start(AUDIO_SFX_ERROR);
        } else {
            ++harvested_count;
            music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
        }
        animation_stage = 0;
        animation_dirty = 1;
        activity_state = HARVESTING_RECOVERING;
    }
}

extern "C" u16 SelectHarvestingSpriteAnimation(HarvestSpriteHarvestingCore & core)
{
    switch (core.phase) {
    case SPRITE_GAME_INSTRUCTIONS: {
        if (core.instruction_success_animation != 0)
            return gHarvestingSpriteAnimations[HARVEST_ANIMATION_SUCCESS]
                + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
        if (core.instruction_fatigue_animation != 0)
            return gHarvestingSpriteAnimations[HARVEST_ANIMATION_FATIGUE]
                + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
        u16 const * offset = gHarvestingSpriteAnimations;
        i32 row = core.action_active * HARVEST_ANIMATION_ACTION_STAGES;
        i32 column = core.animation_stage + HARVEST_ANIMATION_ACTION_FIRST;
        std::advance(offset, row + column);
        return *offset + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
    }
    case SPRITE_GAME_PLAYING:
        switch (core.activity_state) {
        case HARVESTING_ACTIVE: {
            u16 const * offset = gHarvestingSpriteAnimations;
            i32 row = core.action_active * HARVEST_ANIMATION_ACTION_STAGES;
            i32 column = core.animation_stage + HARVEST_ANIMATION_ACTION_FIRST;
            std::advance(offset, row + column);
            return *offset + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
        }
        case HARVESTING_RECOVERING: {
            if (core.force_idle_animation != 0) {
                core.force_idle_animation = 0;
                return gHarvestingSpriteAnimations[HARVEST_ANIMATION_ACTION_FIRST]
                    + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
            }
            if (core.harvest_succeeded != 0)
                return gHarvestingSpriteAnimations[HARVEST_ANIMATION_SUCCESS]
                    + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
            u32 alternate = static_cast<u16>(rand()) >> 15;
            return gHarvestingSpriteAnimations[HARVEST_ANIMATION_ALTERNATE_FIRST + alternate]
                + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
        }
        default:
            return gHarvestingSpriteAnimations[HARVEST_ANIMATION_ACTION_FIRST]
                + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
        }
    default:
        return gHarvestingSpriteAnimations[HARVEST_ANIMATION_ACTION_FIRST]
            + core.sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
    }
}

extern "C" u16 GetHarvestingInstructionPortrait(HarvestSpriteHarvestingCore * core)
{
    return gHarvestingInstructionPortraits[core->instruction_portrait_index];
}

extern "C" void HandleHarvestingRoundInput(HarvestSpriteHarvestingCore * core)
{
    u32 keys = GetHardwarePressedKeys(&core->state);
    core->TogglePause();
    if ((keys & START_BUTTON) == 0)
        core->UpdateHarvestInput();
}

void HarvestSpriteHarvestingCore::UpdateHarvestInput()
{
    u32 keys = GetHardwarePressedKeys(&this->state);
    if ((keys & A_BUTTON) == 0) {
        if (action_active != 0) {
            ++idle_input_frames;
            if (idle_input_frames == HARVESTING_IDLE_FRAMES) {
                action_active = 0;
                animation_dirty = 1;
                idle_input_frames = 0;
            }
        }
    } else {
        if (action_active == 0)
            animation_dirty = 1;
        action_active = 1;
        idle_input_frames = 0;
        ++press_count;
        if (press_count > 1) {
            if (press_count <= HARVESTING_PRESSES_PER_CROP) {
                if (press_interval_frames <= HARVESTING_RAPID_INTERVAL_FRAMES) {
                    ++rapid_press_count;
                    slow_press_count = 0;
                    if (rapid_press_count >= HARVESTING_RAPID_STREAK) {
                        rapid_press_count = 0;
                        if (animation_stage < HARVEST_ANIMATION_ACTION_STAGES - 1) {
                            ++animation_stage;
                            animation_dirty = 1;
                        }
                    }
                } else {
                    ++slow_press_count;
                    rapid_press_count = 0;
                    if (slow_press_count >= HARVESTING_SLOW_STREAK) {
                        slow_press_count = 0;
                        if (animation_stage > 0) {
                            --animation_stage;
                            animation_dirty = 1;
                        }
                    }
                }
                press_interval_frames = 0;
            }
        }
        UpdateHarvestCompletion();
    }
}

void HarvestSpriteHarvestingCore::TogglePause()
{
    if (GetHardwarePressedKeys(&this->state) & START_BUTTON) {
        music_player_3.Start(AUDIO_SFX_ATTENTION_CHIME);
        switch (activity_state) {
        case HARVESTING_ACTIVE:
            activity_state = HARVESTING_PAUSED_ACTIVE;
            break;
        case HARVESTING_RECOVERING:
            activity_state = HARVESTING_PAUSED_RECOVERY;
            harvesting_sprite_handle->SetPlaybackStep(0);
            break;
        case HARVESTING_PAUSED_RECOVERY:
            activity_state = HARVESTING_RECOVERING;
            harvesting_sprite_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
            break;
        case HARVESTING_PAUSED_ACTIVE:
            activity_state = HARVESTING_ACTIVE;
            break;
        }
    }
}

HarvestSpriteHarvestingUiScene::HarvestSpriteHarvestingUiScene(HarvestSpriteHarvestingSetup const & setup)
{
    core = new HarvestSpriteHarvestingCore(setup);
}

HarvestSpriteHarvestingUiScene::~HarvestSpriteHarvestingUiScene()
{
    delete core;
}

bool HarvestSpriteHarvestingUiScene::Succeeded()
{
    return core->Succeeded();
}

u32 HarvestSpriteHarvestingUiScene::GetScore()
{
    return core->score;
}

SceneTransitionOwner HarvestSpriteHarvestingUiScene::Run()
{
    return core->Run();
}

HarvestSpriteInstructionPortraitOrder const gHarvestingInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

#ifndef UNIFY_REGIONS
#include FOMT_TEXT_INCLUDE(scene_harvesting_minigame_2.cc)
#endif

// The first three entries select the success and alternate result animations.
// The remaining entries are two rows of four action stages.
u16 const gHarvestingSpriteAnimations[HARVEST_ANIMATION_COUNT] ALIGN(1) = {
    ANIMATION_STAID_HARVEST_SUCCESS_LEFT,
    ANIMATION_STAID_HARVEST_ALTERNATE_LEFT,
    ANIMATION_STAID_HARVEST_FATIGUE_LEFT,
    ANIMATION_STAID_HARVEST_REST_0_LEFT,
    ANIMATION_STAID_HARVEST_REST_1_LEFT,
    ANIMATION_STAID_HARVEST_REST_2_LEFT,
    ANIMATION_STAID_HARVEST_REST_3_LEFT,
    ANIMATION_STAID_HARVEST_PULL_0_LEFT,
    ANIMATION_STAID_HARVEST_PULL_1_LEFT,
    ANIMATION_STAID_HARVEST_PULL_2_LEFT,
    ANIMATION_STAID_HARVEST_PULL_3_LEFT,
};

u16 const gHarvestingInstructionPortraits[SPRITE_GAME_VARIANT_COUNT] ALIGN(2) = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
