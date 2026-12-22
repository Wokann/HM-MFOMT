#include <string.h>

#include "prelude.h"
#include "hardware_input.hh"
#include <iterator>
#include "scene_minigames.hh"
#include "obj_palette_collection.hh"
#include "scene_harvesting_minigame.hh"
#include "harvest_sprite_minigame_graphics.hh"
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "constants/animations.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "compression.hh"
#include "hardware_dma.hh"
#include "decimal_text.hh"
#include "hardware_dma_queue.hh"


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
      score_summary_decoration_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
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
    blend.object->Begin(0x889, 1, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    ConfigureDifficulty();
    ResetState();
    LoadHarvestingMinigameGraphics(this);
    InitializeHarvestingMinigameDisplay(this);
    music_player_0.Start(AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
    while (phase != 5) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case 0:
            RunHarvestingMinigameInstructions(this);
            break;
        case 1:
            ShowHarvestingMinigameTargetScore(this);
            break;
        case 2:
            WaitForStart();
            break;
        case 3:
            RunHarvestingMinigameRound(this);
            break;
        case 4:
            ShowHarvestingMinigameResults(this);
            break;
        }
    }
    if (!blend.object->IsLinked()) {
        {
            HardwareBlendObject & fade = *blend.object;
            i16 step = 0x889;
            fade.blend.End(step, 1, 1);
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
    core->tiles.score_summary_decoration.Reset(2);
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

    core->round_banner_handle = new IndexedResourceHandle(core->start_banner_archive.Get(), 0, 256);
    core->round_banner_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->round_banner_handle.Get(), 0);
    core->round_banner_parameters->x = 64;
    core->round_banner_parameters->y = 64;
    core->round_banner_parameters->tile_offset = core->tiles.round_banner.GetTileIndex();
    core->round_banner_parameters->palette_offset = 3;
    core->round_banner_group = core->round_banner_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, 3);

    core->golden_swirl_handle = new IndexedResourceHandle(core->golden_swirl_archive.Get(), 0, 256);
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

    core->emotion_bubble_handle = new IndexedResourceHandle(core->emotion_bubble_archive.Get(), 0, 256);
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

    core->harvesting_sprite_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, 256);
    IndexedResourceSpriteParameters * actor = new IndexedResourceSpriteParameters;
    core->harvesting_sprite_parameters = actor;
    actor->x = 133;
    actor->y = 80;
    actor->tile_offset = core->tiles.harvesting_sprite.GetTileIndex();
    core->harvesting_sprite_parameters->palette_offset = 10;
    core->harvesting_sprite_parameters->priority = 1;
    core->harvesting_sprite_parameters->mosaic = 1;

    core->actor_shadow_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, 256);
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
    enum {
        EmotionPalette = 6,
        HarvestingSpritePalette = 10,
        ResultSpriteY = 80,
    };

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

    if (static_cast<u32>(core->activity_state) - 2 <= 1 || core->phase == 2) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->round_banner_group.sprites.Data(),
            core->round_banner_group.sprites.Count(), core->round_banner_parameters.Get());
    }
    if (core->show_score_summary) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->score_summary_decoration_group.sprites.Data(),
            core->score_summary_decoration_group.sprites.Count(),
            core->score_summary_decoration_parameters.Get());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->golden_swirl_group.sprites.Data(),
        core->golden_swirl_group.sprites.Count(), core->golden_swirl_parameters.Get());

    if (core->phase - 4 > 1) {
        SmartPtr<IndexedResourceHandle> & handle = core->emotion_bubble_handle;
        if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
            core->emotion_bubble_group = handle->GetGroupData();
            UPLOAD_MINIGAME_GROUP(&core->state, core->emotion_bubble_group,
                core->tiles.emotion_bubble, EmotionPalette);
        }
        if (core->animation_stage == 3) {
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                core->emotion_bubble_group.sprites.Data(),
                core->emotion_bubble_group.sprites.Count(), core->emotion_bubble_parameters.Get());
        }
    } else if (core->show_score_summary) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->emotion_bubble_group.sprites.Data(),
            core->emotion_bubble_group.sprites.Count(), core->emotion_bubble_parameters.Get());
    }

    if (core->phase != 3 && core->phase != 0) {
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
                core->tiles.harvesting_sprite, HarvestingSpritePalette);
        }
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->harvesting_sprite_group.sprites.Data(),
        core->harvesting_sprite_group.sprites.Count(), core->harvesting_sprite_parameters.Get());

    if (core->show_result_sprite) {
        SmartPtr<IndexedResourceSpriteParameters> & parameters = core->actor_shadow_parameters;
        parameters->x = core->result_sprite_x;
        parameters->y = ResultSpriteY;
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
            core->phase = 4;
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
    if (experience <= 2)
        target_score = 2;
    else if (experience >= 3 && experience <= 5)
        target_score = 3;
    else if (experience >= 6 && experience <= 8)
        target_score = 4;
    else if (experience >= 9 && experience <= 10)
        target_score = 5;
    else if (experience >= 11 && experience <= 13)
        target_score = 7;
    else if (experience >= 14 && experience <= 16)
        target_score = 9;
    else if (experience >= 17 && experience <= 19)
        target_score = 10;
    else
        target_score = 11;
}

void HarvestSpriteHarvestingCore::ResetState()
{
    phase = 0;
    activity_state = 0;
    result_stage = 0;
    animation_stage = 0;
    press_interval_frames = 0;
    press_count = 0;
    slow_press_count = 0;
    rapid_press_count = 0;
    seconds_remaining = 60;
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
    i32 page = 0;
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

    while (core->phase == 0) {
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
        case 0:
            if (page == 8) {
                core->phase = 1;
            } else {
                OpenUiWindow(core->ui_state.Get());
                if (page == 5) {
                    if (!core->blend.IsQueued()) {
                        core->blend.End(0x889, 1, 1);
                        GetHardwareCommandList(&core->state)->Append(core->blend.object);
                    }
                    while (core->blend.IsQueued()) {
                        UpdateHardwareFrame(core);
                        DrawHarvestingMinigameFrame(core);
                    }
                    HardwareBlendObject * fade = core->blend.object;
                    i16 step = 0x889;
                    fade->Begin(step, 1, 1);
                    GetHardwareCommandList(&core->state)->Append(core->blend.object);
                }
            }
            break;
        case 3:
            switch (previous_state) {
            default:
                CloseUiWindow(core->ui_state.Get());
                break;
            case 1:
                switch (page) {
                case 0:
                    SetUiWindowPromptChoices(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion,
                        gText_HarvestSpriteMiniGame_Harvest_Yes,
                        gText_HarvestSpriteMiniGame_Harvest_No, nullptr, nullptr, nullptr);
                    break;
                case 1:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Introduction);
                    ++page;
                    break;
                case 2:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Instructions);
                    ++page;
                    break;
                case 3:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_FatigueWarning);
                    frame = 0;
                    ++page;
                    break;
                case 4:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_RestInstructions);
                    core->ui_state->DisableResume();
                    frame = 0;
                    ++page;
                    core->instruction_fatigue_animation = 0;
                    break;
                case 5:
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
                case 7:
                    SetUiWindowText(core->ui_state.Get(),
                        gText_HarvestSpriteMiniGame_Harvest_Start);
                    ++page;
                    frame = 0;
                    break;
                }
                break;
            case 4:
            case 5:
                break;
            case 6:
                switch (core->ui_state->GetChoiceResult()) {
                case 1:
                    if (page == 0)
                        page = 1;
                    else if (page == 6)
                        page = 7;
                    break;
                case 2:
                    if (page == 0)
                        page = 7;
                    else if (page == 6) {
                        page = 1;
                        rested = 0;
                    }
                    break;
                }
                break;
            }
            break;
        case 4:
            if (previous_state == 5 && !rested && page == 4)
                core->ui_state->DisableResume();
            break;
        case 1:
        case 2:
        case 5:
        case 6:
            break;
        }

        switch (page - 1) {
        case 2:
            if (frame == 0) {
                core->action_active = 1;
                core->animation_dirty = 1;
                frame = 1;
            }
            core->music_player_2.StartIfChangedOrPaused(AUDIO_SFX_HARVEST_MINIGAME_ACTION);
            break;
        case 3:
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
                core->music_player_2.Start(AUDIO_SFX_INCORRECT_ANSWER);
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
        case 4:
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
#if defined(REGION_JP)
    enum {
        DigitCapacity = 8,
        PrefixBytes = 10, PrefixCapacity = 12,
        SuffixBytes = 18, SuffixCapacity = 20,
    };
#elif defined(REGION_US)
    enum {
        DigitCapacity = 4,
        PrefixBytes = 6, PrefixCapacity = 8,
        SuffixBytes = 18, SuffixCapacity = 20,
    };
#endif
    char digits[DigitCapacity];
    char prefix_copy[PrefixCapacity];
    char suffix_copy[SuffixCapacity];
    char score_message[36] ALIGN(4);

    FormatMenuDecimal(core->target_score, digits, 0);

    // Form each stack-buffer argument before loading its source symbol.
    char * const prefix_copy_buffer = prefix_copy;
    char const * const & prefix = gText_HarvestSpriteMiniGame_Harvest_ScorePrefix;
    memcpy(prefix_copy_buffer, prefix, PrefixBytes);
    char * const suffix_copy_buffer = suffix_copy;
    char const * suffix = gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix;
    memcpy(suffix_copy_buffer, suffix, SuffixBytes);

    // The command prefix is written twice before the score is appended.
    typedef char AlignedChar ALIGN(4);
    AlignedChar const * const control = prefix;
    memcpy(score_message, control, PrefixBytes);
    memcpy(score_message, control, PrefixBytes);
#if defined(REGION_JP)
    strcat(score_message, digits);
    strcat(score_message, suffix);
#elif defined(REGION_US)
    strcat(score_message, suffix);
    strcat(score_message, digits);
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
    while (core->phase == 1)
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
        case 0:
            if (!score_pending)
                core->phase = 2;
            else
                OpenUiWindow(core->ui_state.Get());
            break;
        case 3:
            if (previous_state == 1) {
                SetUiWindowText(core->ui_state.Get(), score_message);
                core->ui_state->DisableResume();
                score_pending = false;
            }
            break;
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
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
    while (phase == 2) {
        UpdateHardwareFrame(this);
        DrawHarvestingMinigameFrame(this);
        if (++frames > 120)
            phase = 3;
    }
}

extern "C" void RunHarvestingMinigameRound(HarvestSpriteHarvestingCore * core)
{
    enum {
        Playing = 3,
        Harvesting = 0,
        Recovering = 1,
        Paused = 2,
        ResultPause = 3,
        FramesPerSecond = 60,
        RoundIndicatorPalette = 3,
        PlaybackDelta = 256,
        HarvestingSound = 189,
        InitialEffectX = 0x85,
        EffectMovement = 0x20,
    };
    i32 countdown_frame;
    i32 recovery_frame;
    recovery_frame = 0;
    countdown_frame = 0;
    u16 effect_x_q8 = InitialEffectX * 256;
    IndexedResourceHandle * handle = new IndexedResourceHandle(
        core->pause_banner_archive.Get(), 0, PlaybackDelta);
    core->round_banner_handle = handle;
    ResolveIndexedResourceHandle(handle, 0);
    core->round_banner_group = core->round_banner_handle->GetGroupData();

    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, RoundIndicatorPalette);

    DrawHarvestingMinigameFrame(core);
    while (core->phase == Playing) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->activity_state) {
        case Harvesting:
            HandleHarvestingRoundInput(core);
            ++core->press_interval_frames;
            ++countdown_frame;
            UpdateHarvestingCountdown(core, countdown_frame);
            if (countdown_frame == FramesPerSecond)
                countdown_frame = 0;
            if (core->action_active != 0)
                core->music_player_2.StartIfChangedOrPaused(HarvestingSound);
            break;
        case Recovering:
            core->TogglePause();
            if (!(GetHardwarePressedKeys(&core->state) & START_BUTTON)) {
                ++countdown_frame;
                UpdateHarvestingCountdown(core, countdown_frame);
                if (countdown_frame == FramesPerSecond)
                    countdown_frame = 0;
                if (core->harvest_succeeded == 0 && recovery_frame <= 32) {
                    effect_x_q8 += EffectMovement;
                    core->result_sprite_x = effect_x_q8 >> 8;
                }
                if (core->harvest_succeeded == 0 && recovery_frame == 33) {
                    core->force_idle_animation = 1;
                    core->animation_dirty = 1;
                    effect_x_q8 = InitialEffectX * 256;
                    core->result_sprite_x = InitialEffectX;
                }
                if (++recovery_frame == FramesPerSecond) {
                    recovery_frame = 0;
                    core->animation_dirty = 1;
                    core->activity_state = Harvesting;
                }
            }
            break;
        case Paused:
        case ResultPause:
            core->TogglePause();
            break;
        }
        DrawHarvestingMinigameFrame(core);
    }
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global ShowHarvestingMinigameResults\n"
    "    .type ShowHarvestingMinigameResults, %function\n"
    "    .thumb_func\n"
    "ShowHarvestingMinigameResults:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x10c\n"
    "    mov sl, r0\n"
    "    ldr r2, .LShowHarvestingMinigameResultsWord0\n"
    "    add r2, sl\n"
    "    ldr r4, .LShowHarvestingMinigameResultsWord1\n"
    "    add r4, sl\n"
    "    ldrb r0, [r4]\n"
    "    ldr r3, .LShowHarvestingMinigameResultsWord2\n"
    "    add r3, sl\n"
    "    ldrb r1, [r3]\n"
    "    subs r0, r0, r1\n"
    "    str r0, [r2]\n"
    "    cmp r0, #0\n"
    "    bge .LShowHarvestingMinigameResults_42\n"
    "    movs r0, #0\n"
    "    str r0, [r2]\n"
    ".LShowHarvestingMinigameResults_42:\n"
    "    ldrb r0, [r4]\n"
    "    str r0, [sp, #0x28]\n"
    "    ldrb r0, [r3]\n"
    "    str r0, [sp, #0x2c]\n"
    "    ldr r0, [r2]\n"
    "    str r0, [sp, #0x30]\n"
    "    add r5, sp, #0x1c\n"
    "    add r4, sp, #0x28\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0xc\n"
    "    bl memcpy\n"
    "    add r0, sp, #0x10\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0xc\n"
    "    bl memcpy\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0xcc]\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDisplayState\n"
    "    movs r2, #0xba\n"
    "    lsls r2, r2, #5\n"
    "    adds r1, r2, #0\n"
    "    strh r1, [r4]\n"
    "    strh r1, [r0]\n"
    "    movs r5, #0x83\n"
    "    lsls r5, r5, #3\n"
    "    add r5, sl\n"
    "    ldr r0, [r5]\n"
    "    ldr r3, [sp, #0xcc]\n"
    "    cmp r3, r0\n"
    "    beq .LShowHarvestingMinigameResults_122\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_122\n"
    "    movs r1, #3\n"
    "    bl _._12UiStateOwner\n"
    ".LShowHarvestingMinigameResults_122:\n"
    "    movs r0, #0\n"
    "    str r0, [r5]\n"
    "    movs r0, #4\n"
    "    bl __builtin_new\n"
    "    adds r5, r0, #0\n"
    "    add r0, sp, #0x28\n"
    "    bl __17ObjTileCollection\n"
    "    add r4, sp, #0x2c\n"
    "    adds r0, r4, #0\n"
    "    bl __20ObjPaletteCollection\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    add r6, sp, #0x28\n"
    "    str r6, [sp, #4]\n"
    "    str r4, [sp, #8]\n"
    "    adds r0, r5, #0\n"
    "    movs r1, #0\n"
    "    movs r2, #0x18\n"
    "    movs r3, #0\n"
    "    bl __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection\n"
    "    movs r6, #0x83\n"
    "    lsls r6, r6, #3\n"
    "    add r6, sl\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [r6]\n"
    "    cmp r5, r0\n"
    "    beq .LShowHarvestingMinigameResults_194\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_194\n"
    "    movs r1, #3\n"
    "    bl _._12UiStateOwner\n"
    ".LShowHarvestingMinigameResults_194:\n"
    "    str r5, [r6]\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._20ObjPaletteCollection\n"
    "    add r0, sp, #0x28\n"
    "    movs r1, #2\n"
    "    bl _._17ObjTileCollection\n"
    "    movs r0, #0x83\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    mov sb, r0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareCoreState\n"
    "    mov r8, r0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r6, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDisplayState\n"
    "    adds r5, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareCommandList\n"
    "    adds r4, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareInterruptList\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord3\n"
    "    add r1, sl\n"
    "    str r4, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    adds r2, r6, #0\n"
    "    adds r3, r5, #0\n"
    "    bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "    movs r0, #0x14\n"
    "    bl __builtin_new\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord4\n"
    "    add r1, sl\n"
    "    ldr r1, [r1]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    movs r2, #0\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r4, r0, #0\n"
    "    movs r7, #0x91\n"
    "    lsls r7, r7, #3\n"
    "    add r7, sl\n"
    "    ldr r0, [r7]\n"
    "    cmp r4, r0\n"
    "    beq .LShowHarvestingMinigameResults_322\n"
    "    bl __builtin_delete\n"
    ".LShowHarvestingMinigameResults_322:\n"
    "    str r4, [r7]\n"
    "    movs r1, #0xea\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    movs r0, #0x1c\n"
    "    bl __builtin_new\n"
    "    adds r4, r0, #0\n"
    "    movs r1, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r4]\n"
    "    strh r0, [r4, #2]\n"
    "    strh r0, [r4, #4]\n"
    "    strh r0, [r4, #6]\n"
    "    strh r0, [r4, #8]\n"
    "    str r0, [r4, #0xc]\n"
    "    strb r1, [r4, #0x10]\n"
    "    strb r1, [r4, #0x11]\n"
    "    str r0, [r4, #0x14]\n"
    "    strb r1, [r4, #0x18]\n"
    "    ldr r5, .LShowHarvestingMinigameResultsWord5\n"
    "    add r5, sl\n"
    "    ldr r0, [r5]\n"
    "    cmp r4, r0\n"
    "    beq .LShowHarvestingMinigameResults_380\n"
    "    bl __builtin_delete\n"
    ".LShowHarvestingMinigameResults_380:\n"
    "    str r4, [r5]\n"
    "    movs r0, #0x60\n"
    "    strh r0, [r4]\n"
    "    movs r0, #0x75\n"
    "    strh r0, [r4, #2]\n"
    "    movs r6, #0xb8\n"
    "    lsls r6, r6, #3\n"
    "    add r6, sl\n"
    "    ldr r1, [r6, #4]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    strh r0, [r4, #6]\n"
    "    ldr r1, [r5]\n"
    "    movs r0, #4\n"
    "    strh r0, [r1, #4]\n"
    "    ldr r0, [r5]\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    "    mov r2, r8\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r5, #0x92\n"
    "    lsls r5, r5, #3\n"
    "    add r5, sl\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x34\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    add r4, sp, #0x34\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldm r4!, {r0, r3, r7}\n"
    "    stm r5!, {r0, r3, r7}\n"
    "    ldm r4!, {r1, r2, r3}\n"
    "    stm r5!, {r1, r2, r3}\n"
    "    ldm r4!, {r0, r7}\n"
    "    stm r5!, {r0, r7}\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    movs r4, #0x93\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r7, [r4]\n"
    "    ldr r1, [r6, #4]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r4]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_512\n"
    "    ldrh r3, [r4, #4]\n"
    ".LShowHarvestingMinigameResults_512:\n"
    "    adds r6, r5, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord6\n"
    "    adds r2, r2, r1\n"
    "    add r0, sp, #0x28\n"
    "    adds r1, r7, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    add r2, sp, #0x28\n"
    "    mov sb, r2\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_604\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_556\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x28\n"
    "    ldm r1!, {r3, r4, r5}\n"
    "    stm r0!, {r3, r4, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_556:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    mov r6, sp\n"
    "    adds r6, #0x6c\n"
    "    str r6, [sp, #0xf8]\n"
    "    mov r7, sp\n"
    "    adds r7, #0x30\n"
    "    str r7, [sp, #0xe8]\n"
    "    b .LShowHarvestingMinigameResults_812\n"
    ".LShowHarvestingMinigameResultsWord0:\n"
    "    .word 0x604\n"
    ".LShowHarvestingMinigameResultsWord1:\n"
    "    .word 0x5fe\n"
    ".LShowHarvestingMinigameResultsWord2:\n"
    "    .word 0x5ff\n"
    ".LShowHarvestingMinigameResultsWord3:\n"
    "    .word 0x57c\n"
    ".LShowHarvestingMinigameResultsWord4:\n"
    "    .word 0x424\n"
    ".LShowHarvestingMinigameResultsWord5:\n"
    "    .word 0x48c\n"
    ".LShowHarvestingMinigameResultsWord6:\n"
    "    .word 0x6010000\n"
    ".LShowHarvestingMinigameResults_604:\n"
    "    str r1, [sp, #0x104]\n"
    "    mov r0, r8\n"
    "    str r0, [sp, #0x58]\n"
    "    ldr r0, [r6]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x54]\n"
    "    add r1, sp, #0x58\n"
    "    add r0, sp, #0x54\n"
    "    cmp r4, #1\n"
    "    bhs .LShowHarvestingMinigameResults_628\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_628:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_658\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_662\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_662\n"
    ".LShowHarvestingMinigameResults_658:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_662:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x108]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    mov r4, sp\n"
    "    adds r4, #0x6c\n"
    "    str r4, [sp, #0xf8]\n"
    "    mov r5, sp\n"
    "    adds r5, #0x30\n"
    "    str r5, [sp, #0xe8]\n"
    "    ldr r7, [sp, #0x104]\n"
    "    cmp r2, r7\n"
    "    beq .LShowHarvestingMinigameResults_714\n"
    ".LShowHarvestingMinigameResults_688:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_704\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_704:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_688\n"
    ".LShowHarvestingMinigameResults_714:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x58]\n"
    "    cmp r0, #1\n"
    "    bne .LShowHarvestingMinigameResults_742\n"
    "    cmp r5, #0\n"
    "    beq .LShowHarvestingMinigameResults_738\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_738:\n"
    "    adds r5, #0x10\n"
    "    b .LShowHarvestingMinigameResults_776\n"
    ".LShowHarvestingMinigameResults_742:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_774\n"
    ".LShowHarvestingMinigameResults_750:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_766\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_766:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_750\n"
    ".LShowHarvestingMinigameResults_774:\n"
    "    adds r5, r2, #0\n"
    ".LShowHarvestingMinigameResults_776:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_792\n"
    ".LShowHarvestingMinigameResults_786:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_786\n"
    ".LShowHarvestingMinigameResults_792:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_800\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_800:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LShowHarvestingMinigameResults_812:\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r2, #0x94\n"
    "    lsls r2, r2, #3\n"
    "    add r2, sl\n"
    "    ldr r0, [r2]\n"
    "    adds r1, r0, #0\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_838\n"
    "    ldrh r3, [r2, #4]\n"
    ".LShowHarvestingMinigameResults_838:\n"
    "    adds r6, r4, #0\n"
    "    add r0, sp, #0x28\n"
    "    ldr r2, .LShowHarvestingMinigameResultsWord7\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    add r0, sp, #0x28\n"
    "    mov sb, r0\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_888\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_876\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x28\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_876:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LShowHarvestingMinigameResults_1086\n"
    ".LShowHarvestingMinigameResultsWord7:\n"
    "    .word 0x5000280\n"
    ".LShowHarvestingMinigameResults_888:\n"
    "    str r1, [sp, #0x104]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x60]\n"
    "    ldr r0, [r6]\n"
    "    adds r5, r1, #0\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x5c]\n"
    "    add r1, sp, #0x60\n"
    "    add r0, sp, #0x5c\n"
    "    cmp r4, #1\n"
    "    bhs .LShowHarvestingMinigameResults_914\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_914:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_944\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_948\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_948\n"
    ".LShowHarvestingMinigameResults_944:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_948:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x108]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x104]\n"
    "    cmp r2, r7\n"
    "    beq .LShowHarvestingMinigameResults_988\n"
    ".LShowHarvestingMinigameResults_962:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_978\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_978:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_962\n"
    ".LShowHarvestingMinigameResults_988:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x60]\n"
    "    cmp r0, #1\n"
    "    bne .LShowHarvestingMinigameResults_1016\n"
    "    cmp r5, #0\n"
    "    beq .LShowHarvestingMinigameResults_1012\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1012:\n"
    "    adds r5, #0x10\n"
    "    b .LShowHarvestingMinigameResults_1050\n"
    ".LShowHarvestingMinigameResults_1016:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_1048\n"
    ".LShowHarvestingMinigameResults_1024:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_1040\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1040:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_1024\n"
    ".LShowHarvestingMinigameResults_1048:\n"
    "    adds r5, r2, #0\n"
    ".LShowHarvestingMinigameResults_1050:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_1066\n"
    ".LShowHarvestingMinigameResults_1060:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_1060\n"
    ".LShowHarvestingMinigameResults_1066:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_1074\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_1074:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LShowHarvestingMinigameResults_1086:\n"
    "    ldr r4, .LShowHarvestingMinigameResultsWord8\n"
    "    add r4, sl\n"
    "    ldr r1, [r4]\n"
    "    movs r0, #0x58\n"
    "    strh r0, [r1]\n"
    "    ldr r1, [r4]\n"
    "    movs r0, #0x7d\n"
    "    strh r0, [r1, #2]\n"
    "    ldr r5, [r4]\n"
    "    movs r6, #0xbb\n"
    "    lsls r6, r6, #3\n"
    "    add r6, sl\n"
    "    ldr r1, [r6, #4]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    strh r0, [r5, #6]\n"
    "    ldr r0, [r4]\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    "    mov r2, r8\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r4, #0xa6\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    movs r0, #0xa5\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x28\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    add r0, sp, #0x28\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r0, sp, #0x28\n"
    "    ldm r0!, {r3, r5, r7}\n"
    "    stm r4!, {r3, r5, r7}\n"
    "    ldm r0!, {r1, r2, r3}\n"
    "    stm r4!, {r1, r2, r3}\n"
    "    ldm r0!, {r5, r7}\n"
    "    stm r4!, {r5, r7}\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    movs r4, #0xa7\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r7, [r4]\n"
    "    ldr r1, [r6, #4]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r4]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_1226\n"
    "    ldrh r3, [r4, #4]\n"
    ".LShowHarvestingMinigameResults_1226:\n"
    "    adds r6, r5, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LShowHarvestingMinigameResultsWord9\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x28\n"
    "    adds r1, r7, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    add r1, sp, #0x28\n"
    "    mov sb, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_1288\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_1270\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #0x28\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1270:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LShowHarvestingMinigameResults_1482\n"
    "    movs r0, r0\n"
    ".LShowHarvestingMinigameResultsWord8:\n"
    "    .word 0x52c\n"
    ".LShowHarvestingMinigameResultsWord9:\n"
    "    .word 0x6010000\n"
    ".LShowHarvestingMinigameResults_1288:\n"
    "    str r1, [sp, #0x104]\n"
    "    mov r5, r8\n"
    "    str r5, [sp, #0x68]\n"
    "    ldr r0, [r6]\n"
    "    adds r7, r1, #0\n"
    "    subs r0, r7, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x64]\n"
    "    add r1, sp, #0x68\n"
    "    add r0, sp, #0x64\n"
    "    cmp r4, #1\n"
    "    bhs .LShowHarvestingMinigameResults_1314\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_1314:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_1344\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_1348\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_1348\n"
    ".LShowHarvestingMinigameResults_1344:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_1348:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x108]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    b .LShowHarvestingMinigameResults_1378\n"
    ".LShowHarvestingMinigameResults_1358:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_1374\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1374:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    ".LShowHarvestingMinigameResults_1378:\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_1358\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x68]\n"
    "    cmp r0, #1\n"
    "    bne .LShowHarvestingMinigameResults_1412\n"
    "    cmp r5, #0\n"
    "    beq .LShowHarvestingMinigameResults_1408\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1408:\n"
    "    adds r5, #0x10\n"
    "    b .LShowHarvestingMinigameResults_1446\n"
    ".LShowHarvestingMinigameResults_1412:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_1444\n"
    ".LShowHarvestingMinigameResults_1420:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_1436\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1436:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_1420\n"
    ".LShowHarvestingMinigameResults_1444:\n"
    "    adds r5, r2, #0\n"
    ".LShowHarvestingMinigameResults_1446:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_1462\n"
    ".LShowHarvestingMinigameResults_1456:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_1456\n"
    ".LShowHarvestingMinigameResults_1462:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_1470\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_1470:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LShowHarvestingMinigameResults_1482:\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0xc8]\n"
    "    movs r1, #0xb9\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    str r1, [sp, #0xd0]\n"
    ".LShowHarvestingMinigameResults_1494:\n"
    "    ldr r2, [sp, #0xc8]\n"
    "    lsls r5, r2, #3\n"
    "    movs r3, #0x89\n"
    "    lsls r3, r3, #3\n"
    "    adds r1, r5, r3\n"
    "    add r1, sl\n"
    "    movs r0, #0\n"
    "    movs r2, #8\n"
    "    bl FillHardwareDma3\n"
    "    movs r0, #0\n"
    "    add r1, sp, #0x28\n"
    "    movs r2, #0\n"
#if defined(REGION_JP)
    "    bl FormatFullWidthDecimal\n"
#elif defined(REGION_US)
    "    bl FormatSignedDecimal\n"
#endif
    "    ldr r6, [sp, #0xc8]\n"
    "    lsls r4, r6, #6\n"
    "    adds r0, r4, r6\n"
    "    lsls r6, r0, #2\n"
    "    mov r7, sl\n"
    "    adds r1, r6, r7\n"
    "    add r0, sp, #0x6c\n"
    "    movs r2, #4\n"
    "    strh r2, [r0]\n"
    "    movs r7, #2\n"
    "    ldr r3, [sp, #0xf8]\n"
    "    strh r7, [r3, #2]\n"
    "    ldr r0, [sp, #0x6c]\n"
    "    movs r2, #0x88\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r1, r2\n"
    "    movs r2, #0\n"
    "    bl Clear2DGfxBuffer\n"
    "    str r5, [sp, #0xf4]\n"
    "    ldr r3, [sp, #0xc8]\n"
    "    cmp r3, #1\n"
    "    beq .LShowHarvestingMinigameResults_1622\n"
    "    add r0, sp, #0x28\n"
    "    bl strlen\n"
    "    lsls r0, r0, #3\n"
    "    movs r2, #0x20\n"
    "    subs r2, r2, r0\n"
    "    mov r5, sl\n"
    "    adds r1, r6, r5\n"
    "    movs r3, #5\n"
    "    add r0, sp, #0x70\n"
    "    movs r6, #4\n"
    "    strh r6, [r0]\n"
    "    strh r7, [r0, #2]\n"
    "    ldr r0, [sp, #0x70]\n"
    "    movs r5, #0x88\n"
    "    lsls r5, r5, #1\n"
    "    adds r1, r1, r5\n"
    "    add r6, sp, #0x28\n"
    "    str r6, [sp]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBufferExt\n"
    "    b .LShowHarvestingMinigameResults_1670\n"
    ".LShowHarvestingMinigameResults_1622:\n"
    "    add r0, sp, #0x28\n"
    "    bl strlen\n"
    "    lsls r0, r0, #3\n"
    "    movs r2, #0x20\n"
    "    subs r2, r2, r0\n"
    "    movs r1, #7\n"
    "    add r0, sp, #0x74\n"
    "    movs r3, #4\n"
    "    strh r3, [r0]\n"
    "    movs r5, #2\n"
    "    strh r5, [r0, #2]\n"
    "    ldr r0, [sp, #0x74]\n"
    "    add r6, sp, #0x28\n"
    "    str r6, [sp]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    movs r1, #0x85\n"
    "    lsls r1, r1, #2\n"
    "    add r1, sl\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBufferExt\n"
    ".LShowHarvestingMinigameResults_1670:\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0xc8]\n"
    "    adds r4, r4, r0\n"
    "    lsls r4, r4, #2\n"
    "    add r4, sl\n"
    "    movs r1, #0x88\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r4, r1\n"
    "    ldr r2, [sp, #0xd0]\n"
    "    ldr r1, [r2, #4]\n"
    "    adds r0, r2, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r3, [sp, #0xf4]\n"
    "    adds r2, r3, r2\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LShowHarvestingMinigameResultsWord10\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x30\n"
    "    adds r1, r4, #0\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r7, [sp, #0xe8]\n"
    "    mov sb, r7\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_1772\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_1754\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r7, #0\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1754:\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    ldr r5, [sp, #0xc8]\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0xf0]\n"
    "    b .LShowHarvestingMinigameResults_1972\n"
    ".LShowHarvestingMinigameResultsWord10:\n"
    "    .word 0x6010000\n"
    ".LShowHarvestingMinigameResults_1772:\n"
    "    str r1, [sp, #0x104]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x7c]\n"
    "    ldr r0, [r5]\n"
    "    adds r6, r1, #0\n"
    "    subs r0, r6, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x78]\n"
    "    add r1, sp, #0x7c\n"
    "    add r0, sp, #0x78\n"
    "    cmp r4, #1\n"
    "    bhs .LShowHarvestingMinigameResults_1798\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_1798:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_1828\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_1832\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_1832\n"
    ".LShowHarvestingMinigameResults_1828:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_1832:\n"
    "    adds r6, r0, #0\n"
    "    str r6, [sp, #0x108]\n"
    "    ldr r2, [r5]\n"
    "    adds r3, r6, #0\n"
    "    ldr r7, [sp, #0xc8]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0xf0]\n"
    "    b .LShowHarvestingMinigameResults_1868\n"
    ".LShowHarvestingMinigameResults_1848:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_1864\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1864:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    ".LShowHarvestingMinigameResults_1868:\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_1848\n"
    "    adds r6, r3, #0\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    cmp r0, #1\n"
    "    bne .LShowHarvestingMinigameResults_1902\n"
    "    cmp r6, #0\n"
    "    beq .LShowHarvestingMinigameResults_1898\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1898:\n"
    "    adds r6, #0x10\n"
    "    b .LShowHarvestingMinigameResults_1936\n"
    ".LShowHarvestingMinigameResults_1902:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r6, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_1934\n"
    ".LShowHarvestingMinigameResults_1910:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_1926\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_1926:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_1910\n"
    ".LShowHarvestingMinigameResults_1934:\n"
    "    adds r6, r2, #0\n"
    ".LShowHarvestingMinigameResults_1936:\n"
    "    ldr r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_1952\n"
    ".LShowHarvestingMinigameResults_1946:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_1946\n"
    ".LShowHarvestingMinigameResults_1952:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_1960\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_1960:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r5]\n"
    "    str r6, [r5, #4]\n"
    "    str r0, [r5, #0xc]\n"
    ".LShowHarvestingMinigameResults_1972:\n"
    "    ldr r0, [sp, #0xc8]\n"
    "    cmp r0, #2\n"
    "    beq .LShowHarvestingMinigameResults_2038\n"
    "    ldr r4, [sp, #0xf4]\n"
    "    add r4, sl\n"
    "    movs r1, #0x89\n"
    "    lsls r1, r1, #3\n"
    "    adds r4, r4, r1\n"
    "    ldr r2, [sp, #0xd0]\n"
    "    ldr r1, [r2, #4]\n"
    "    adds r0, r2, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r3, r0, #0\n"
    "    ldr r5, [sp, #0xf4]\n"
    "    adds r3, r3, r5\n"
    "    ldr r6, [sp, #0xc8]\n"
    "    lsls r2, r6, #4\n"
    "    adds r2, #0x6d\n"
    "    movs r7, #2\n"
    "    str r7, [sp]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #4]\n"
    "    str r7, [sp, #8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0xc]\n"
    "    add r0, sp, #0x80\n"
    "    movs r1, #0x68\n"
    "    bl InitializeMosaicSpriteOam\n"
    "    ldr r0, [sp, #0x80]\n"
    "    ldr r1, [sp, #0x84]\n"
    "    b .LShowHarvestingMinigameResults_2086\n"
    ".LShowHarvestingMinigameResults_2038:\n"
    "    movs r4, #0x8b\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r2, [sp, #0xd0]\n"
    "    ldr r1, [r2, #4]\n"
    "    adds r0, r2, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r3, r0, #0\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xc8]\n"
    "    str r5, [sp]\n"
    "    movs r6, #0\n"
    "    str r6, [sp, #4]\n"
    "    str r5, [sp, #8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0xc]\n"
    "    add r0, sp, #0x88\n"
    "    movs r1, #0xb8\n"
    "    movs r2, #0x8d\n"
    "    bl InitializeMosaicSpriteOam\n"
    "    ldr r0, [sp, #0x88]\n"
    "    ldr r1, [sp, #0x8c]\n"
    ".LShowHarvestingMinigameResults_2086:\n"
    "    str r0, [r4]\n"
    "    str r1, [r4, #4]\n"
    "    ldr r7, [sp, #0xf0]\n"
    "    str r7, [sp, #0xc8]\n"
    "    adds r0, r7, #0\n"
    "    cmp r0, #2\n"
    "    bgt .LShowHarvestingMinigameResults_2102\n"
    "    b .LShowHarvestingMinigameResults_1494\n"
    ".LShowHarvestingMinigameResults_2102:\n"
    "    ldr r0, .LShowHarvestingMinigameResultsWord11\n"
    "    add r0, sl\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    ldr r0, [r0]\n"
    "    ldrb r1, [r1]\n"
    "    cmp r0, r1\n"
    "    bge .LShowHarvestingMinigameResults_2172\n"
    "    movs r0, #0x14\n"
    "    bl __builtin_new\n"
    "    movs r1, #0x87\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    ldr r1, [r1]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    movs r2, #0\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r5, r0, #0\n"
    "    movs r4, #0xaa\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r0, [r4]\n"
    "    cmp r5, r0\n"
    "    beq .LShowHarvestingMinigameResults_2162\n"
    "    bl __builtin_delete\n"
    ".LShowHarvestingMinigameResults_2162:\n"
    "    str r5, [r4]\n"
    "    b .LShowHarvestingMinigameResults_2224\n"
    "    movs r0, r0\n"
    ".LShowHarvestingMinigameResultsWord11:\n"
    "    .word 0x604\n"
    ".LShowHarvestingMinigameResults_2172:\n"
    "    movs r0, #0x14\n"
    "    bl __builtin_new\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord12\n"
    "    add r1, sl\n"
    "    ldr r1, [r1]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    movs r2, #0\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r5, r0, #0\n"
    "    movs r4, #0xaa\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r0, [r4]\n"
    "    cmp r5, r0\n"
    "    beq .LShowHarvestingMinigameResults_2212\n"
    "    bl __builtin_delete\n"
    ".LShowHarvestingMinigameResults_2212:\n"
    "    str r5, [r4]\n"
    "    movs r1, #0xc2\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    ".LShowHarvestingMinigameResults_2224:\n"
    "    movs r0, #0x1c\n"
    "    bl __builtin_new\n"
    "    adds r4, r0, #0\n"
    "    movs r1, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r4]\n"
    "    strh r0, [r4, #2]\n"
    "    strh r0, [r4, #4]\n"
    "    strh r0, [r4, #6]\n"
    "    strh r0, [r4, #8]\n"
    "    str r0, [r4, #0xc]\n"
    "    strb r1, [r4, #0x10]\n"
    "    strb r1, [r4, #0x11]\n"
    "    str r0, [r4, #0x14]\n"
    "    strb r1, [r4, #0x18]\n"
    "    ldr r7, .LShowHarvestingMinigameResultsWord13\n"
    "    add r7, sl\n"
    "    ldr r0, [r7]\n"
    "    cmp r4, r0\n"
    "    beq .LShowHarvestingMinigameResults_2270\n"
    "    bl __builtin_delete\n"
    ".LShowHarvestingMinigameResults_2270:\n"
    "    str r4, [r7]\n"
    "    movs r6, #0xaa\n"
    "    lsls r6, r6, #3\n"
    "    add r6, sl\n"
    "    ldr r0, [r6]\n"
    "    movs r1, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r0, [r7]\n"
    "    movs r1, #0x40\n"
    "    strh r1, [r0]\n"
    "    ldr r0, [r7]\n"
    "    strh r1, [r0, #2]\n"
    "    ldr r4, [r7]\n"
    "    movs r5, #0xbc\n"
    "    lsls r5, r5, #3\n"
    "    add r5, sl\n"
    "    ldr r1, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl GetObjTileIndex\n"
    "    strh r0, [r4, #6]\n"
    "    ldr r1, [r7]\n"
    "    movs r0, #7\n"
    "    strh r0, [r1, #4]\n"
    "    ldr r0, [r7]\n"
    "    movs r1, #1\n"
    "    mov r8, r1\n"
    "    mov r2, r8\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r4, #0xab\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r0, [r6]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x30\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    ldm r0!, {r3, r6, r7}\n"
    "    stm r4!, {r3, r6, r7}\n"
    "    ldm r0!, {r1, r2, r3}\n"
    "    stm r4!, {r1, r2, r3}\n"
    "    ldm r0!, {r6, r7}\n"
    "    stm r4!, {r6, r7}\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r6, r0, #0\n"
    "    movs r4, #0xac\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r7, [r4]\n"
    "    ldr r1, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r4]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_2420\n"
    "    ldrh r3, [r4, #4]\n"
    ".LShowHarvestingMinigameResults_2420:\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LShowHarvestingMinigameResultsWord14\n"
    "    adds r2, r2, r0\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    adds r1, r7, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov sb, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_2484\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_2462\n"
    "    adds r0, r1, #0\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2462:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LShowHarvestingMinigameResults_2680\n"
    "    movs r0, r0\n"
    ".LShowHarvestingMinigameResultsWord12:\n"
    "    .word 0x434\n"
    ".LShowHarvestingMinigameResultsWord13:\n"
    "    .word 0x554\n"
    ".LShowHarvestingMinigameResultsWord14:\n"
    "    .word 0x6010000\n"
    ".LShowHarvestingMinigameResults_2484:\n"
    "    str r1, [sp, #0x104]\n"
    "    add r1, sp, #0x94\n"
    "    mov r5, r8\n"
    "    str r5, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r7, [sp, #0x104]\n"
    "    subs r0, r7, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x90\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LShowHarvestingMinigameResults_2512\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_2512:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_2542\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_2546\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_2546\n"
    ".LShowHarvestingMinigameResults_2542:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_2546:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x108]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    b .LShowHarvestingMinigameResults_2576\n"
    ".LShowHarvestingMinigameResults_2556:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_2572\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2572:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    ".LShowHarvestingMinigameResults_2576:\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_2556\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x94]\n"
    "    cmp r1, #1\n"
    "    bne .LShowHarvestingMinigameResults_2610\n"
    "    cmp r5, #0\n"
    "    beq .LShowHarvestingMinigameResults_2606\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2606:\n"
    "    adds r5, #0x10\n"
    "    b .LShowHarvestingMinigameResults_2644\n"
    ".LShowHarvestingMinigameResults_2610:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_2642\n"
    ".LShowHarvestingMinigameResults_2618:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_2634\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2634:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_2618\n"
    ".LShowHarvestingMinigameResults_2642:\n"
    "    adds r5, r2, #0\n"
    ".LShowHarvestingMinigameResults_2644:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_2660\n"
    ".LShowHarvestingMinigameResults_2654:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_2654\n"
    ".LShowHarvestingMinigameResults_2660:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_2668\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_2668:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LShowHarvestingMinigameResults_2680:\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r2, #0xad\n"
    "    lsls r2, r2, #3\n"
    "    add r2, sl\n"
    "    ldr r0, [r2]\n"
    "    adds r1, r0, #0\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_2706\n"
    "    ldrh r3, [r2, #4]\n"
    ".LShowHarvestingMinigameResults_2706:\n"
    "    adds r6, r4, #0\n"
    "    add r0, sp, #0x30\n"
    "    ldr r2, .LShowHarvestingMinigameResultsWord15\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    mov sb, r0\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_2756\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_2744\n"
    "    adds r0, r1, #0\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2744:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LShowHarvestingMinigameResults_2956\n"
    ".LShowHarvestingMinigameResultsWord15:\n"
    "    .word 0x50002e0\n"
    ".LShowHarvestingMinigameResults_2756:\n"
    "    str r1, [sp, #0x104]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x9c\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x104]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x98\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LShowHarvestingMinigameResults_2784\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_2784:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_2814\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_2818\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_2818\n"
    ".LShowHarvestingMinigameResults_2814:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_2818:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x108]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x104]\n"
    "    cmp r2, r7\n"
    "    beq .LShowHarvestingMinigameResults_2858\n"
    ".LShowHarvestingMinigameResults_2832:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_2848\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2848:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_2832\n"
    ".LShowHarvestingMinigameResults_2858:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x9c]\n"
    "    cmp r1, #1\n"
    "    bne .LShowHarvestingMinigameResults_2886\n"
    "    cmp r5, #0\n"
    "    beq .LShowHarvestingMinigameResults_2882\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2882:\n"
    "    adds r5, #0x10\n"
    "    b .LShowHarvestingMinigameResults_2920\n"
    ".LShowHarvestingMinigameResults_2886:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_2918\n"
    ".LShowHarvestingMinigameResults_2894:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_2910\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_2910:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_2894\n"
    ".LShowHarvestingMinigameResults_2918:\n"
    "    adds r5, r2, #0\n"
    ".LShowHarvestingMinigameResults_2920:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_2936\n"
    ".LShowHarvestingMinigameResults_2930:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_2930\n"
    ".LShowHarvestingMinigameResults_2936:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_2944\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_2944:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LShowHarvestingMinigameResults_2956:\n"
    "    movs r0, #0xaf\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r2, .LShowHarvestingMinigameResultsWord16\n"
    "    movs r1, #0xcd\n"
    "    bl SetVolume__23HardwareMusicPlayerSlotUsUs\n"
    "    mov r0, sl\n"
    "    bl DrawHarvestingMinigameFrame\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0xd4]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0xd8]\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    movs r2, #0\n"
    "    adds r0, r1, #0\n"
    "    adds r0, #8\n"
    ".LShowHarvestingMinigameResults_2992:\n"
    "    str r2, [r0]\n"
    "    subs r0, #4\n"
    "    cmp r0, r1\n"
    "    bge .LShowHarvestingMinigameResults_2992\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0xdc]\n"
    "    b .LShowHarvestingMinigameResults_4488\n"
    "    movs r0, r0\n"
    ".LShowHarvestingMinigameResultsWord16:\n"
    "    .word 0xffff\n"
    ".LShowHarvestingMinigameResults_3012:\n"
    "    mov r0, sl\n"
    "    bl UpdateHardwareFrame\n"
    "    mov r0, sl\n"
    "    bl UpdateHardwareInput\n"
    "    movs r1, #0xb5\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    ldr r0, [r1]\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_3056\n"
    "    ldr r3, [sp, #0xd4]\n"
    "    adds r3, #1\n"
    "    str r3, [sp, #0xd4]\n"
    "    cmp r3, #0x78\n"
    "    beq .LShowHarvestingMinigameResults_3048\n"
    "    b .LShowHarvestingMinigameResults_4482\n"
    ".LShowHarvestingMinigameResults_3048:\n"
    "    movs r4, #0\n"
    "    str r4, [sp, #0xd4]\n"
    "    movs r0, #1\n"
    "    b .LShowHarvestingMinigameResults_4480\n"
    ".LShowHarvestingMinigameResults_3056:\n"
    "    mov r0, sl\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    str r0, [sp, #0xe0]\n"
    "    movs r4, #0x83\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r0, [r4]\n"
    "    bl GetState__C12UiStateOwner\n"
    "    adds r7, r0, #0\n"
    "    ldr r4, [r4]\n"
    "    mov sb, r4\n"
    "    mov r0, sl\n"
    "    bl GetHardwareCoreState\n"
    "    mov r8, r0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r6, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDisplayState\n"
    "    adds r5, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareCommandList\n"
    "    adds r4, r0, #0\n"
    "    mov r0, sl\n"
    "    bl GetHardwareInterruptList\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord17\n"
    "    add r1, sl\n"
    "    str r4, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    adds r2, r6, #0\n"
    "    adds r3, r5, #0\n"
    "    bl Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot\n"
    "    cmp r0, #6\n"
    "    bhi .LShowHarvestingMinigameResults_3236\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord18\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LShowHarvestingMinigameResultsWord17:\n"
    "    .word 0x57c\n"
    ".LShowHarvestingMinigameResultsWord18:\n"
    "    .word .LShowHarvestingMinigameResultsTable3164\n"
    ".LShowHarvestingMinigameResultsTable3164:\n"
    "    .word .LShowHarvestingMinigameResults_3192\n"
    ".LShowHarvestingMinigameResultsCase3168:\n"
    "    .word .LShowHarvestingMinigameResults_3236\n"
    ".LShowHarvestingMinigameResultsCase3172:\n"
    "    .word .LShowHarvestingMinigameResults_3236\n"
    ".LShowHarvestingMinigameResultsCase3176:\n"
    "    .word .LShowHarvestingMinigameResults_3206\n"
    ".LShowHarvestingMinigameResultsCase3180:\n"
    "    .word .LShowHarvestingMinigameResults_3236\n"
    ".LShowHarvestingMinigameResultsCase3184:\n"
    "    .word .LShowHarvestingMinigameResults_3236\n"
    ".LShowHarvestingMinigameResultsCase3188:\n"
    "    .word .LShowHarvestingMinigameResults_3236\n"
    ".LShowHarvestingMinigameResults_3192:\n"
    "    movs r0, #0x83\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    bl OpenUiWindow\n"
    "    b .LShowHarvestingMinigameResults_3236\n"
    ".LShowHarvestingMinigameResults_3206:\n"
    "    cmp r7, #1\n"
    "    bne .LShowHarvestingMinigameResults_3236\n"
    "    movs r4, #0x83\n"
    "    lsls r4, r4, #3\n"
    "    add r4, sl\n"
    "    ldr r0, [r4]\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord19\n"
    "    bl SetUiWindowText\n"
    "    ldr r0, [r4]\n"
    "    bl DisableResume__C12UiStateOwner\n"
    "    ldr r0, .LShowHarvestingMinigameResultsWord20\n"
    "    add r0, sl\n"
    "    strb r7, [r0]\n"
    ".LShowHarvestingMinigameResults_3236:\n"
    "    movs r0, #0xb5\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #2\n"
    "    bne .LShowHarvestingMinigameResults_3250\n"
    "    b .LShowHarvestingMinigameResults_4368\n"
    ".LShowHarvestingMinigameResults_3250:\n"
    "    cmp r0, #2\n"
    "    bgt .LShowHarvestingMinigameResults_3268\n"
    "    cmp r0, #1\n"
    "    beq .LShowHarvestingMinigameResults_3276\n"
    "    b .LShowHarvestingMinigameResults_4482\n"
    ".LShowHarvestingMinigameResultsWord19:\n"
    "    .word gText_HarvestSpriteMiniGame_Harvest_ScoreSummary\n"
    ".LShowHarvestingMinigameResultsWord20:\n"
    "    .word 0x60b\n"
    ".LShowHarvestingMinigameResults_3268:\n"
    "    cmp r0, #3\n"
    "    bne .LShowHarvestingMinigameResults_3274\n"
    "    b .LShowHarvestingMinigameResults_4448\n"
    ".LShowHarvestingMinigameResults_3274:\n"
    "    b .LShowHarvestingMinigameResults_4482\n"
    ".LShowHarvestingMinigameResults_3276:\n"
    "    ldr r0, .LShowHarvestingMinigameResultsWord21\n"
    "    add r0, sl\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_3288\n"
    "    b .LShowHarvestingMinigameResults_4482\n"
    ".LShowHarvestingMinigameResults_3288:\n"
    "    ldr r5, [sp, #0xcc]\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0xcc]\n"
    "    ldr r6, [sp, #0xdc]\n"
    "    lsls r6, r6, #2\n"
    "    str r6, [sp, #0x100]\n"
    "    cmp r5, #0x14\n"
    "    beq .LShowHarvestingMinigameResults_3306\n"
    "    b .LShowHarvestingMinigameResults_3784\n"
    ".LShowHarvestingMinigameResults_3306:\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #0xcc]\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    adds r4, r0, r6\n"
    "    ldr r0, [r4]\n"
    "    adds r0, #1\n"
    "    str r0, [r4]\n"
    "    movs r0, #0xb0\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    movs r1, #0x6a\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    ldr r0, [r4]\n"
    "    add r1, sp, #0x28\n"
    "    movs r2, #0\n"
#if defined(REGION_JP)
    "    bl FormatFullWidthDecimal\n"
#elif defined(REGION_US)
    "    bl FormatSignedDecimal\n"
#endif
    "    ldr r1, [sp, #0xdc]\n"
    "    lsls r4, r1, #6\n"
    "    adds r0, r4, r1\n"
    "    lsls r5, r0, #2\n"
    "    mov r2, sl\n"
    "    adds r1, r5, r2\n"
    "    add r0, sp, #0xa0\n"
    "    movs r6, #4\n"
    "    movs r7, #2\n"
    "    strh r6, [r0]\n"
    "    strh r7, [r0, #2]\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #0x88\n"
    "    lsls r3, r3, #1\n"
    "    adds r1, r1, r3\n"
    "    movs r2, #0\n"
    "    bl Clear2DGfxBuffer\n"
    "    ldr r0, [sp, #0xdc]\n"
    "    cmp r0, #1\n"
    "    beq .LShowHarvestingMinigameResults_3440\n"
    "    add r0, sp, #0x28\n"
    "    bl strlen\n"
    "    lsls r0, r0, #3\n"
    "    movs r2, #0x20\n"
    "    subs r2, r2, r0\n"
    "    mov r3, sl\n"
    "    adds r1, r5, r3\n"
    "    movs r3, #5\n"
    "    add r0, sp, #0xa4\n"
    "    strh r6, [r0]\n"
    "    strh r7, [r0, #2]\n"
    "    ldr r0, [r0]\n"
    "    movs r5, #0x88\n"
    "    lsls r5, r5, #1\n"
    "    adds r1, r1, r5\n"
    "    add r6, sp, #0x28\n"
    "    str r6, [sp]\n"
    "    ldr r7, [sp, #0xcc]\n"
    "    str r7, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBufferExt\n"
    "    b .LShowHarvestingMinigameResults_3484\n"
    "    movs r0, r0\n"
    ".LShowHarvestingMinigameResultsWord21:\n"
    "    .word 0x60b\n"
    ".LShowHarvestingMinigameResults_3440:\n"
    "    add r0, sp, #0x28\n"
    "    bl strlen\n"
    "    lsls r0, r0, #3\n"
    "    movs r2, #0x20\n"
    "    subs r2, r2, r0\n"
    "    movs r3, #7\n"
    "    add r0, sp, #0xa8\n"
    "    strh r6, [r0]\n"
    "    strh r7, [r0, #2]\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0x85\n"
    "    lsls r1, r1, #2\n"
    "    add r1, sl\n"
    "    add r5, sp, #0x28\n"
    "    str r5, [sp]\n"
    "    ldr r6, [sp, #0xcc]\n"
    "    str r6, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBufferExt\n"
    ".LShowHarvestingMinigameResults_3484:\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r7, [sp, #0xdc]\n"
    "    adds r4, r4, r7\n"
    "    lsls r4, r4, #2\n"
    "    add r4, sl\n"
    "    movs r0, #0x88\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r4, r0\n"
    "    movs r0, #0xb9\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r2, r7, #3\n"
    "    adds r2, r2, r0\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord22\n"
    "    adds r2, r2, r1\n"
    "    add r0, sp, #0x3c\n"
    "    adds r1, r4, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    add r2, sp, #0x3c\n"
    "    mov sb, r2\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    mov r3, sb\n"
    "    str r3, [sp, #0xec]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_3584\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_3572\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_3572:\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LShowHarvestingMinigameResults_3784\n"
    ".LShowHarvestingMinigameResultsWord22:\n"
    "    .word 0x6010000\n"
    ".LShowHarvestingMinigameResults_3584:\n"
    "    str r1, [sp, #0x104]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xb0\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r5]\n"
    "    ldr r2, [sp, #0x104]\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xac\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LShowHarvestingMinigameResults_3612\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_3612:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_3642\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_3646\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_3646\n"
    ".LShowHarvestingMinigameResults_3642:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_3646:\n"
    "    adds r6, r0, #0\n"
    "    str r6, [sp, #0x108]\n"
    "    ldr r2, [r5]\n"
    "    adds r3, r6, #0\n"
    "    ldr r4, [sp, #0x104]\n"
    "    cmp r2, r4\n"
    "    beq .LShowHarvestingMinigameResults_3686\n"
    ".LShowHarvestingMinigameResults_3660:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_3676\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_3676:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r6, [sp, #0x104]\n"
    "    cmp r2, r6\n"
    "    bne .LShowHarvestingMinigameResults_3660\n"
    ".LShowHarvestingMinigameResults_3686:\n"
    "    adds r6, r3, #0\n"
    "    ldr r1, [sp, #0xb0]\n"
    "    cmp r1, #1\n"
    "    bne .LShowHarvestingMinigameResults_3714\n"
    "    cmp r6, #0\n"
    "    beq .LShowHarvestingMinigameResults_3710\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_3710:\n"
    "    adds r6, #0x10\n"
    "    b .LShowHarvestingMinigameResults_3748\n"
    ".LShowHarvestingMinigameResults_3714:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r6, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_3746\n"
    ".LShowHarvestingMinigameResults_3722:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_3738\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_3738:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_3722\n"
    ".LShowHarvestingMinigameResults_3746:\n"
    "    adds r6, r2, #0\n"
    ".LShowHarvestingMinigameResults_3748:\n"
    "    ldr r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_3764\n"
    ".LShowHarvestingMinigameResults_3758:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_3758\n"
    ".LShowHarvestingMinigameResults_3764:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_3772\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_3772:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r1, [sp, #0x108]\n"
    "    str r1, [r5]\n"
    "    str r6, [r5, #4]\n"
    "    str r0, [r5, #0xc]\n"
    ".LShowHarvestingMinigameResults_3784:\n"
    "    ldr r2, [sp, #0xe8]\n"
    "    ldr r3, [sp, #0x100]\n"
    "    adds r0, r2, r3\n"
    "    adds r1, r3, #0\n"
    "    add r1, sp\n"
    "    adds r1, #0x10\n"
    "    ldr r2, [r0]\n"
    "    ldr r0, [r1]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_3810\n"
    "    ldr r4, [sp, #0xdc]\n"
    "    adds r4, #1\n"
    "    str r4, [sp, #0xdc]\n"
    ".LShowHarvestingMinigameResults_3810:\n"
    "    movs r0, #9\n"
    "    ldr r5, [sp, #0xe0]\n"
    "    ands r0, r5\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_3822\n"
    "    b .LShowHarvestingMinigameResults_4332\n"
    ".LShowHarvestingMinigameResults_3822:\n"
    "    movs r6, #0\n"
    "    str r6, [sp, #0xc8]\n"
    "    mov r7, sp\n"
    "    adds r7, #0x3c\n"
    "    str r7, [sp, #0xec]\n"
    "    mov r0, sp\n"
    "    adds r0, #0xb4\n"
    "    str r0, [sp, #0xfc]\n"
    "    mov r1, sp\n"
    "    adds r1, #0xb8\n"
    "    str r1, [sp, #0xe4]\n"
    ".LShowHarvestingMinigameResults_3844:\n"
    "    ldr r2, [sp, #0xc8]\n"
    "    lsls r0, r2, #2\n"
    "    ldr r3, [sp, #0xe8]\n"
    "    adds r1, r3, r0\n"
    "    add r0, sp\n"
    "    adds r0, #0x10\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r1, sp, #0x28\n"
    "    movs r2, #0\n"
#if defined(REGION_JP)
    "    bl FormatFullWidthDecimal\n"
#elif defined(REGION_US)
    "    bl FormatSignedDecimal\n"
#endif
    "    ldr r5, [sp, #0xc8]\n"
    "    lsls r4, r5, #6\n"
    "    adds r0, r4, r5\n"
    "    lsls r5, r0, #2\n"
    "    mov r6, sl\n"
    "    adds r1, r5, r6\n"
    "    add r0, sp, #0xb4\n"
    "    movs r7, #4\n"
    "    strh r7, [r0]\n"
    "    movs r3, #2\n"
    "    ldr r2, [sp, #0xfc]\n"
    "    strh r3, [r2, #2]\n"
    "    ldr r0, [r0]\n"
    "    movs r6, #0x88\n"
    "    lsls r6, r6, #1\n"
    "    adds r1, r1, r6\n"
    "    movs r2, #0\n"
    "    bl Clear2DGfxBuffer\n"
    "    ldr r7, [sp, #0xc8]\n"
    "    cmp r7, #1\n"
    "    beq .LShowHarvestingMinigameResults_3966\n"
    "    add r0, sp, #0x28\n"
    "    bl strlen\n"
    "    lsls r0, r0, #3\n"
    "    movs r2, #0x20\n"
    "    subs r2, r2, r0\n"
    "    mov r0, sl\n"
    "    adds r1, r5, r0\n"
    "    movs r3, #5\n"
    "    movs r6, #4\n"
    "    ldr r5, [sp, #0xe4]\n"
    "    strh r6, [r5]\n"
    "    movs r7, #2\n"
    "    strh r7, [r5, #2]\n"
    "    ldr r0, [r5]\n"
    "    movs r5, #0x88\n"
    "    lsls r5, r5, #1\n"
    "    adds r1, r1, r5\n"
    "    add r6, sp, #0x28\n"
    "    str r6, [sp]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #4]\n"
    "    str r3, [sp, #8]\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBufferExt\n"
    "    b .LShowHarvestingMinigameResults_4014\n"
    ".LShowHarvestingMinigameResults_3966:\n"
    "    add r0, sp, #0x28\n"
    "    bl strlen\n"
    "    lsls r0, r0, #3\n"
    "    movs r2, #0x20\n"
    "    subs r2, r2, r0\n"
    "    movs r1, #7\n"
    "    add r0, sp, #0xbc\n"
    "    movs r3, #4\n"
    "    strh r3, [r0]\n"
    "    movs r5, #2\n"
    "    strh r5, [r0, #2]\n"
    "    ldr r0, [r0]\n"
    "    add r6, sp, #0x28\n"
    "    str r6, [sp]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #4]\n"
    "    str r1, [sp, #8]\n"
    "    movs r1, #0x85\n"
    "    lsls r1, r1, #2\n"
    "    add r1, sl\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBufferExt\n"
    ".LShowHarvestingMinigameResults_4014:\n"
    "    mov r0, sl\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0xc8]\n"
    "    adds r4, r4, r0\n"
    "    lsls r4, r4, #2\n"
    "    add r4, sl\n"
    "    movs r1, #0x88\n"
    "    lsls r1, r1, #1\n"
    "    adds r4, r4, r1\n"
    "    movs r0, #0xb9\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    ldr r3, [sp, #0xc8]\n"
    "    lsls r2, r3, #3\n"
    "    adds r2, r2, r0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LShowHarvestingMinigameResultsWord23\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x3c\n"
    "    adds r1, r4, #0\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r7, [sp, #0xec]\n"
    "    mov sb, r7\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LShowHarvestingMinigameResults_4120\n"
    "    cmp r1, #0\n"
    "    beq .LShowHarvestingMinigameResults_4100\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_4100:\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    ldr r5, [sp, #0xc8]\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0xf0]\n"
    "    b .LShowHarvestingMinigameResults_4322\n"
    "    movs r0, r0\n"
    ".LShowHarvestingMinigameResultsWord23:\n"
    "    .word 0x6010000\n"
    ".LShowHarvestingMinigameResults_4120:\n"
    "    str r1, [sp, #0x104]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xc4\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r5]\n"
    "    ldr r6, [sp, #0x104]\n"
    "    subs r0, r6, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xc0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LShowHarvestingMinigameResults_4148\n"
    "    adds r0, r1, #0\n"
    ".LShowHarvestingMinigameResults_4148:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_4178\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_4182\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LShowHarvestingMinigameResults_4182\n"
    ".LShowHarvestingMinigameResults_4178:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LShowHarvestingMinigameResults_4182:\n"
    "    adds r6, r0, #0\n"
    "    str r6, [sp, #0x108]\n"
    "    ldr r2, [r5]\n"
    "    adds r3, r6, #0\n"
    "    ldr r7, [sp, #0xc8]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0xf0]\n"
    "    b .LShowHarvestingMinigameResults_4218\n"
    ".LShowHarvestingMinigameResults_4198:\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_4214\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_4214:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    ".LShowHarvestingMinigameResults_4218:\n"
    "    ldr r0, [sp, #0x104]\n"
    "    cmp r2, r0\n"
    "    bne .LShowHarvestingMinigameResults_4198\n"
    "    adds r6, r3, #0\n"
    "    ldr r1, [sp, #0xc4]\n"
    "    cmp r1, #1\n"
    "    bne .LShowHarvestingMinigameResults_4252\n"
    "    cmp r6, #0\n"
    "    beq .LShowHarvestingMinigameResults_4248\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_4248:\n"
    "    adds r6, #0x10\n"
    "    b .LShowHarvestingMinigameResults_4286\n"
    ".LShowHarvestingMinigameResults_4252:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r6, #0\n"
    "    cmp r3, #0\n"
    "    beq .LShowHarvestingMinigameResults_4284\n"
    ".LShowHarvestingMinigameResults_4260:\n"
    "    cmp r2, #0\n"
    "    beq .LShowHarvestingMinigameResults_4276\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r4, r6, r7}\n"
    "    stm r0!, {r4, r6, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LShowHarvestingMinigameResults_4276:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LShowHarvestingMinigameResults_4260\n"
    ".LShowHarvestingMinigameResults_4284:\n"
    "    adds r6, r2, #0\n"
    ".LShowHarvestingMinigameResults_4286:\n"
    "    ldr r2, [r5, #4]\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LShowHarvestingMinigameResults_4302\n"
    ".LShowHarvestingMinigameResults_4296:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LShowHarvestingMinigameResults_4296\n"
    ".LShowHarvestingMinigameResults_4302:\n"
    "    cmp r0, #0\n"
    "    beq .LShowHarvestingMinigameResults_4310\n"
    "    bl free\n"
    ".LShowHarvestingMinigameResults_4310:\n"
    "    ldr r0, [sp, #0x108]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x108]\n"
    "    str r7, [r5]\n"
    "    str r6, [r5, #4]\n"
    "    str r0, [r5, #0xc]\n"
    ".LShowHarvestingMinigameResults_4322:\n"
    "    ldr r0, [sp, #0xf0]\n"
    "    str r0, [sp, #0xc8]\n"
    "    cmp r0, #2\n"
    "    bgt .LShowHarvestingMinigameResults_4332\n"
    "    b .LShowHarvestingMinigameResults_3844\n"
    ".LShowHarvestingMinigameResults_4332:\n"
    "    ldr r1, [sp, #0x30]\n"
    "    ldr r0, [sp, #0x10]\n"
    "    cmp r1, r0\n"
    "    bne .LShowHarvestingMinigameResults_4482\n"
    "    ldr r2, [sp, #0xe8]\n"
    "    ldr r1, [r2, #4]\n"
    "    ldr r0, [sp, #0x14]\n"
    "    cmp r1, r0\n"
    "    bne .LShowHarvestingMinigameResults_4482\n"
    "    ldr r1, [r2, #8]\n"
    "    ldr r0, [sp, #0x18]\n"
    "    cmp r1, r0\n"
    "    bne .LShowHarvestingMinigameResults_4482\n"
    "    movs r1, #0xb5\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    movs r0, #2\n"
    "    b .LShowHarvestingMinigameResults_4480\n"
    ".LShowHarvestingMinigameResults_4368:\n"
    "    ldr r3, [sp, #0xd8]\n"
    "    adds r3, #1\n"
    "    str r3, [sp, #0xd8]\n"
    "    cmp r3, #0x3c\n"
    "    bne .LShowHarvestingMinigameResults_4428\n"
    "    ldr r1, .LShowHarvestingMinigameResultsWord24\n"
    "    add r1, sl\n"
    "    movs r0, #1\n"
    "    strb r0, [r1]\n"
    "    movs r0, #0xc2\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_4416\n"
    "    movs r0, #0xb0\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    movs r1, #0xb7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LShowHarvestingMinigameResults_4428\n"
    ".LShowHarvestingMinigameResultsWord24:\n"
    "    .word 0x60c\n"
    ".LShowHarvestingMinigameResults_4416:\n"
    "    movs r0, #0xb0\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    movs r1, #0xb6\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    ".LShowHarvestingMinigameResults_4428:\n"
    "    ldr r4, [sp, #0xd8]\n"
    "    cmp r4, #0xf0\n"
    "    bne .LShowHarvestingMinigameResults_4482\n"
    "    movs r5, #0\n"
    "    str r5, [sp, #0xd8]\n"
    "    movs r1, #0xb5\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    movs r0, #3\n"
    "    b .LShowHarvestingMinigameResults_4480\n"
    ".LShowHarvestingMinigameResults_4448:\n"
    "    ldr r6, [sp, #0xd8]\n"
    "    adds r6, #1\n"
    "    str r6, [sp, #0xd8]\n"
    "    movs r0, #9\n"
    "    ldr r7, [sp, #0xe0]\n"
    "    ands r0, r7\n"
    "    cmp r0, #0\n"
    "    bne .LShowHarvestingMinigameResults_4472\n"
    "    movs r0, #0x96\n"
    "    lsls r0, r0, #2\n"
    "    cmp r6, r0\n"
    "    bne .LShowHarvestingMinigameResults_4482\n"
    ".LShowHarvestingMinigameResults_4472:\n"
    "    movs r1, #0xb4\n"
    "    lsls r1, r1, #3\n"
    "    add r1, sl\n"
    "    movs r0, #5\n"
    ".LShowHarvestingMinigameResults_4480:\n"
    "    str r0, [r1]\n"
    ".LShowHarvestingMinigameResults_4482:\n"
    "    mov r0, sl\n"
    "    bl DrawHarvestingMinigameFrame\n"
    ".LShowHarvestingMinigameResults_4488:\n"
    "    movs r0, #0xb4\n"
    "    lsls r0, r0, #3\n"
    "    add r0, sl\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #4\n"
    "    bne .LShowHarvestingMinigameResults_4502\n"
    "    b .LShowHarvestingMinigameResults_3012\n"
    ".LShowHarvestingMinigameResults_4502:\n"
    "    add sp, #0x10c\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    movs r0, r0\n"
    "    .size ShowHarvestingMinigameResults, . - ShowHarvestingMinigameResults\n"
);



void HarvestSpriteHarvestingCore::UpdateHarvestCompletion()
{
    if (press_count == 19) {
        if (animation_stage == 3)
            harvest_succeeded = 0;
        else
            harvest_succeeded = 1;
    } else if (press_count == 20) {
        slow_press_count = 0;
        rapid_press_count = 0;
        press_count = 0;
        action_active = 0;
        if (harvest_succeeded == 0) {
            ++mistake_count;
            music_player_2.Start(AUDIO_SFX_INCORRECT_ANSWER);
        } else {
            ++harvested_count;
            music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
        }
        animation_stage = 0;
        animation_dirty = 1;
        activity_state = 1;
    }
}

enum {
    HARVEST_SPRITE_ANIMATION_STRIDE = 84,
    HARVEST_ANIMATION_SUCCESS = 0,
    HARVEST_ANIMATION_ALTERNATE_FIRST = 1,
    HARVEST_ANIMATION_FATIGUE = 2,
    HARVEST_ANIMATION_ACTION_FIRST = 3,
    HARVEST_ANIMATION_ACTION_STAGES = 4,
};

extern "C" u16 SelectHarvestingSpriteAnimation(HarvestSpriteHarvestingCore & core)
{
    switch (core.phase) {
    case 0: {
        if (core.instruction_success_animation != 0)
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_SUCCESS]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        if (core.instruction_fatigue_animation != 0)
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_FATIGUE]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        u16 const * offset = gHarvestingSpriteAnimationOffsets;
        i32 row = core.action_active * HARVEST_ANIMATION_ACTION_STAGES;
        i32 column = core.animation_stage + HARVEST_ANIMATION_ACTION_FIRST;
        std::advance(offset, row + column);
        return *offset + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
    }
    case 3:
        switch (core.activity_state) {
        case 0: {
            u16 const * offset = gHarvestingSpriteAnimationOffsets;
            i32 row = core.action_active * HARVEST_ANIMATION_ACTION_STAGES;
            i32 column = core.animation_stage + HARVEST_ANIMATION_ACTION_FIRST;
            std::advance(offset, row + column);
            return *offset + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        }
        case 1: {
            if (core.force_idle_animation != 0) {
                core.force_idle_animation = 0;
                return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ACTION_FIRST]
                    + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
            }
            if (core.harvest_succeeded != 0)
                return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_SUCCESS]
                    + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
            u32 alternate = static_cast<u16>(rand()) >> 15;
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ALTERNATE_FIRST + alternate]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        }
        default:
            return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ACTION_FIRST]
                + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
        }
    default:
        return gHarvestingSpriteAnimationOffsets[HARVEST_ANIMATION_ACTION_FIRST]
            + core.sprite_variant * HARVEST_SPRITE_ANIMATION_STRIDE;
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
            if (idle_input_frames == 30) {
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
            if (press_count <= 20) {
                if (press_interval_frames <= 12) {
                    ++rapid_press_count;
                    slow_press_count = 0;
                    if (rapid_press_count > 4) {
                        rapid_press_count = 0;
                        if (animation_stage <= 2) {
                            ++animation_stage;
                            animation_dirty = 1;
                        }
                    }
                } else {
                    ++slow_press_count;
                    rapid_press_count = 0;
                    if (slow_press_count > 2) {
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
        music_player_3.Start(184);
        switch (activity_state) {
        case 0:
            activity_state = 2;
            break;
        case 1:
            activity_state = 3;
            harvesting_sprite_handle->SetScrollDelta(0);
            break;
        case 3:
            activity_state = 1;
            harvesting_sprite_handle->SetScrollDelta(256);
            break;
        case 2:
            activity_state = 0;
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

#include FOMT_TEXT_INCLUDE(scene_harvesting_minigame_2.cc)

// The first three entries select the success and alternate result animations.
// The remaining entries are two rows of four action stages.
// JP begins this native halfword lookup at a byte-aligned address.  Preserve
// that physical layout explicitly; the US native code is the decoded caller.
u16 const gHarvestingSpriteAnimationOffsets[11] ALIGN(1) = {
        0x0422, 0x0426, 0x042A, 0x041A, 0x042E, 0x0432,
        0x0436, 0x041E, 0x043A, 0x043E, 0x0442,
    };

u16 const gHarvestingInstructionPortraits[7] ALIGN(2) = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
