#include "graphics/festival_chicken_round_label_layout.h"
#include "config.h"
#include "constants/animations.h"
#include "constants/characters.h"
#include "constants/dialogue.h"
#include "constants/songs.h"
#include "player_outfit_palettes.h"
#include "obj_palette_collection.hh"
#include "game_scene.hh"
#include "hardware_context.hh"
#include "hardware_display_state.hh"
#include "scene_chicken_festival.hh"
#include "random.hh"
#include "thumb_register_scope.h"
#include "compression.hh"
#include "map_data.hh"
#include "hardware_dma.hh"
#include "hardware_dma_queue.hh"
#include "gbaio.h"

extern "C" {
void PrepareChickenFestivalNameDisplay(ChickenFestivalMinigameCore * core, u32 first_tile);
void InitializeChickenFestivalRoundOverlaySprites(ChickenFestivalMinigameCore *, ObjPaletteCollectionEntry);
void DrawChickenFestivalParticipant(ChickenFestivalMinigameCore *, u8, u32);
void LoadChickenFestivalArenaSprites(ChickenFestivalMinigameCore * core, u32 first_tile);
void DrawChickenFestivalArenaSprites(ChickenFestivalMinigameCore *, u32);
void UpdateChickenFestivalRestPose(void *);
void UpdateChickenFestivalAlternateRestPose(void *);
void UpdateChickenFestivalIdlePose(void *);
void UpdateChickenFestivalHitPose(void *);
}

ChickenFestivalEntrant::ChickenFestivalEntrant()
    : name(gText_ChickenFestival_EmptyEntrantName), year(0), affection(0), outfit_color(0)
{
}

extern "C" {
void LoadChickenFestivalGraphics(ChickenFestivalMinigameCore * core);
extern u8 const gUiLayeredSceneAuxMap0[];
extern u8 const gUiLayeredSceneAuxMap1[];
extern u8 const gUiLayeredSceneAuxTiles[];
extern u16 const gChickenFestivalArenaPaletteBank7[];
}

ChickenFestivalMinigameCore::ChickenFestivalMinigameCore(ChickenFestivalEntrant const & entrant)
    : HardwareContext(), festival_audio(0), dialogue_audio(1), chicken_audio(2),
      round_audio(3), attention_audio(4),
      ui_state(new UiStateOwner(0, 15, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      effect_palette(false), pause_palette(false),
      actor_archive(new IndexedResourceArchive(&gActorIndexedResourceArchive)),
      pause_banner_archive(new IndexedResourceArchive(&gMinigamePauseBannerArchive)),
      effect_archive(new IndexedResourceArchive(&gCharacterEmotionBubbleArchive)),
      round_label_archive(new IndexedResourceArchive(&gChickenFestivalRoundLabelArchive)),
      right_portrait_archive(new IndexedResourceArchive(&gChickenFestivalRightFacingPortraitArchive)),
      left_portrait_archive(new IndexedResourceArchive(&gChickenFestivalLeftFacingPortraitsArchive)),
      chicken_icon_archive(new IndexedResourceArchive(&gChickenFestivalChickenIconArchive)),
      backdrop_archive(new IndexedResourceArchive(&gChickenFestivalMatchBackdropArchive)),
      versus_badge_archive(new IndexedResourceArchive(&gChickenFestivalVersusBadgeArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&state))),
      won(false)
{
    starting_round = CHICKEN_ROUND_FIRST;
    action_choice_interval = 90;
    opponent_response_interval = 25;
    ai_turn_interval = 25;
    attack_check_limit = 2;
    attack_radius_pixels = 16;
    default_movement_step = 25;
    miss_step = 25;
    successful_attack_step = 25;
    knockback_step = 34;
    initial_hit_step = 25;
    clash_knockback_step = 36;

    response_thresholds[0].high_affection = 70;
    response_thresholds[0].low_affection = 20;
    response_thresholds[1].high_affection = 60;
    response_thresholds[1].low_affection = 115;
    response_thresholds[2].high_affection = 60;
    response_thresholds[2].low_affection = 115;
    response_thresholds[3].high_affection = 60;
    response_thresholds[3].low_affection = 115;
    cone_half_angle = 45;
    hit_duration = 180;
    miss_duration = 120;
    clash_win_duration = 180;
    clash_loss_duration = 180;

    player_entrant.name = entrant.name;
    player_entrant.year = entrant.year;
    player_entrant.affection = entrant.affection;
    player_entrant.outfit_color = entrant.outfit_color;
    // Convert degrees to the 16-bit angle used by the attack cone.
    cone_half_angle = (cone_half_angle << 16) / 360;

    effect_palette.Reset();
    pause_palette.Reset();
    for (i32 i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i)
        participant_palettes[i].Reset();
    for (i32 i = 0; i < CHICKEN_DECORATION_COUNT; ++i)
        arena_palettes[i].Reset();
    ui_state->ShowPortrait(0);
}

bool ChickenFestivalMinigameCore::HasWon() const
{
    return won;
}

SceneTransitionOwner ChickenFestivalMinigameCore::Run()
{
    PrepareDisplay();
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue control(0x3F);
    display->SetBlendControl(control);
    ResetRun();
    festival_audio.Start(AUDIO_BGM_FESTIVAL_HORSE_RACE_MINIGAME);
    while (!finished) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case ChickenFestivalMinigameCore::ROUND_INTRODUCTION: UpdateRoundIntroduction(); break;
        case ChickenFestivalMinigameCore::ROUND_ACTIVE: UpdateActiveRound(); break;
        case ChickenFestivalMinigameCore::ROUND_PREVIEW: UpdateRoundPreview(); break;
        case ChickenFestivalMinigameCore::ROUND_RESULT: UpdateRoundResult(); break;
        }
    }
    while (blend.IsQueued())
        UpdateHardwareFrame(this);
    return SceneTransitionOwner();
}

void ChickenFestivalMinigameCore::PrepareDisplay()
{
    EnableHardwareForcedBlank(this);
}

void ChickenFestivalMinigameCore::ResetRun()
{
    paused = 0;
    finished = false;
    round_index = starting_round;
    phase = ChickenFestivalMinigameCore::ROUND_PREVIEW;
    opponent_indices[0] = 22;
    opponent_indices[1] = 22;
    opponent_indices[2] = 22;
    UiStateOwner * window = ui_state.Get();
    HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
    HardwareMusicPlayerSlot * music = &dialogue_audio;
    window->Update(input, sprites, display, commands, interrupts, music);
}

// Both a 4bpp tile and a palette bank occupy 32 bytes. Keep the index separate until DMA setup.
template <class Block>
static inline void TransferChickenGraphics(HardwareDmaQueue * queue, DmaTransferDescriptor & copy,
                                           void const * data, u32 index, Block * base, u32 size)
{
    copy.SetCopy(data, base[index], size);
    // Keep the descriptor address live across queue growth.
    DmaTransferDescriptor * element = &copy;
    // Qualify the member template so agbcp parses <true> as a template argument.
    queue->HardwareDmaQueue::Append<true>(*element);
}

extern "C" i32 UpdateChickenFestivalDialogue(ChickenFestivalMinigameCore * core, i32 timer);

void ChickenFestivalMinigameCore::UpdateRoundIntroduction()
{
    ui_state = nullptr;
    ui_state = new UiStateOwner(0, 15, 0, 0, ObjTileCollection(), ObjPaletteCollection());
    ui_state->ShowPortrait(0);

    ObjTileCollectionEntry participant_tiles;
    ObjTileCollectionEntry arena_tiles;
    ObjTileCollectionEntry effect_tiles;
    ObjTileCollectionEntry reserved_tiles_0;
    ObjTileCollectionEntry reserved_tiles_1;
    participant_tiles.Reset(3);
    u32 participant_tile_index = participant_tiles.GetTileIndex();
    arena_tiles.Reset(7);
    u32 arena_tile_index = arena_tiles.GetTileIndex();
    effect_tiles.Reset(3);
    u32 effect_tile_index = effect_tiles.GetTileIndex();
    ObjPaletteCollectionEntry result_palette;

    i32 timer = 121;
    show_instructions = 0;
    introduction_finished = 0;
    instruction_page = CHICKEN_INSTRUCTION_INTRODUCTION;
    demonstration_frame = 0;
    LoadChickenFestivalGraphics(this);
    InitializeChickenFestivalRoundOverlaySprites(this, result_palette);

    for (u32 index = 0; index < ARRAY_COUNT(effect_handles); ++index) {
        effect_handles[index] = new IndexedResourceHandle(effect_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        effect_parameters[index] = new IndexedResourceSpriteParameters;
        ResolveIndexedResourceHandle(effect_handles[index].Get(), 2);
        effect_parameters[index]->x = (slots[index].position.x >> 8) - 9;
        effect_parameters[index]->y = (slots[index].position.y >> 8) - 32;
        effect_parameters[index]->tile_offset = index * 4 + effect_tile_index;
        effect_parameters[index]->palette_offset = effect_palette.GetIndex();
        effect_groups[index] = effect_handles[index]->GetGroupData();

        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
            void const * data = effect_groups[index].tiles.GetData();
            u32 tile = index * 4 + effect_tile_index;
            u32 bytes = effect_groups[index].tiles.GetByteCount();
            // Keep the queue live across descriptor construction.
            HardwareDmaQueue * pending = queue;
            DmaTransferDescriptor transfer;
            TransferChickenGraphics(pending, transfer, data, tile, OBJ_VRAM_TILES, bytes);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
            void const * data = effect_groups[index].palettes.GetData();
            u32 bank = effect_palette.GetIndex();
            u32 bytes = effect_groups[index].palettes.GetByteCount();
            HardwareDmaQueue * pending = queue;
            DmaTransferDescriptor transfer;
            TransferChickenGraphics(pending, transfer, data, bank, OBJ_PLTT_BANKS, bytes);
        }
    }

    cached_contestant_frames[0] = cached_contestant_frames[1] = contestant_frames[0] =
        contestant_frames[1] = CHICKEN_CONTESTANT_WATCH;
    cached_referee_frame = referee_frame = CHICKEN_REFEREE_IDLE;
    LoadChickenFestivalArenaSprites(this, arena_tile_index);

    // Share the frame cursor across iterations to retain the original spill order.
    i32 participant;
    bool faded_in = false;
    while (phase == ChickenFestivalMinigameCore::ROUND_INTRODUCTION) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        if (!blend.IsQueued()) {
            if (round_index == CHICKEN_ROUND_FIRST || show_instructions == 1) {
                timer = UpdateChickenFestivalDialogue(this, timer);
            } else if (static_cast<u32>(round_index - 1) <= 1) {
                i32 previous_state = ui_state->GetState();
                UiStateOwner const * window = ui_state.Get();
                HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
                HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
                HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
                HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
                HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
                HardwareMusicPlayerSlot * music = &dialogue_audio;
                switch (window->Update(input, sprites, display, commands, interrupts, music)) {
                case UI_WINDOW_HIDDEN:
                    if (introduction_finished)
                        phase = ChickenFestivalMinigameCore::ROUND_ACTIVE;
                    else
                        OpenUiWindow(ui_state.Get());
                    break;
                case UI_WINDOW_READY:
                    switch (previous_state) {
                    default:
                        CloseUiWindow(ui_state.Get());
                        break;
                    case UI_WINDOW_OPENING:
                        if (round_index == CHICKEN_ROUND_SEMIFINAL)
                            SetUiWindowText(
                                ui_state.Get(),
                                gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsAnnouncement);
                        else if (round_index == CHICKEN_ROUND_FINAL)
                            SetUiWindowText(
                                ui_state.Get(),
                                gText_HarvestSpriteMiniGame_ChickenFestival_FinalRoundAnnouncement);
                        break;
                    case UI_WINDOW_PRINTING:
                    case UI_WINDOW_WAITING:
                        if (!introduction_finished)
                            SetUiWindowPromptChoices(
                                ui_state.Get(),
                                gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationQuestion,
                                gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationNo,
                                gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes, nullptr,
                                nullptr, nullptr);
                        break;
                    case UI_WINDOW_CHOICES:
                        switch (ui_state->GetChoiceResult()) {
                        case CHOICE_OPTION_1:
                            switch (round_index) {
                            case CHICKEN_ROUND_FIRST:
                                SetUiWindowText(
                                    ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart);
                                break;
                            case CHICKEN_ROUND_SEMIFINAL:
                                SetUiWindowText(
                                    ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart);
                                break;
                            case CHICKEN_ROUND_FINAL:
                                SetUiWindowText(
                                    ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart);
                                break;
                            }
                            ui_state->DisableResume();
                            timer = 0;
                            break;
                        case CHOICE_OPTION_2:
                            show_instructions = 1;
                            break;
                        }
                        break;
                    }
                    // Fall through to advance the announcement timer.
                case UI_WINDOW_OPENING:
                case UI_WINDOW_CLOSING:
                case UI_WINDOW_PRINTING:
                case UI_WINDOW_WAITING:
                case UI_WINDOW_CHOICES:
                    if (timer <= 119)
                        ++timer;
                    if (timer == 120) {
                        referee_frame = CHICKEN_REFEREE_SIGNAL;
                        timer = 122;
                        ui_state->EnableResume();
                        SetUiWindowText(ui_state.Get(),
                                        gText_HarvestSpriteMiniGame_ChickenFestival_Start);
                        ui_state->DisableResume();
                    }
                    if (static_cast<u32>(timer - 122) <= 89)
                        ++timer;
                    if (timer == 212) {
                        referee_frame = CHICKEN_REFEREE_IDLE;
                        timer = 121;
                        ui_state->EnableResume();
                        CloseUiWindow(ui_state.Get());
                        show_instructions = 0;
                        introduction_finished = 1;
                    }
                    break;
                }
            }
        }

        DrawChickenFestivalArenaSprites(this, arena_tile_index);
        UpdateParticipantSlots();
        for (participant = 0; participant < CHICKEN_PARTICIPANT_COUNT; ++participant) {
            DrawChickenFestivalParticipant(this, participant, participant_tile_index);
            if (!slots[participant].presentation.effect_active)
                continue;

            effect_parameters[participant]->x = (slots[participant].position.x >> 8) - 9;
            effect_parameters[participant]->y = (slots[participant].position.y >> 8) - 32;
            if (UpdateIndexedResourceHandle(effect_handles[participant].Get()).flags.group_changed) {
                effect_groups[participant] = effect_handles[participant]->GetGroupData();
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = effect_groups[participant].tiles.GetData();
                    u32 tile = participant * 4 + effect_tile_index;
                    u32 bytes = effect_groups[participant].tiles.GetByteCount();
                    HardwareDmaQueue * pending = queue;
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(pending, transfer, data, tile, OBJ_VRAM_TILES, bytes);
                }
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = effect_groups[participant].palettes.GetData();
                    u32 bank = effect_palette.GetIndex();
                    u32 bytes = effect_groups[participant].palettes.GetByteCount();
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(queue, transfer, data, bank, OBJ_PLTT_BANKS, bytes);
                }
            }
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, effect_groups[participant].sprites.Data(),
                                       effect_groups[participant].sprites.Count(),
                                       effect_parameters[participant].Get());
        }
        for (i32 i = 0; i < CHICKEN_SHADOW_COUNT; ++i) {
            if (i < CHICKEN_DECORATION_COUNT) {
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, default_shadow_group.sprites.Data(), default_shadow_group.sprites.Count(),
                                           shadow_parameters[i].Get());
            } else {
                ChickenFestivalSlot const & slot = slots[i - CHICKEN_DECORATION_COUNT];
                shadow_parameters[i]->x = slot.position.x >> 8;
                shadow_parameters[i]->y = slot.position.y >> 8;
                shadow_parameters[i]->priority = slot.sprite_priority;
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, participant_shadow_group.sprites.Data(), participant_shadow_group.sprites.Count(),
                                           shadow_parameters[i].Get());
            }
        }
        if (!faded_in) {
            HardwareBlendObject * effect = blend.object;
            i16 step = BLEND_STEP_NORMAL;
            effect->blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&this->state)->Append(blend.object);
            faded_in = true;
        }
    }
}

extern "C" i32 GetChickenFestivalRingBoundaryResult(ChickenFestivalMinigameCore *, u32, u32);

extern "C" void UpdateChickenFestivalInstructionDemo(ChickenFestivalMinigameCore * core)
{
    if (core->instruction_page > CHICKEN_INSTRUCTION_CONFIRMATION)
        return;
    switch (core->instruction_page)
    {
    case CHICKEN_INSTRUCTION_INTRODUCTION:
        core->contestant_frames[0] = CHICKEN_CONTESTANT_IDLE;
        core->contestant_frames[1] = CHICKEN_CONTESTANT_WATCH;
        break;
    case CHICKEN_INSTRUCTION_RULES:
        core->slots[0].state = ChickenFestivalSlot::IDLE;
        core->slots[0].direction = ChickenFestivalSlot::DIRECTION_DOWN;
        core->demonstration_frame = 0;
        core->slots[0].attack_frame = 0;
        core->contestant_frames[0] = CHICKEN_CONTESTANT_WATCH;
        core->contestant_frames[1] = CHICKEN_CONTESTANT_WATCH;
        core->chicken_audio.StartIfChangedOrPaused(AUDIO_SFX_CHICKEN_CLUCK);
        break;
    case CHICKEN_INSTRUCTION_ENCOURAGEMENT:
        if (core->demonstration_frame == 1)
        {
            core->chicken_audio.Start(AUDIO_SFX_CHICKEN_SQUAWK);
            ResolveIndexedResourceHandle(core->effect_handles[1].Get(), 2);
            core->slots[1].presentation.effect_active = 1;
        }
        if (core->demonstration_frame <= 59)
        {
            core->contestant_frames[0] = CHICKEN_CONTESTANT_CHEER;
            ++core->slots[0].attack_frame;
            core->slots[0].state = ChickenFestivalSlot::ATTACKING;
            core->slots[1].state = ChickenFestivalSlot::HIT;
        }
        else if (core->demonstration_frame <= 179)
        {
            core->contestant_frames[0] = CHICKEN_CONTESTANT_WATCH;
            core->slots[0].state = ChickenFestivalSlot::MOVING;
            core->slots[1].state = ChickenFestivalSlot::MOVING;
            core->slots[1].movement_step = core->knockback_step;
            core->slots[1].direction = ChickenFestivalSlot::DIRECTION_DOWN;
        }
        else
        {
            core->slots[1].presentation.effect_active = 0;
            core->slots[0].state = ChickenFestivalSlot::IDLE;
            core->slots[1].state = ChickenFestivalSlot::IDLE;
            core->demonstration_frame = 180;
        }
        break;
    case CHICKEN_INSTRUCTION_RING_EDGE:
        core->chicken_audio.StartIfChangedOrPaused(AUDIO_SFX_CHICKEN_CLUCK);
        core->demonstration_frame = 0;
        core->slots[0].attack_frame = 0;
        core->slots[1].state = ChickenFestivalSlot::RESTING;
        core->slots[1].direction = ChickenFestivalSlot::DIRECTION_RIGHT;
        core->slots[0].direction = ChickenFestivalSlot::DIRECTION_LEFT;
        core->slots[0].ring_boundary_result = GetChickenFestivalRingBoundaryResult(
            core, core->slots[0].position.x, core->slots[0].position.y);
        if (core->slots[0].ring_boundary_result > 0)
            core->slots[0].state = ChickenFestivalSlot::MOVING;
        else if (core->slots[0].ring_boundary_result == 0)
        {
            core->slots[0].state = ChickenFestivalSlot::IDLE;
            core->ui_state->EnableResume();
        }
        break;
    case CHICKEN_INSTRUCTION_LEAVING_RING:
        core->slots[1].state = ChickenFestivalSlot::RESTING;
        core->slots[1].direction = ChickenFestivalSlot::DIRECTION_RIGHT;
        if (core->demonstration_frame == 1)
            core->chicken_audio.Start(AUDIO_SFX_CHICKEN_SQUAWK);
        if (core->demonstration_frame <= 59)
        {
            core->contestant_frames[0] = CHICKEN_CONTESTANT_CHEER;
            ++core->slots[0].attack_frame;
            core->slots[0].state = ChickenFestivalSlot::ATTACKING;
        }
        else if (core->demonstration_frame <= 179)
        {
            core->slots[0].state = ChickenFestivalSlot::MOVING;
            core->contestant_frames[0] = CHICKEN_CONTESTANT_WATCH;
        }
        else
            core->demonstration_frame = 180;
        if (core->slots[0].ring_boundary_result >= 0)
        {
            core->slots[0].ring_boundary_result = GetChickenFestivalRingBoundaryResult(
                core, core->slots[0].position.x, core->slots[0].position.y);
            if (core->slots[0].ring_boundary_result < 0)
            {
                core->ui_state->EnableResume();
                core->demonstration_frame = 180;
                core->slots[0].state = ChickenFestivalSlot::IDLE;
                if (core->slots[0].position.y >> 11 <= 9)
                    core->slots[0].sprite_priority = 2;
                core->slots[0].position.y += 768;
            }
        }
        break;
    case CHICKEN_INSTRUCTION_CONFIRMATION:
        core->slots[0].attack_frame = 0;
        core->demonstration_frame = 0;
        core->slots[0].sprite_priority = 1;
        for (u32 index = 0; index < CHICKEN_PARTICIPANT_COUNT; ++index)
        {
            core->slots[index].state = ChickenFestivalSlot::RESTING;
            core->slots[index].position.x = 120 << 8;
            core->slots[index].position.y = (index * 24 + 58) << 8;
        }
        core->slots[0].direction = ChickenFestivalSlot::DIRECTION_DOWN;
        core->slots[1].direction = ChickenFestivalSlot::DIRECTION_UP;
        core->contestant_frames[0] = CHICKEN_CONTESTANT_IDLE;
        break;
    }
    ++core->demonstration_frame;
}

void LoadChickenFestivalGraphics(ChickenFestivalMinigameCore * core)
{
    u16 tilemap[4096];
    EnableHardwareForcedBlank(core);
    Unpack(gMapRoseSquareTilemapLayer0Lz, tilemap);
    u16 * screen = BG_SCREEN_BLOCKS[30];
    for (i32 row = 0; row < CHICKEN_SCREEN_ROWS; ++row) {
        u16 const * source = tilemap + (CHICKEN_MAP_CROP_ROW + row) * CHICKEN_MAP_ROW_TILES + CHICKEN_MAP_CROP_COLUMN;
        CopyHardwareDma3(source, screen + row * CHICKEN_SCREEN_ROW_TILES,
            CHICKEN_SCREEN_ROW_TILES * sizeof(u16));
    }
    Unpack(gMapRoseSquareTilesLz, BG_CHAR_BLOCKS[0]);
    Unpack(gMapRoseSquareDayPaletteLz, BG_PLTT_BANKS[0]);
    Unpack(gUiLayeredSceneAuxMap0, BG_SCREEN_BLOCKS[29]);
    Unpack(gUiLayeredSceneAuxMap1, BG_SCREEN_BLOCKS[31]);
    Unpack(gUiLayeredSceneAuxTiles, BG_CHAR_BLOCKS[1]);
    CopyHardwareDma3(gChickenFestivalArenaPaletteBank7, BG_PLTT_BANKS[7], 512);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31) | BGCNT_CHARBASE(1));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29) | BGCNT_CHARBASE(1));
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[2][511 * TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(1, 184);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 224);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(3, 184);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 224);
    ResetChickenFestivalParticipants(core);
    UiStateOwner * ui = core->ui_state.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->dialogue_audio;
    ui->Update(&hardware->input, sprites, display, commands, interrupts, music);
}

extern "C" void LoadChickenFestivalParticipantGraphic(ChickenFestivalMinigameCore *, u8 index);

extern "C" void ResetChickenFestivalParticipants(ChickenFestivalMinigameCore * core)
{
    for (i32 i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        core->slots[i].position.x = 120 << 8;
        core->slots[i].position.y = (58 + i * 24) << 8;
        core->slots[i].movement_step = core->default_movement_step;
        core->slots[i].graphics_dirty = 1;
        core->slots[i].sprite_priority = 1;
        core->slots[i].state = ChickenFestivalSlot::RESTING;
        core->slots[i].cached_state = ChickenFestivalSlot::RESTING;
        core->slots[i].presentation.effect_active = 0;
    }
    core->slots[0].direction = ChickenFestivalSlot::DIRECTION_LEFT;
    core->slots[0].cached_direction = ChickenFestivalSlot::DIRECTION_LEFT;
    core->slots[1].direction = ChickenFestivalSlot::DIRECTION_RIGHT;
    core->slots[1].cached_direction = ChickenFestivalSlot::DIRECTION_RIGHT;
    LoadChickenFestivalParticipantGraphic(core, 0);
    LoadChickenFestivalParticipantGraphic(core, 1);
}

static inline void QueuePreviewTiles(HardwareDmaQueue * queue, IndexedResourceTileUnit const * source,
    u32 tile, u32 byte_count)
{
    DmaTransferDescriptor transfer;
    // Form the OBJ address after reading the tile range to avoid an extra spill.
    transfer.SetCopy(source, OBJ_VRAM_TILES[tile], byte_count);
    InsertDmaDescriptor(queue, transfer);
}

void ChickenFestivalMinigameCore::UpdateRoundPreview()
{
    HardwareSpriteOamRecord names[6];
    i32 const name_sprite_count = ARRAY_COUNT(names);
    i32 i;
    IndexedResourceHandle * icon;
    IndexedResourceHandle * backdrop;
    ObjTileCollectionEntry name_tiles;
    ObjTileCollectionEntry label_tiles;
    ObjTileCollectionEntry portrait_tiles;
    ObjTileCollectionEntry icon_tiles;
    ObjTileCollectionEntry backdrop_tiles;
    ObjTileCollectionEntry versus_tiles;

    name_tiles.Reset(name_sprite_count);
    i32 name_tile = name_tiles.GetTileIndex();
    label_tiles.Reset(5);
    i32 label_tile = label_tiles.GetTileIndex();
    portrait_tiles.Reset(8);
    i32 portrait_tile = portrait_tiles.GetTileIndex();
    icon_tiles.Reset(3);
    i32 icon_tile = icon_tiles.GetTileIndex();
    backdrop_tiles.Reset(7);
    i32 backdrop_tile = backdrop_tiles.GetTileIndex();
    versus_tiles.Reset(6);
    i32 versus_tile = versus_tiles.GetTileIndex();

    SelectRoundOpponent();
    PrepareChickenFestivalNameDisplay(this, name_tile);

    for (i = 0; i < name_sprite_count; ++i)
        FillHardwareDma3(0, &names[i], sizeof(names[i]));
    for (i = 0; i < name_sprite_count; ++i) {
        HardwareSpriteOamRecord & part = names[i];
        part.size = ST_OAM_SIZE_2;
        part.shape = ST_OAM_H_RECTANGLE;
        part.palette_bank = 0;
        part.tile_index = i * 8 + name_tile;
        part.mosaic = 1;
        if (i < 3) {
            i32 left = 56 + i * 32;
            part.x = left - (strlen(slots[0].presentation.name) >> 1) * 8;
            part.y = 48;
        } else {
            i32 left = 88 + i * 32;
            part.x = left - (strlen(slots[1].presentation.name) >> 1) * 8;
            part.y = 136;
        }
    }

    round_label_handle = new IndexedResourceHandle(round_label_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    round_label_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(round_label_handle.Get(), round_index);
    round_label_parameters->x = CHICKEN_ROUND_LABEL_X;
    round_label_parameters->y = CHICKEN_ROUND_LABEL_Y;
    round_label_parameters->tile_offset = label_tile;
    round_label_parameters->palette_offset = 1;
    round_label_parameters->mosaic = 1;
    round_label_group = round_label_handle->GetGroupData();
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), round_label_group.tiles.GetData(),
        OBJ_VRAM_TILES[label_tile], round_label_group.tiles.GetByteCount());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), round_label_group.palettes.GetData(),
        OBJ_PLTT_BANKS[1], round_label_group.palettes.GetByteCount());

    right_portrait_handle = new IndexedResourceHandle(right_portrait_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    right_portrait_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(right_portrait_handle.Get(), 0);
    right_portrait_parameters->x = 16;
    right_portrait_parameters->y = 74;
    right_portrait_parameters->tile_offset = portrait_tile;
    right_portrait_parameters->palette_offset = 2;
    right_portrait_parameters->mosaic = 1;
    right_portrait_group = right_portrait_handle->GetGroupData();
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), right_portrait_group.tiles.GetData(),
        OBJ_VRAM_TILES[portrait_tile], right_portrait_group.tiles.GetByteCount());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), right_portrait_group.palettes.GetData(),
        OBJ_PLTT_BANKS[2], right_portrait_group.palettes.GetByteCount());

    IndexedResourceSpriteParameters opponent;
    opponent.x = 144;
    opponent.y = 38;
    opponent.tile_offset = portrait_tile + 110;
    opponent.palette_offset = 3;
    opponent.mosaic = 1;
    IndexedResourceGroupResult base = left_portrait_archive->GetGroupData(0);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), base.tiles.GetData(),
        OBJ_VRAM_TILES[portrait_tile + 110], base.tiles.GetByteCount());

    left_portrait_handle = new IndexedResourceHandle(left_portrait_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    left_portrait_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(left_portrait_handle.Get(), opponent_indices[round_index]);
    left_portrait_parameters->x = 144;
    left_portrait_parameters->y = 38;
    left_portrait_parameters->tile_offset = portrait_tile + 220;
    left_portrait_parameters->palette_offset = 3;
    left_portrait_parameters->mosaic = 1;
    left_portrait_group = left_portrait_handle->GetGroupData();
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), left_portrait_group.tiles.GetData(),
        OBJ_VRAM_TILES[portrait_tile + 220], left_portrait_group.tiles.GetByteCount());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), left_portrait_group.palettes.GetData(),
        OBJ_PLTT_BANKS[3], left_portrait_group.palettes.GetByteCount());

    icon = new IndexedResourceHandle(chicken_icon_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    chicken_icon_handle = icon;
    ResolveIndexedResourceHandle(icon, 0);
    // Share one zero for the two word-sized modes across both icons.
    u32 modes = 0;
    for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        i32 tile = icon_tile + i * 4;
        IndexedResourceSpriteParameters * sprite = new IndexedResourceSpriteParameters(modes, modes);
        SmartPtr<IndexedResourceSpriteParameters> & entry = chicken_icon_parameters[i];
        entry = sprite;
        sprite->x = 40 + i * 158;
        sprite->y = 14;
        sprite->tile_offset = tile;
        sprite->palette_offset = 4;
        sprite->mosaic = 1;

        if (i == 0) {
            chicken_icon_parameters[i]->flips = SPRITE_FLIP_HORIZONTAL;
        }
        chicken_icon_groups[i] = chicken_icon_handle->GetGroupData();
        QueuePreviewTiles(GetHardwareDmaQueue(&state), chicken_icon_groups[i].tiles.GetData(),
            tile, chicken_icon_groups[i].tiles.GetByteCount());
        InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), chicken_icon_groups[i].palettes.GetData(),
            OBJ_PLTT_BANKS[4], chicken_icon_groups[i].palettes.GetByteCount());
    }

    backdrop = new IndexedResourceHandle(backdrop_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    backdrop_handle = backdrop;
    ResolveIndexedResourceHandle(backdrop, 0);
    backdrop_handle->SetPlaybackStep(144);
    for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        i32 offset = i * 36;
        IndexedResourceSpriteParameters * sprite = new IndexedResourceSpriteParameters;
        backdrop_parameters[i] = sprite;
        sprite->x = 16 + (i << 7);
        sprite->y = 74 - offset;
        sprite->tile_offset = backdrop_tile;
        sprite->palette_offset = 5;
        sprite->mosaic = 1;
    }

    IndexedResourceHandle * versus = new IndexedResourceHandle(versus_badge_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    versus_badge_handle = versus;
    ResolveIndexedResourceHandle(versus, 0);
    IndexedResourceSpriteParameters * badge = new IndexedResourceSpriteParameters;
    versus_badge_parameters = badge;
    badge->x = 96;
    badge->y = 72;
    badge->tile_offset = versus_tile;
    badge->palette_offset = 6;
    badge->mosaic = 1;

    bool first_frame = true;
    bool finishing = false;
    if (phase == ChickenFestivalMinigameCore::ROUND_PREVIEW) {
        do {
            // Keep the fade owner and sprite buffers live in the original Thumb spill order.
            HardwareBlendOwner * const & fade = &blend;
            UpdateHardwareFrame(this);
            UpdateHardwareInput(&state);
            u32 keys = GetHardwareRepeatedKeys(&state);
            if (first_frame) {
                fade->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                GetHardwareCommandList(&state)->Append(fade->object);
                first_frame = false;
            }
            if (finishing) {
                if (!fade->IsQueued())
                    phase = ChickenFestivalMinigameCore::ROUND_INTRODUCTION;
            } else if ((keys &= A_BUTTON) != 0) {
                // Only A remains set. Recompute the blend owner here instead of reusing the loop address.
                u32 index = (keys >> 1) + 1;
                HardwareBlendOwner * exit_blend = &blend + (index - 1);
                if (!exit_blend->IsQueued()) {
                    finishing = true;
                    exit_blend->End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(exit_blend->object);
                }
            }

            for (i = 0; i < name_sprite_count; ++i)
                GetHardwareSpriteBuffer(&state)->AppendSprite(names[i]);
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, round_label_group.sprites.Data(),
                                           round_label_group.sprites.Count(),
                                           round_label_parameters.Get());
            }
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, right_portrait_group.sprites.Data(),
                                           right_portrait_group.sprites.Count(),
                                           right_portrait_parameters.Get());
            }
            if (opponent_indices[round_index]) {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, left_portrait_group.sprites.Data(),
                                           left_portrait_group.sprites.Count(),
                                           left_portrait_parameters.Get());
            }
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, base.sprites.Data(), base.sprites.Count(),
                                           &opponent);
            }

            for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, chicken_icon_groups[i].sprites.Data(),
                                           chicken_icon_groups[i].sprites.Count(), chicken_icon_parameters[i].Get());
            }

            for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
                // Keep the owner address across the update, then read its current group.
                SmartPtr<IndexedResourceHandle> * const & backdrop_owner = &backdrop_handle;
                if (UpdateIndexedResourceHandle(backdrop_handle.Get()).flags.group_changed) {
                    backdrop_groups[i] = (*backdrop_owner)->GetGroupData();
                    QueuePreviewTiles(GetHardwareDmaQueue(&state), backdrop_groups[i].tiles.GetData(),
                        backdrop_tile, backdrop_groups[i].tiles.GetByteCount());
                    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state),
                        backdrop_groups[i].palettes.GetData(), OBJ_PLTT_BANKS[5],
                        backdrop_groups[i].palettes.GetByteCount());
                }
                {
                    HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                    DrawIndexedResourceSprites(buffer, backdrop_groups[i].sprites.Data(),
                                               backdrop_groups[i].sprites.Count(), backdrop_parameters[i].Get());
                }
            }
            if (UpdateIndexedResourceHandle(versus_badge_handle.Get()).flags.group_changed) {
                versus_badge_group = versus_badge_handle->GetGroupData();
                QueuePreviewTiles(GetHardwareDmaQueue(&state), versus_badge_group.tiles.GetData(),
                    versus_tile, versus_badge_group.tiles.GetByteCount());
                InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state),
                    versus_badge_group.palettes.GetData(), OBJ_PLTT_BANKS[6],
                    versus_badge_group.palettes.GetByteCount());
            }
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, versus_badge_group.sprites.Data(),
                                           versus_badge_group.sprites.Count(),
                                           versus_badge_parameters.Get());
            }
        } while (phase == ChickenFestivalMinigameCore::ROUND_PREVIEW);
    }
}

extern "C" {
extern u8 const gUiTwoLayerBackgroundMap0[];
extern u8 const gUiTwoLayerBackgroundMap1[];
extern u8 const gUiTwoLayerBackgroundTiles[];
extern u16 const gChickenFestivalNameEntryBackgroundPalette[];
char * CopyChickenFestivalNamePart(ChickenFestivalMinigameCore *, i32, i32, char const *);
}

extern "C" void PrepareChickenFestivalNameDisplay(ChickenFestivalMinigameCore * core, u32 first_tile)
{
    typedef UiTextTileBuffer<4> NamePart;
    i32 part;

    EnableHardwareForcedBlank(core);
    Unpack(gUiTwoLayerBackgroundMap0, BG_SCREEN_BLOCKS[CHICKEN_NAME_LOWER_BLOCK]);
    Unpack(gUiTwoLayerBackgroundMap1, BG_SCREEN_BLOCKS[CHICKEN_NAME_UPPER_BLOCK]);
    Unpack(gUiTwoLayerBackgroundTiles, BG_CHAR_BLOCKS[0]);
    FillHardwareDma3(0, BG_VRAM_TILES[CHICKEN_NAME_BLANK_TILE], TILE_SIZE_4BPP);
    CopyHardwareDma3(gChickenFestivalNameEntryBackgroundPalette, BG_PLTT_BANKS, BG_PLTT_SIZE);

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_SCREENBASE(CHICKEN_NAME_UPPER_BLOCK) | BGCNT_MOSAIC);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(CHICKEN_NAME_LOWER_BLOCK) | BGCNT_MOSAIC);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 0);

    volatile u16 * const colors = OBJ_PLTT_BANKS[0];
    colors[0] = RGB(0, 31, 0);
    colors[1] = RGB(30, 31, 31) | (1u << 15);
    colors[2] = RGB(20, 25, 31);

    for (part = 0; part < CHICKEN_NAME_PARTS; ++part) {
        core->name_tiles[part].Clear();
        char const * name = CopyChickenFestivalNamePart(core, CHICKEN_NAME_PAIRS_PER_PART,
            part * CHICKEN_NAME_PAIRS_PER_PART,
            core->slots[0].presentation.name);
        core->name_tiles[part].DrawStringExt(0, 0, name, 0, 1);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->name_tiles[part].TileData(),
            OBJ_VRAM_TILES[first_tile + part * NamePart::TileCount],
            core->name_tiles[part].TileBytes());

        core->name_tiles[part + CHICKEN_NAME_PARTS].Clear();
        name = CopyChickenFestivalNamePart(core, CHICKEN_NAME_PAIRS_PER_PART,
            part * CHICKEN_NAME_PAIRS_PER_PART,
            core->slots[1].presentation.name);
        core->name_tiles[part + CHICKEN_NAME_PARTS].DrawStringExt(0, 0, name, 0, 1);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->name_tiles[part + CHICKEN_NAME_PARTS].TileData(),
            OBJ_VRAM_TILES[first_tile + (CHICKEN_NAME_PARTS + part) * NamePart::TileCount],
            core->name_tiles[part + CHICKEN_NAME_PARTS].TileBytes());
    }
}

static inline u32 RandomChickenFestivalChoice(u32 limit)
{
    u32 sample = static_cast<u32>(rand()) & 0xFFFF;
    return (sample * limit) >> 16;
}

void ChickenFestivalMinigameCore::SelectRoundOpponent()
{
    u32 choice = 0;
    i32 index = 0;
    char * player = reinterpret_cast<char *>(&slots[0].presentation);
    char empty_byte = 0;
    char * opponent = reinterpret_cast<char *>(&slots[1].presentation);
    char * player_name = slots[0].presentation.name;
    char * opponent_name = slots[1].presentation.name;
    for (; index < static_cast<i32>(sizeof(ChickenFestivalSlotPresentation)); ++index) {
        player[index] = empty_byte;
        opponent[index] = empty_byte;
    }
    strcpy(player_name, player_entrant.name);
    switch (round_index) {
    case CHICKEN_ROUND_FIRST:
        choice = RandomChickenFestivalChoice(6);
        break;
    case CHICKEN_ROUND_SEMIFINAL:
        choice = RandomChickenFestivalChoice(7);
        choice += 6;
        break;
    case CHICKEN_ROUND_FINAL:
        choice = RandomChickenFestivalChoice(7);
        choice += 13;
        break;
    }
    opponent_indices[round_index] = choice;
    strcpy(opponent_name, gText_ChickenFestival_ContestantNames[choice]);
}

extern "C" {
void InitializeChickenFestivalRound(ChickenFestivalMinigameCore *);
void ToggleChickenFestivalPauseOnStart(ChickenFestivalMinigameCore *);
void UpdateChickenFestivalRoundInput(ChickenFestivalMinigameCore *);
void UpdateChickenFestivalCheerTimers(ChickenFestivalMinigameCore *);
void UpdateChickenFestivalAiAction(ChickenFestivalMinigameCore *, u8);
void UpdateChickenFestivalIdleFacing(ChickenFestivalMinigameCore *, u8);
void CheckChickenFestivalRoundWinner(ChickenFestivalMinigameCore *);
void DrawChickenFestivalCachedArenaSprites(ChickenFestivalMinigameCore *, u32);
}

void ChickenFestivalMinigameCore::UpdateActiveRound()
{
    ObjTileCollectionEntry pause_tiles;
    ObjTileCollectionEntry participant_tiles;
    ObjTileCollectionEntry arena_tiles;
    ObjTileCollectionEntry effect_tiles;
    ObjTileCollectionEntry marker_tiles;
    ObjTileCollectionEntry decoration_tiles;

    pause_tiles.Reset(6);
    u32 pause_tile = GetObjTileIndex(&pause_tiles, pause_tiles.handle);
    participant_tiles.Reset(3);
    u32 participant_tile = participant_tiles.GetTileIndex();
    arena_tiles.Reset(7);
    u32 arena_tile = arena_tiles.GetTileIndex();
    effect_tiles.Reset(3);
    u32 effect_tile = effect_tiles.GetTileIndex();
    marker_tiles.Reset(2);
    decoration_tiles.Reset(3);
    ObjPaletteCollectionEntry palette;

    pause_banner_handle = new IndexedResourceHandle(pause_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    pause_banner_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(pause_banner_handle.Get(), 0);
    pause_banner_parameters->x = 64;
    pause_banner_parameters->y = 64;
    pause_banner_parameters->tile_offset = pause_tile;
    pause_banner_parameters->palette_offset = pause_palette.GetIndex();
    pause_banner_group = pause_banner_handle->GetGroupData();

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = pause_banner_group.tiles.GetData();
        u32 index = pause_tile;
        u32 bytes = pause_banner_group.tiles.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = pause_banner_group.palettes.GetData();
        u32 index = pause_palette.GetIndex();
        u32 bytes = pause_banner_group.palettes.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_PLTT_BANKS, bytes);
    }

    InitializeChickenFestivalRound(this);

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = participant_shadow_group.tiles.GetData();
        u32 index = marker_tiles.GetTileIndex();
        u32 bytes = participant_shadow_group.tiles.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = default_shadow_group.tiles.GetData();
        u32 index = decoration_tiles.GetTileIndex();
        u32 bytes = default_shadow_group.tiles.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    i32 i;
    for (i = 0; i < CHICKEN_SHADOW_COUNT; ++i) {
        if (i < CHICKEN_DECORATION_COUNT)
            shadow_parameters[i]->tile_offset = decoration_tiles.GetTileIndex();
        else
            shadow_parameters[i]->tile_offset = marker_tiles.GetTileIndex();
        shadow_parameters[i]->mosaic = 1;
    }
    for (i = 0; i < CHICKEN_SHADOW_COUNT; ++i) {
        if (i < CHICKEN_DECORATION_COUNT) {
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, default_shadow_group.sprites.Data(), default_shadow_group.sprites.Count(),
                                       shadow_parameters[i].Get());
        } else {
            ChickenFestivalSlot const & slot = slots[i - CHICKEN_DECORATION_COUNT];
            shadow_parameters[i]->x = slot.position.x >> 8;
            shadow_parameters[i]->y = slot.position.y >> 8;
            shadow_parameters[i]->priority = slot.sprite_priority;
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, participant_shadow_group.sprites.Data(), participant_shadow_group.sprites.Count(),
                                       shadow_parameters[i].Get());
        }
    }

    for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        effect_parameters[i]->tile_offset = effect_tile + i * 4;

        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
            void const * data = effect_groups[i].tiles.GetData();
            u32 index = effect_tile + i * 4;
            u32 bytes = effect_groups[i].tiles.GetByteCount();
            DmaTransferDescriptor transfer;
            TransferChickenGraphics(queue, transfer, data, index, OBJ_VRAM_TILES, bytes);
        }
    }
    DrawChickenFestivalCachedArenaSprites(this, arena_tile);

    u8 participant;
    while (phase == ChickenFestivalMinigameCore::ROUND_ACTIVE) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        ToggleChickenFestivalPauseOnStart(this);

        if (!paused) {
            UpdateChickenFestivalRoundInput(this);
            UpdateChickenFestivalCheerTimers(this);

            for (participant = 0; participant < CHICKEN_PARTICIPANT_COUNT; ++participant) {

                slots[participant].ring_boundary_result = GetChickenFestivalRingBoundaryResult(
                    this, slots[participant].position.x, slots[participant].position.y);
                if (!slots[participant].allow_action_choice) {
                    if (slots[participant].attack_active && !slots[participant].reaction_active) {
                        if (participant == 0)
                            UpdateChickenFestivalAttack(this, 0, 1);
                        else
                            UpdateChickenFestivalAttack(this, 1, 0);
                    }
                    if (slots[participant].reaction_active == 1)
                        UpdateChickenFestivalParticipantAction(this, participant);
                    if (!slots[participant].allow_action_choice)
                        continue;
                }

                if (slots[participant].action_choice_timer > action_choice_interval) {
                    SelectChickenFestivalParticipantAction(&slots[participant]);
                    slots[participant].action_choice_timer = 0;
                }
                // The action dispatcher compares the stored choice as a signed word.
                switch (static_cast<i32>(slots[participant].action_choice)) {
                case ChickenFestivalSlot::ACTION_AI_MOVEMENT:
                    chicken_audio.StartIfChangedOrPaused(AUDIO_SFX_CHICKEN_CLUCK);
                    UpdateChickenFestivalAiAction(this, participant);
                    break;
                case ChickenFestivalSlot::ACTION_REST:
                    if (!slots[participant].action_choice_timer)
                        SetRandomRestFacing(participant);
                    break;
                case ChickenFestivalSlot::ACTION_ALTERNATE_REST:
                    if (!slots[participant].action_choice_timer)
                        SetRandomAlternateRestFacing(participant);
                    break;
                case ChickenFestivalSlot::ACTION_IDLE:
                    if (!slots[participant].action_choice_timer)
                        UpdateChickenFestivalIdleFacing(this, participant);
                    break;
                }

                // Each action advances both timers, even when both chickens act in one frame.
                ++slots[0].action_choice_timer;
                ++slots[1].action_choice_timer;
            }
            CheckChickenFestivalRoundWinner(this);
            UpdateParticipantSlots();
        } else {
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, pause_banner_group.sprites.Data(),
                                       pause_banner_group.sprites.Count(), pause_banner_parameters.Get());
        }

        // The vertical screen position determines which chicken is submitted first.
        for (participant = 0; participant < CHICKEN_PARTICIPANT_COUNT; ++participant) {
            if (slots[0].position.y > slots[1].position.y)
                DrawChickenFestivalParticipant(this, participant, participant_tile);
            else
                DrawChickenFestivalParticipant(this, 1 - participant, participant_tile);
            if (!slots[participant].presentation.effect_active)
                continue;

            effect_parameters[participant]->x = (slots[participant].position.x >> 8) - 9;
            effect_parameters[participant]->y = (slots[participant].position.y >> 8) - 32;
            if (UpdateIndexedResourceHandle(effect_handles[participant].Get()).flags.group_changed) {
                effect_groups[participant] = effect_handles[participant]->GetGroupData();
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = effect_groups[participant].tiles.GetData();
                    u32 tile = participant * 4 + effect_tile;
                    u32 bytes = effect_groups[participant].tiles.GetByteCount();
                    HardwareDmaQueue * pending = queue;
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(pending, transfer, data, tile, OBJ_VRAM_TILES, bytes);
                }
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = effect_groups[participant].palettes.GetData();
                    u32 bank = effect_palette.GetIndex();
                    u32 bytes = effect_groups[participant].palettes.GetByteCount();
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(queue, transfer, data, bank, OBJ_PLTT_BANKS, bytes);
                }
            }
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, effect_groups[participant].sprites.Data(),
                                       effect_groups[participant].sprites.Count(),
                                       effect_parameters[participant].Get());
        }

        DrawChickenFestivalArenaSprites(this, arena_tile);
        for (i = 0; i < CHICKEN_SHADOW_COUNT; ++i) {
            if (i < CHICKEN_DECORATION_COUNT) {
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, default_shadow_group.sprites.Data(), default_shadow_group.sprites.Count(),
                                           shadow_parameters[i].Get());
            } else {
                ChickenFestivalSlot const & slot = slots[i - CHICKEN_DECORATION_COUNT];
                shadow_parameters[i]->x = slot.position.x >> 8;
                shadow_parameters[i]->y = slot.position.y >> 8;
                shadow_parameters[i]->priority = slot.sprite_priority;
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, participant_shadow_group.sprites.Data(), participant_shadow_group.sprites.Count(),
                                           shadow_parameters[i].Get());
            }
        }
    }
}

extern "C" void InitializeChickenFestivalRound(ChickenFestivalMinigameCore * core)
{
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON
        | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
    for (u8 index = 0; index < CHICKEN_PARTICIPANT_COUNT; ++index) {
        core->slots[index].cheer_timer_active = 0;
        core->slots[index].attack_frame = 0;
        core->slots[index].attack_check_timer = 0;
        core->slots[index].attack_active = 0;
        core->slots[index].reaction_active = 0;
        core->slots[index].position.x = 120 << 8;
        core->slots[index].position.y = (index * 24 + 58) << 8;
        core->slots[index].movement_step = core->default_movement_step;
        core->slots[index].won_last_attack = 0;
        core->slots[index].state = ChickenFestivalSlot::RESTING;
        core->slots[index].cached_state = ChickenFestivalSlot::RESTING;
        core->slots[index].graphics_dirty = 1;
        core->slots[index].action_choice = ChickenFestivalSlot::ACTION_IDLE;
        core->slots[index].reaction = ChickenFestivalSlot::REACTION_NONE;
        core->slots[index].reaction_timer = 0;
        core->slots[index].allow_action_choice = 1;
        core->slots[index].action_choice_timer = 0;
        core->slots[index].cheer_timer = 0;
        core->slots[index].ai_turn_ticks = core->ai_turn_interval;
        core->slots[index].ai_action_ticks = 2;
        core->slots[index].sprite_priority = 1;
        core->slots[index].presentation.effect_active = 0;
    }
    core->slots[0].direction = ChickenFestivalSlot::DIRECTION_DOWN;
    core->slots[0].cached_direction = ChickenFestivalSlot::DIRECTION_LEFT;
    core->slots[1].direction = ChickenFestivalSlot::DIRECTION_UP;
    core->slots[1].cached_direction = ChickenFestivalSlot::DIRECTION_RIGHT;

    LoadChickenFestivalParticipantGraphic(core, 0);
    LoadChickenFestivalParticipantGraphic(core, 1);
    core->contestant_frames[0] = core->contestant_frames[1] = CHICKEN_CONTESTANT_WATCH;
    core->referee_frame = CHICKEN_REFEREE_IDLE;

    switch (core->round_index) {
    case CHICKEN_ROUND_FIRST:
        if (core->player_entrant.year == 0) {
            core->slots[1].affection = RandomChickenFestivalChoice(86);
        }
        else
            core->slots[1].affection = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
        break;
    case CHICKEN_ROUND_SEMIFINAL:
        if (core->player_entrant.year == 0) {
            core->slots[1].affection = RandomChickenFestivalChoice(171);
        }
        else
            core->slots[1].affection = (static_cast<u32>(rand()) & 0xFFFF) >> 8;
        break;
    case CHICKEN_ROUND_FINAL:
        if (core->player_entrant.year == 0)
            core->slots[1].affection = (static_cast<u32>(rand()) & 0xFFFF) >> 8;
        else {
            u32 range = 85;
            u32 scaled_roll = (static_cast<u32>(rand()) & 0xFFFF) * range;
            u8 & opponent_affection = core->slots[1].affection;
            opponent_affection = (scaled_roll >> 16) + 171;
        }
        break;
    }
    core->slots[0].affection = core->player_entrant.affection;
    core->opponent_response_ticks = 0;
}

void ChickenFestivalMinigameCore::PrepareRoundDisplay()
{
    GetHardwareDisplayState(&this->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON
        | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&this->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
    GetHardwareDisplayState(&this->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&this->state)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[2][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    UiStateOwner * window = ui_state.Get();
    HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
    window->Update(input, sprites, display, commands, interrupts, nullptr);
    slots[1].graphics_dirty = 1;
    slots[0].graphics_dirty = 1;
}

void ChickenFestivalMinigameCore::UpdateRoundResult()
{
    ui_state = nullptr;
    ui_state = new UiStateOwner(0, 15, 0, 0, ObjTileCollection(), ObjPaletteCollection());
    ui_state->ShowPortrait(0);

    ObjTileCollectionEntry participant_tiles;
    ObjTileCollectionEntry arena_tiles;
    ObjTileCollectionEntry result_tiles;
    ObjTileCollectionEntry reserved_tiles_0;
    ObjTileCollectionEntry reserved_tiles_1;
    participant_tiles.Reset(3);
    u32 participant_tile_index = participant_tiles.GetTileIndex();
    arena_tiles.Reset(7);
    u32 arena_tile_index = arena_tiles.GetTileIndex();
    result_tiles.Reset(5);
    ObjPaletteCollectionEntry result_palette;

    winner_message[0] = '\0';
    if (slots[1].ring_boundary_result < 0)
        winner_message += slots[0].presentation.name;
    else
        winner_message += slots[1].presentation.name;

    i32 resume_timer = CHICKEN_WINNER_RESUME_DELAY_FRAMES + 1;
    i32 message_step = CHICKEN_RESULT_STOP;
    PrepareRoundDisplay();
    InitializeChickenFestivalRoundOverlaySprites(this, result_palette);
    DrawChickenFestivalParticipant(this, 0, participant_tile_index);
    DrawChickenFestivalParticipant(this, 1, participant_tile_index);
    LoadChickenFestivalArenaSprites(this, arena_tile_index);
    round_audio.StartOrContinue(AUDIO_SFX_CHICKEN_FESTIVAL_ROUND);

    bool fading_out = false;
    while (phase == ChickenFestivalMinigameCore::ROUND_RESULT) {
        GameSceneTalkWindowOwner & dialogue = ui_state;
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        i32 previous_state = dialogue->GetState();
        UiStateOwner const * window = dialogue.Get();
        HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
        HardwareMusicPlayerSlot * music = &dialogue_audio;
        i32 state = window->Update(input, sprites, display, commands, interrupts, music);

        if (fading_out) {
            if (!blend.IsQueued())
                phase = ChickenFestivalMinigameCore::ROUND_PREVIEW;
        } else {
            switch (state) {
            case UI_WINDOW_HIDDEN:
                if (message_step >= CHICKEN_RESULT_FINISHED) {
                    fading_out = true;
                    blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&this->state)->Append(blend.object);
                    if (slots[1].ring_boundary_result < 0) {
                        if (round_index < CHICKEN_ROUND_FINAL) {
                            ++round_index;
                        } else {
                            finished = true;
                            won = true;
                        }
                    } else {
                        finished = true;
                    }
                } else {
                    OpenUiWindow(dialogue.Get());
                }
                break;
            case UI_WINDOW_READY:
                if (previous_state != UI_WINDOW_OPENING) {
                    CloseUiWindow(dialogue.Get());
                } else {
                    switch (message_step) {
                    case CHICKEN_RESULT_STOP:
                        SetUiWindowText(dialogue.Get(),
                            gText_HarvestSpriteMiniGame_ChickenFestival_Stop);
                        message_step = CHICKEN_RESULT_WINNER;
                        break;
                    case CHICKEN_RESULT_WINNER:
                        round_audio.Stop();
                        contestant_frames[0] = CHICKEN_CONTESTANT_IDLE;
                        contestant_frames[1] = CHICKEN_CONTESTANT_WATCH;
                        referee_frame = CHICKEN_REFEREE_IDLE;
                        winner_message += gText_HarvestSpriteMiniGame_ChickenFestival_WinnerSuffix;
                        SetUiWindowText(dialogue.Get(), winner_message);
                        dialogue->DisableResume();
                        resume_timer = 0;
                        ++message_step;
                        break;
                    }
                }
                break;
            }
        }

        if (resume_timer < CHICKEN_WINNER_RESUME_DELAY_FRAMES)
            ++resume_timer;
        if (resume_timer == CHICKEN_WINNER_RESUME_DELAY_FRAMES)
            dialogue->EnableResume();

        for (i32 i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
            if (slots[0].ring_boundary_result < 0)
                DrawChickenFestivalParticipant(this, 1 - i, participant_tile_index);
            else
                DrawChickenFestivalParticipant(this, i, participant_tile_index);
        }
        DrawChickenFestivalArenaSprites(this, arena_tile_index);
        for (i32 i = 0; i < CHICKEN_SHADOW_COUNT; ++i) {
            if (i < CHICKEN_DECORATION_COUNT) {
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, default_shadow_group.sprites.Data(),
                    default_shadow_group.sprites.Count(), shadow_parameters[i].Get());
            } else {
                ChickenFestivalSlot const & slot = slots[i - CHICKEN_DECORATION_COUNT];
                shadow_parameters[i]->x = slot.position.x >> 8;
                shadow_parameters[i]->y = slot.position.y >> 8;
                shadow_parameters[i]->priority = slot.sprite_priority;
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, participant_shadow_group.sprites.Data(),
                    participant_shadow_group.sprites.Count(), shadow_parameters[i].Get());
            }
        }
    }
}

extern "C" u16 GetChickenFestivalParticipantAnimation(ChickenFestivalMinigameCore * core,
    i32 state, i32 direction, u8 participant)
{
    if (participant == 1)
        participant = core->round_index + 1;

    return gChickenFestivalParticipantAnimations[participant][state]
         + gChickenFestivalDirectionOffsets[direction];
}

extern "C" void LoadChickenFestivalParticipantGraphic(ChickenFestivalMinigameCore * core, u8 index)
{
    const i16 playback_step_q8 = ANIMATION_STEP_NORMAL;
    core->participant_handles[index] = new IndexedResourceHandle(core->actor_archive.Get(), 0, playback_step_q8);
    core->participant_parameters[index] = new IndexedResourceSpriteParameters;

    IndexedResourceHandle * handle = core->participant_handles[index].Get();
    ResolveIndexedResourceHandle(handle,
        GetChickenFestivalParticipantAnimation(core, core->slots[index].state, core->slots[index].direction, index));
    core->participant_handles[index]->SetPlaybackStep(playback_step_q8);
}

extern "C" void DrawChickenFestivalParticipant(ChickenFestivalMinigameCore * core, u8 index,
                                               u32 first_tile)
{
    if (core->slots[index].cached_direction != core->slots[index].direction
        || core->slots[index].cached_state != core->slots[index].state) {
        core->slots[index].cached_direction = core->slots[index].direction;
        core->slots[index].cached_state = core->slots[index].state;
        ResolveIndexedResourceHandle(
            core->participant_handles[index].Get(),
            GetChickenFestivalParticipantAnimation(core, core->slots[index].state, core->slots[index].direction, index));
    }

    u32 changed = core->slots[index].graphics_dirty != 0;
    IndexedResourceUpdateResult update = UpdateIndexedResourceHandle(core->participant_handles[index].Get());
    // The original tests the low byte of the group-change flags.
    changed |= ((static_cast<u8>(update.value) >> 1) & 1);
    core->slots[index].graphics_dirty = changed;

    IndexedResourceGroupResult group = core->participant_handles[index]->GetGroupData();
    IndexedResourceSpriteParameters parameters;
    DmaTransferDescriptor copy;
    u32 state;
    // Keep the copied sprite parameters and the state in the same Thumb allocation scope.
    do {
        parameters = *core->participant_parameters[index].Get();
        parameters.x = core->slots[index].position.x >> 8;
        state = core->slots[index].state;
    } while (0);
    if (state != ChickenFestivalSlot::ATTACKING)
        parameters.y = core->slots[index].position.y >> 8;
    else
        parameters.y = core->slots[index].sprite_y_q8 >> 8;
    u32 tile;
    parameters.tile_offset = tile = first_tile + index * 4;
    parameters.palette_offset = core->participant_palettes[index].GetIndex();
    parameters.mosaic = 1;
    parameters.priority = core->slots[index].sprite_priority;
    {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        // Retain the record pointer while resolving the optional sprite count.
        DrawIndexedResourceSprites(buffer, group.sprites.Data(), group.sprites.Count(), &parameters);
    }

    // Keep queue acquisition separate from the tile and palette lookups.
    if (core->slots[index].graphics_dirty) {
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileRange const * tiles = &group.tiles;
            IndexedResourceTileUnit const * data = tiles->data;
            u32 size = tiles->GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, copy, data, tile, OBJ_VRAM_TILES, size);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourcePaletteBank const * palette = group.palettes.data;
            u32 bank = core->participant_palettes[index].GetIndex();
            u32 size = group.palettes.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, copy, palette, bank, OBJ_PLTT_BANKS, size);
        }
        core->slots[index].graphics_dirty = 0;
    }
}

extern "C" void UpdateChickenFestivalOpponentResponse(ChickenFestivalMinigameCore * core)
{
    if (core->slots[1].state <= ChickenFestivalSlot::MOVING) {
        if (IsChickenFestivalTargetInCone(core, core->slots[1].position.x, core->slots[1].position.y,
            core->slots[1].direction, core->slots[0].position.x, core->slots[0].position.y,
            core->attack_radius_pixels, core->cone_half_angle)) {
            if (core->slots[1].affection > 80) {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll < core->response_thresholds[0].high_affection)
                    TryStartChickenFestivalOpponentAttack(core);
            } else {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll > core->response_thresholds[0].low_affection)
                    TryStartChickenFestivalOpponentAttack(core);
            }
        } else if (core->GetRelativeTargetDirection(1, 0) == CHICKEN_TARGET_AHEAD) {
            if (core->slots[1].affection > 80) {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll < core->response_thresholds[1].high_affection)
                    TryStartChickenFestivalOpponentAttack(core);
            } else {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll > core->response_thresholds[1].low_affection)
                    TryStartChickenFestivalOpponentAttack(core);
            }
        } else if (core->slots[1].affection > 80) {
            u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
            if (roll > core->response_thresholds[2].high_affection)
                TryStartChickenFestivalOpponentAttack(core);
        } else {
            u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
            if (roll < core->response_thresholds[2].low_affection)
                TryStartChickenFestivalOpponentAttack(core);
        }
    } else if (core->slots[1].affection > 80) {
        u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
        if (roll < core->response_thresholds[3].high_affection)
            TryStartChickenFestivalOpponentAttack(core);
    } else {
        u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
        if (roll > core->response_thresholds[3].low_affection)
            TryStartChickenFestivalOpponentAttack(core);
    }
}

extern "C" void TryStartChickenFestivalOpponentAttack(ChickenFestivalMinigameCore * self)
{
    self->slots[1].cheer_timer_active = 1;

    if (self->slots[1].state > ChickenFestivalSlot::MOVING)
    {
        return;
    }

    self->slots[1].allow_action_choice = 0;
    self->slots[1].attack_frame = 0;
    self->slots[1].attack_active = 1;
    self->slots[1].state = ChickenFestivalSlot::ATTACKING;

    self->chicken_audio.Start(AUDIO_SFX_CHICKEN_CLUCK);
}

extern "C" i32 GetChickenFestivalRingBoundaryResult(ChickenFestivalMinigameCore *, u32 x_q8, u32 y_q8)
{
    u32 x_bits = x_q8 << 16;
    u32 y_bits = y_q8 << 16;
    i32 a;
    i32 b;
    i32 v;

    a = (x_bits >> 24) - 120;
    b = (y_bits >> 24) - 76;
    v = 0x384000 - (a * a * 1600 + b * b * 2304);

    if ((u32)(v - 1) <= 0x2c6fe)
        v = 0;

    return v;
}

extern "C" void SetChickenFestivalHitReactions(ChickenFestivalMinigameCore * self, u8 attacker);
extern "C" void SetChickenFestivalMissReaction(ChickenFestivalMinigameCore * self, u8 attacker);

extern "C" void UpdateChickenFestivalAttack(ChickenFestivalMinigameCore * core,
    u8 index, u8 target_index)
{
    ++core->slots[index].attack_frame;
    ++core->slots[index].attack_check_timer;
    if (core->slots[index].attack_check_timer < core->attack_check_limit)
    {
        if (core->slots[target_index].state == ChickenFestivalSlot::ATTACKING)
        {
            if (IsChickenFestivalTargetInCone(core, core->slots[target_index].position.x, core->slots[target_index].position.y,
                    core->slots[target_index].direction, core->slots[index].position.x, core->slots[index].position.y,
                    core->attack_radius_pixels, core->cone_half_angle)
                && IsChickenFestivalTargetInCone(core, core->slots[index].position.x, core->slots[index].position.y,
                    core->slots[index].direction, core->slots[target_index].position.x, core->slots[target_index].position.y,
                    core->attack_radius_pixels, core->cone_half_angle))
            {
                core->slots[index].attack_active = 0;
                core->slots[index].reaction_active = 1;
                core->slots[target_index].attack_active = 0;
                core->slots[target_index].reaction_active = 1;
                core->slots[target_index].allow_action_choice = 0;
                core->slots[index].reaction_timer = 0;
                core->slots[target_index].reaction_timer = 0;
                ResolveChickenFestivalClash(core);
                return;
            }
        }
    }
    else
    {
        if (IsChickenFestivalTargetInCone(core, core->slots[index].position.x, core->slots[index].position.y,
            core->slots[index].direction, core->slots[target_index].position.x, core->slots[target_index].position.y,
            core->attack_radius_pixels, core->cone_half_angle))
        {
            SetChickenFestivalHitReactions(core, index);
            ResolveIndexedResourceHandle(core->effect_handles[target_index].Get(), 2);
            core->slots[target_index].presentation.effect_active = 1;
            core->slots[index].won_last_attack = 1;
            core->slots[index].attack_active = 0;
            core->slots[index].reaction_active = 1;
            core->slots[target_index].attack_active = 0;
            core->slots[target_index].reaction_active = 1;
            core->slots[target_index].allow_action_choice = 0;
            core->slots[target_index].reaction_timer = 0;
            return;
        }
    }
    if (core->slots[index].attack_check_timer > 1)
        core->slots[index].attack_check_timer = 0;
    if (core->slots[index].attack_frame > 59)
    {
        core->slots[index].attack_frame = 0;
        SetChickenFestivalMissReaction(core, index);
        core->slots[index].won_last_attack = 0;
        core->slots[index].attack_active = 0;
        core->slots[index].reaction_active = 1;
        core->round_audio.Start(AUDIO_SFX_VICTORY);
    }
}

extern "C" bool IsChickenFestivalTargetInCone(ChickenFestivalMinigameCore const *,
    u16 origin_x, u16 origin_y, i32 direction, u16 target_x, u16 target_y,
    u8 radius, u16 half_angle)
{
    // The right-facing cone wraps around zero on the 16-bit angle circle.
    u32 wrapped_half_width = half_angle;
    i32 signed_half_width = static_cast<u16>(wrapped_half_width);
    i32 dx = (target_x >> 8) - (origin_x >> 8);
    i32 dy = (origin_y >> 8) - (target_y >> 8);
    if (dx * dx + dy * dy > radius * radius)
        return false;
    u16 angle = ArcTan2(dx, dy);
    i32 lower_bound;
    if (direction == ChickenFestivalSlot::DIRECTION_RIGHT) {
        if (angle < wrapped_half_width)
            return true;
        lower_bound = 0x10000 - wrapped_half_width;
    } else {
        i32 center = direction;
        if (center == ChickenFestivalSlot::DIRECTION_LEFT)
            center = ChickenFestivalSlot::DIRECTION_RIGHT;
        ++center;
        center <<= 14;
        if (angle >= signed_half_width + center)
            return false;
        lower_bound = center - signed_half_width;
    }
    if (angle <= lower_bound)
        return false;
    return true;
}

extern "C" void ResolveChickenFestivalClash(ChickenFestivalMinigameCore * core)
{
    u32 percentage_range = 100;
    u32 roll = (percentage_range * (static_cast<u32>(rand()) & 0xFFFF)) >> 16;
    if (core->slots[0].affection > core->slots[1].affection) {
        if (roll < 90) {
            core->slots[0].reaction = ChickenFestivalSlot::REACTION_WON_CLASH;
            ResolveIndexedResourceHandle(core->effect_handles[1].Get(), 2);
            core->slots[1].presentation.effect_active = 1;
            core->slots[1].reaction = ChickenFestivalSlot::REACTION_LOST_CLASH;
        } else {
            core->slots[0].reaction = ChickenFestivalSlot::REACTION_LOST_CLASH;
            ResolveIndexedResourceHandle(core->effect_handles[0].Get(), 2);
            core->slots[0].presentation.effect_active = 1;
            core->slots[1].reaction = ChickenFestivalSlot::REACTION_WON_CLASH;
        }
    } else {
        if (roll >= 90) {
            core->slots[0].reaction = ChickenFestivalSlot::REACTION_WON_CLASH;
            ResolveIndexedResourceHandle(core->effect_handles[1].Get(), 2);
            core->slots[1].presentation.effect_active = 1;
            core->slots[1].reaction = ChickenFestivalSlot::REACTION_LOST_CLASH;
        } else {
            core->slots[0].reaction = ChickenFestivalSlot::REACTION_LOST_CLASH;
            ResolveIndexedResourceHandle(core->effect_handles[0].Get(), 2);
            core->slots[0].presentation.effect_active = 1;
            core->slots[1].reaction = ChickenFestivalSlot::REACTION_WON_CLASH;
        }
    }
    for (i32 index = 0; index < CHICKEN_PARTICIPANT_COUNT; ++index) {
        if (core->slots[index].reaction == ChickenFestivalSlot::REACTION_LOST_CLASH)
            core->slots[index].won_last_attack = 0;
        else
            core->slots[index].won_last_attack = 1;
    }
}

extern "C" void SetChickenFestivalHitReactions(ChickenFestivalMinigameCore * self, u8 attacker)
{
    if (attacker != 0)
    {
        self->slots[0].reaction = ChickenFestivalSlot::REACTION_GOT_HIT;
        self->slots[1].reaction = ChickenFestivalSlot::REACTION_HIT_TARGET;
    }
    else
    {
        self->slots[0].reaction = ChickenFestivalSlot::REACTION_HIT_TARGET;
        self->slots[1].reaction = ChickenFestivalSlot::REACTION_GOT_HIT;
    }
}

extern "C" void SetChickenFestivalMissReaction(ChickenFestivalMinigameCore * self, u8 attacker)
{
    if (attacker)
        self->slots[1].reaction = ChickenFestivalSlot::REACTION_MISS;
    else
        self->slots[0].reaction = ChickenFestivalSlot::REACTION_MISS;
}

static inline void ResetChickenFestivalParticipantAction(ChickenFestivalMinigameCore * core,
    u32 index)
{
    core->slots[index].reaction_timer = 0;
    core->slots[index].reaction = ChickenFestivalSlot::REACTION_NONE;
    core->slots[index].allow_action_choice = 1;
    core->slots[index].reaction_active = 0;
    core->slots[index].movement_step = core->default_movement_step;
    core->slots[index].action_choice_timer = core->action_choice_interval + 1;
}

extern "C" void UpdateChickenFestivalParticipantAction(ChickenFestivalMinigameCore * core, u8 index)
{
    u8 other = index + 1;
    if (other > 1)
        other = 0;
    if (static_cast<u8>(core->slots[index].attack_frame - 1) <= 58 && core->slots[index].state == ChickenFestivalSlot::ATTACKING) {
        if (++core->slots[index].attack_frame > 59) {
            core->slots[index].attack_frame = 0;
            core->round_audio.Start(AUDIO_SFX_VICTORY);
        }
        return;
    }

    switch (core->slots[index].reaction) {
    case ChickenFestivalSlot::REACTION_NONE:
        core->slots[index].allow_action_choice = 1;
        core->slots[index].reaction_active = 0;
        break;
    case ChickenFestivalSlot::REACTION_MISS:
        if (core->slots[index].reaction_timer < core->miss_duration) {
            core->slots[index].movement_step = core->miss_step;
            core->slots[index].state = ChickenFestivalSlot::MOVING;
        } else
            ResetChickenFestivalParticipantAction(core, index);
        break;
    case ChickenFestivalSlot::REACTION_HIT_TARGET:
        if (core->slots[index].reaction_timer < core->hit_duration - 60) {
            core->slots[index].movement_step = core->successful_attack_step;
            core->slots[index].state = ChickenFestivalSlot::MOVING;
        } else
            ResetChickenFestivalParticipantAction(core, index);
        break;
    case ChickenFestivalSlot::REACTION_WON_CLASH:
        if (core->slots[index].reaction_timer < 60) {
            core->slots[index].state = ChickenFestivalSlot::ATTACKING;
            core->slots[index].attack_frame = 1;
            core->slots[index].reaction_timer = 60;
        } else if (core->slots[index].reaction_timer < core->clash_win_duration) {
            core->slots[index].movement_step = core->knockback_step;
            core->slots[index].state = ChickenFestivalSlot::MOVING;
        } else
            ResetChickenFestivalParticipantAction(core, index);
        break;
    case ChickenFestivalSlot::REACTION_GOT_HIT:
        if (core->slots[index].reaction_timer < 60) {
            if (core->slots[index].reaction_timer == 0) {
                if (core->slots[index].state <= ChickenFestivalSlot::MOVING)
                    core->slots[index].movement_step = core->initial_hit_step;
                if (core->slots[index].state == ChickenFestivalSlot::RESTING || core->slots[index].state == ChickenFestivalSlot::RESTING_ALTERNATE)
                    core->slots[index].movement_step = core->knockback_step;
            }
            core->slots[index].state = ChickenFestivalSlot::HIT;
        } else if (core->slots[index].reaction_timer < core->hit_duration) {
            if (core->slots[index].reaction_timer == 60)
                core->slots[index].direction = core->slots[other].direction;
            core->slots[index].state = ChickenFestivalSlot::MOVING;
        } else {
            core->slots[index].presentation.effect_active = 0;
            ResetChickenFestivalParticipantAction(core, index);
        }
        break;
    case ChickenFestivalSlot::REACTION_LOST_CLASH:
        if (core->slots[index].reaction_timer < 30)
            core->slots[index].state = ChickenFestivalSlot::HIT;
        else if (core->slots[index].reaction_timer < core->clash_loss_duration - 60) {
            if (core->slots[index].reaction_timer == 30)
                core->slots[index].direction = core->slots[other].direction;
            core->slots[index].movement_step = core->clash_knockback_step;
            core->slots[index].state = ChickenFestivalSlot::MOVING;
        } else {
            core->slots[index].presentation.effect_active = 0;
            ResetChickenFestivalParticipantAction(core, index);
        }
        break;
    }
    ++core->slots[index].reaction_timer;
}

void ChickenFestivalMinigameCore::UpdateParticipantSlots()
{
    for (u32 index = 0; index < CHICKEN_PARTICIPANT_COUNT; ++index) {
        switch (slots[index].state) {
        case ChickenFestivalSlot::MOVING:
            slots[index].Move();
            break;
        case ChickenFestivalSlot::RESTING:
            UpdateChickenFestivalRestPose(&slots[index]);
            break;
        case ChickenFestivalSlot::RESTING_ALTERNATE:
            UpdateChickenFestivalAlternateRestPose(&slots[index]);
            break;
        case ChickenFestivalSlot::IDLE:
            UpdateChickenFestivalIdlePose(&slots[index]);
            break;
        case ChickenFestivalSlot::HIT:
            UpdateChickenFestivalHitPose(&slots[index]);
            break;
        case ChickenFestivalSlot::ATTACKING:
            UpdateChickenFestivalAttackOffset(&slots[index]);
            break;
        }
    }
}

extern "C" void UpdateChickenFestivalAiAction(ChickenFestivalMinigameCore * core, u8 index)
{
    u8 target = index + 1;
    if (target > 1)
        target -= 2;

    i32 direction = core->slots[index].direction;
    i32 affection_roll = (static_cast<u32>(rand()) & 0xFFFF) >> 8;
    if (core->slots[index].ai_turn_ticks > core->ai_turn_interval - 1) {
        core->slots[index].ai_turn_ticks = 0;
        if (affection_roll <= core->slots[index].affection) {
            i32 roll = RandomChickenFestivalChoice(100);
            switch (static_cast<i32>(core->GetRelativeTargetDirection(index, target))) {
            case CHICKEN_TARGET_AHEAD:
                if (roll >= 90 && roll <= 94)
                    // Give the facing pointer priority over the new direction in Thumb code.
                    THUMB_REGISTER_SCOPE(9, direction = core->slots[index].direction + 3);
                else if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case CHICKEN_TARGET_RIGHT:
                if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 2;
                else if (roll <= 89)
                    direction = core->slots[index].direction + 1;
                break;
            case CHICKEN_TARGET_BEHIND:
                if (roll >= 90 && roll <= 94)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                else
                    direction = core->slots[index].direction + 2;
                break;
            case CHICKEN_TARGET_LEFT:
                if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 2;
                else if (roll <= 89)
                    direction = core->slots[index].direction + 3;
                break;
            }
        } else {
            i32 roll = RandomChickenFestivalChoice(100);
            switch (static_cast<i32>(core->GetRelativeTargetDirection(index, target))) {
            case CHICKEN_TARGET_AHEAD:
                if (roll >= 75 && roll <= 79)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 80 && roll <= 89)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 90 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case CHICKEN_TARGET_RIGHT:
                if (roll >= 10 && roll <= 19)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 20 && roll <= 24)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 25 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case CHICKEN_TARGET_BEHIND:
                if (roll >= 5 && roll <= 79)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 80 && roll <= 89)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 90 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case CHICKEN_TARGET_LEFT:
                if (roll >= 10 && roll <= 19)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 20 && roll <= 94)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            }
        }
    }
    if (direction > ChickenFestivalSlot::DIRECTION_LEFT)
        direction -= 4;
    core->slots[index].direction = direction;

    if (core->slots[index].ai_action_ticks > 1) {
        // Reuse the reset value when a chicken faces its target without attacking.
        core->slots[index].ai_action_ticks = direction = 0;
        if (IsChickenFestivalTargetInCone(core, core->slots[index].position.x, core->slots[index].position.y,
                                          core->slots[index].direction, core->slots[target].position.x,
                                          core->slots[target].position.y, 16, 0x2000)) {
            if (core->slots[index].affection > 239
                && ((static_cast<u32>(rand()) & 0xFFFF) >> 9) > 120) {
                if (index == 0) {
                    if (core->slots[0].state <= ChickenFestivalSlot::MOVING) {
                        core->slots[0].allow_action_choice = 0;
                        core->slots[0].attack_frame = 0;
                        core->slots[0].attack_active = 1;
                        core->slots[0].state = ChickenFestivalSlot::ATTACKING;
                        core->chicken_audio.Start(AUDIO_SFX_CHICKEN_CLUCK);
                    }
                } else if (index == 1) {
                    if (core->slots[1].state <= ChickenFestivalSlot::MOVING) {
                        core->slots[1].allow_action_choice = 0;
                        core->slots[1].attack_frame = 0;
                        core->slots[1].attack_active = 1;
                        core->slots[1].state = ChickenFestivalSlot::ATTACKING;
                        core->chicken_audio.Start(AUDIO_SFX_CHICKEN_CLUCK);
                    }
                }
            } else
                core->slots[index].state = direction;
        } else {
            i32 boundary;
            // Keep the boundary result available for the idle-state write.
            do {
                boundary = core->slots[index].ring_boundary_result;
            } while (0);
            if (boundary == 0
                && (((static_cast<u32>(rand()) & 0xFFFF) >> 9) < core->slots[index].affection
                    || ((static_cast<u32>(rand()) & 0xFFFF) >> 9) <= 110))
                core->slots[index].state = boundary;
            else
                core->slots[index].state = ChickenFestivalSlot::MOVING;
        }
    }
    ++core->slots[index].ai_action_ticks;
    ++core->slots[index].ai_turn_ticks;
}

extern "C" void UpdateChickenFestivalIdleFacing(ChickenFestivalMinigameCore * core, u8 index)
{
    u8 target = index + 1;
    if (target > 1)
        target = 0;

    i32 direction = core->slots[index].direction;
    if (((static_cast<u32>(rand()) & 0xFFFF) >> 8) < core->slots[index].affection) {
        i32 choice = (static_cast<u32>(rand()) & 0xFFFF) >> 15;
        switch (core->GetRelativeTargetDirection(index, target)) {
        case CHICKEN_TARGET_AHEAD:
            direction = core->slots[index].direction;
            break;
        case CHICKEN_TARGET_AHEAD_RIGHT:
            if (choice <= 0)
                break;
        case CHICKEN_TARGET_RIGHT:
            direction = core->slots[index].direction + 1;
            break;
        case CHICKEN_TARGET_BEHIND_RIGHT:
            if (choice > 0) {
                direction = core->slots[index].direction + 1;
                break;
            }
        case CHICKEN_TARGET_BEHIND:
            direction = core->slots[index].direction + 2;
            break;
        case CHICKEN_TARGET_BEHIND_LEFT:
            if (choice <= 0) {
                direction = core->slots[index].direction + 2;
                break;
            }
        case CHICKEN_TARGET_LEFT:
            direction = core->slots[index].direction + 3;
            break;
        case CHICKEN_TARGET_AHEAD_LEFT:
            if (choice > 0)
                direction = core->slots[index].direction + 3;
            break;
        }
    }

    if (direction > ChickenFestivalSlot::DIRECTION_LEFT)
        direction -= 4;
    core->slots[index].direction = direction;
    core->slots[index].state = ChickenFestivalSlot::IDLE;
}

void ChickenFestivalMinigameCore::SetRandomRestFacing(u8 index)
{
    slots[index].state = ChickenFestivalSlot::RESTING;
    u32 choice = (static_cast<u32>(rand()) & 0xFFFF) >> 14;
    slots[index].direction = choice;
}

void ChickenFestivalMinigameCore::SetRandomAlternateRestFacing(u8 index)
{
    slots[index].state = ChickenFestivalSlot::RESTING_ALTERNATE;
    u32 choice = (static_cast<u32>(rand()) & 0xFFFF) >> 14;
    slots[index].direction = choice;
}

u8 ChickenFestivalMinigameCore::GetRelativeTargetDirection(u8 origin, u8 target) const
{
    u8 relative = 0;
    i32 dx = slots[target].position.x - slots[origin].position.x;
    i32 dy = slots[origin].position.y - slots[target].position.y;
    if ((dx > 0 && dy > 0 && dy > dx)
        || (dx < 0 && dy > 0 && dy > -dx)
        || (dy > 0 && dx == 0))
        relative = 4 - slots[origin].direction;
    else if (dx > 0 && ((dy > 0 && dx > dy)
        || (dy < 0 && dx > -dy) || dy == 0))
        relative = 5 - slots[origin].direction;
    else if ((dx > 0 && dy < 0 && dx < -dy)
        || (dx < 0 && dy < 0 && dx > dy)
        || (dy < 0 && dx == 0))
        relative = 6 - slots[origin].direction;
    else if (dx < 0 && ((dy < 0 && dx < dy)
        || (dy > 0 && dx < -dy) || dy == 0))
        relative = 7 - slots[origin].direction;
    else if (dx > 0 && dy > 0 && dx == dy)
        relative = 12 - slots[origin].direction;
    else if (dx > 0 && dy < 0 && dx == -dy)
        relative = 13 - slots[origin].direction;
    else if (dx < 0 && dy < 0 && dx == dy)
        relative = 14 - slots[origin].direction;
    else if (dx < 0 && dy > 0 && dx == -dy)
        relative = 15 - slots[origin].direction;
    u8 cardinal = relative - 4;
    if (cardinal <= 7)
        relative = cardinal;
    else if (relative > 11)
        relative -= 8;
    return relative;
}
extern "C" void SelectChickenFestivalParticipantAction(ChickenFestivalSlot * slot)
{
    u32 percentage_range = 100;
    u32 roll = (percentage_range * (static_cast<u32>(rand()) & 0xFFFF)) >> 16;
    u8 affection = slot->affection;
    if (slot->affection <= 80) {
        if (slot->won_last_attack) {
            if (roll < 30)
                slot->action_choice = ChickenFestivalSlot::ACTION_AI_MOVEMENT;
            else if (roll < 45)
                slot->action_choice = ChickenFestivalSlot::ACTION_REST;
            else if (roll < 60)
                slot->action_choice = ChickenFestivalSlot::ACTION_ALTERNATE_REST;
            else
                slot->action_choice = ChickenFestivalSlot::ACTION_IDLE;
        } else {
            if (roll < 35)
                slot->action_choice = ChickenFestivalSlot::ACTION_AI_MOVEMENT;
            else if (roll < 55)
                slot->action_choice = ChickenFestivalSlot::ACTION_REST;
            else if (roll < 75)
                slot->action_choice = ChickenFestivalSlot::ACTION_ALTERNATE_REST;
            else
                slot->action_choice = ChickenFestivalSlot::ACTION_IDLE;
        }
    } else if (static_cast<u8>(affection - 81) <= 159) {
        if (slot->won_last_attack) {
            if (roll < 35)
                slot->action_choice = ChickenFestivalSlot::ACTION_AI_MOVEMENT;
            else if (roll < 45)
                slot->action_choice = ChickenFestivalSlot::ACTION_REST;
            else if (roll < 55)
                slot->action_choice = ChickenFestivalSlot::ACTION_ALTERNATE_REST;
            else
                slot->action_choice = ChickenFestivalSlot::ACTION_IDLE;
        } else {
            if (roll < 40)
                slot->action_choice = ChickenFestivalSlot::ACTION_AI_MOVEMENT;
            else if (roll < 55)
                slot->action_choice = ChickenFestivalSlot::ACTION_REST;
            else if (roll < 70)
                slot->action_choice = ChickenFestivalSlot::ACTION_ALTERNATE_REST;
            else
                slot->action_choice = ChickenFestivalSlot::ACTION_IDLE;
        }
    } else if (slot->affection > 240) {
        if (slot->won_last_attack) {
            if (roll < 40)
                slot->action_choice = ChickenFestivalSlot::ACTION_AI_MOVEMENT;
            else if (roll < 45)
                slot->action_choice = ChickenFestivalSlot::ACTION_REST;
            else if (roll < 50)
                slot->action_choice = ChickenFestivalSlot::ACTION_ALTERNATE_REST;
            else
                slot->action_choice = ChickenFestivalSlot::ACTION_IDLE;
        } else {
            if (roll < 45)
                slot->action_choice = ChickenFestivalSlot::ACTION_AI_MOVEMENT;
            else if (roll < 55)
                slot->action_choice = ChickenFestivalSlot::ACTION_REST;
            else if (roll < 65)
                slot->action_choice = ChickenFestivalSlot::ACTION_ALTERNATE_REST;
            else
                slot->action_choice = ChickenFestivalSlot::ACTION_IDLE;
        }
    }
}

void ChickenFestivalSlot::Move()
{
    if (direction == DIRECTION_UP)
        position.y -= movement_step;
    else if (direction == DIRECTION_RIGHT)
        position.x += movement_step;
    else if (direction == DIRECTION_DOWN)
        position.y += movement_step;
    else if (direction == DIRECTION_LEFT)
        position.x -= movement_step;
}

// The participant pose hooks have no per-frame work. The JP
// object keeps them as bare returns; the dispatch already holds the receiver
// in r0, so an unused parameter reproduces the same entry.
extern "C" void UpdateChickenFestivalRestPose(void * self)
{
}

extern "C" void UpdateChickenFestivalAlternateRestPose(void * self)
{
}

extern "C" void UpdateChickenFestivalIdlePose(void * self)
{
}

extern "C" void UpdateChickenFestivalHitPose(void * self)
{
}

extern "C" void UpdateChickenFestivalAttackOffset(ChickenFestivalSlot * slot)
{
    if (slot->attack_frame == 0 || slot->attack_frame == 1)
        slot->sprite_y_q8 = slot->position.y;
    else if (slot->attack_frame == 2)
        slot->sprite_y_q8 = slot->position.y;
    else if (slot->attack_frame == 9)
        slot->sprite_y_q8 = slot->position.y - 0x350;
    else if (slot->attack_frame == 19)
        slot->sprite_y_q8 = slot->position.y - 0x600;
    else if (slot->attack_frame == 29)
        slot->sprite_y_q8 = slot->position.y - 0x800;
    else if (slot->attack_frame == 39)
        slot->sprite_y_q8 = slot->position.y - 0x600;
    else if (slot->attack_frame == 49)
        slot->sprite_y_q8 = slot->position.y - 0x350;
    else if (slot->attack_frame == 57)
        slot->sprite_y_q8 = slot->position.y;
    else if (slot->attack_frame > 57)
        slot->sprite_y_q8 = slot->position.y;
}

extern "C" void UpdateChickenFestivalCheerTimers(ChickenFestivalMinigameCore * self)
{
    for (i32 i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i)
    {
        if (self->slots[i].cheer_timer_active == 0)
            continue;

        self->contestant_frames[i] = CHICKEN_CONTESTANT_CHEER;

        if (++self->slots[i].cheer_timer > CHICKEN_CHEER_FRAMES)
        {
            self->contestant_frames[i] = CHICKEN_CONTESTANT_WATCH;
            self->slots[i].cheer_timer_active = 0;
            self->slots[i].cheer_timer = 0;
        }
    }
}

extern "C" i32 UpdateChickenFestivalDialogue(ChickenFestivalMinigameCore * core, i32 timer)
{
    char const * const round_one = gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart;
    char const * const semifinals = gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart;
    char const * const finals = gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart;
    char const * const start = gText_HarvestSpriteMiniGame_ChickenFestival_Start;

    i32 previous_state = core->ui_state->GetState();
    UiStateOwner * window = core->ui_state.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->dialogue_audio;
    switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music))
    {
    case UI_WINDOW_HIDDEN:
        if (core->introduction_finished)
            core->phase = ChickenFestivalMinigameCore::ROUND_ACTIVE;
        else
        {
            if (core->instruction_page == CHICKEN_INSTRUCTION_ENCOURAGEMENT && core->demonstration_frame <= 179)
                break;
            OpenUiWindow(core->ui_state.Get());
        }
        break;
    case UI_WINDOW_READY:
        switch (previous_state)
        {
        default:
            CloseUiWindow(core->ui_state.Get());
            break;
        case UI_WINDOW_OPENING:
            if (core->instruction_page == CHICKEN_INSTRUCTION_RING_EDGE && core->slots[0].ring_boundary_result > 0)
                core->ui_state->DisableResume();
            if (core->instruction_page == CHICKEN_INSTRUCTION_LEAVING_RING && core->slots[0].ring_boundary_result == 0)
                core->ui_state->DisableResume();
            ShowChickenFestivalInstruction(core, core->instruction_page);
            break;
        case UI_WINDOW_PRINTING:
        case UI_WINDOW_WAITING:
            ++core->instruction_page;
            if (core->instruction_page == CHICKEN_INSTRUCTION_CONFIRMATION)
                SetUiWindowPromptChoices(core->ui_state.Get(),
                    gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandQuestion,
                    gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandYes,
#if defined(REGION_JP) && !defined(UNIFY_REGIONS)
                    gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes,
#elif defined(UNIFY_REGIONS) || defined(REGION_US)
                    gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandAgain,
#endif
                    nullptr, nullptr, nullptr);
            break;
        case UI_WINDOW_CHOICES:
            switch (core->ui_state->GetChoiceResult())
            {
            case CHOICE_OPTION_1:
                switch (core->round_index)
                {
                case CHICKEN_ROUND_FIRST:
                    SetUiWindowText(core->ui_state.Get(), round_one);
                    break;
                case CHICKEN_ROUND_SEMIFINAL:
                    SetUiWindowText(core->ui_state.Get(), semifinals);
                    break;
                case CHICKEN_ROUND_FINAL:
                    SetUiWindowText(core->ui_state.Get(), finals);
                    break;
                }
                core->ui_state->DisableResume();
                timer = 0;
                break;
            case CHOICE_OPTION_2:
                core->instruction_page = CHICKEN_INSTRUCTION_INTRODUCTION;
                core->show_instructions = 1;
                break;
            }
            break;
        }
        // Continue the inter-round timing even when no instruction changed.
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
        if (timer <= 119)
            ++timer;
        if (timer == 120)
        {
            core->referee_frame = CHICKEN_REFEREE_SIGNAL;
            timer = 122;
            core->ui_state->EnableResume();
            SetUiWindowText(core->ui_state.Get(), start);
            core->ui_state->DisableResume();
        }
        if (static_cast<u32>(timer - 122) <= 89)
            ++timer;
        if (timer == 212)
        {
            core->referee_frame = CHICKEN_REFEREE_IDLE;
            timer = 121;
            core->ui_state->EnableResume();
            CloseUiWindow(core->ui_state.Get());
            core->show_instructions = 0;
            core->introduction_finished = 1;
        }
        break;
    }
    UpdateChickenFestivalInstructionDemo(core);
    return timer;
}

void ShowChickenFestivalInstruction(ChickenFestivalMinigameCore * core, u32 instruction)
{
    switch (instruction) {
    case CHICKEN_INSTRUCTION_INTRODUCTION:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_Introduction);
        break;
    case CHICKEN_INSTRUCTION_RULES:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_Rules);
        break;
    case CHICKEN_INSTRUCTION_ENCOURAGEMENT:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_Encouragement);
        break;
    case CHICKEN_INSTRUCTION_RING_EDGE:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_CautionAtRingEdge);
        break;
    case CHICKEN_INSTRUCTION_LEAVING_RING:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_CautionLeavingRing);
        break;
    }
}

extern "C" void ToggleChickenFestivalPauseOnStart(ChickenFestivalMinigameCore * self)
{
    if ((GetHardwarePressedKeys(
            &self->state) & 8) == 0)
    {
        return;
    }

    self->attention_audio.Start(AUDIO_SFX_ATTENTION_CHIME);

    if (self->paused != 0)
    {
        self->paused = 0;

        self->participant_handles[0]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
        self->participant_handles[1]->SetPlaybackStep(ANIMATION_STEP_NORMAL);

        self->contestant_handles[0]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
        self->contestant_handles[1]->SetPlaybackStep(ANIMATION_STEP_NORMAL);

        self->effect_handles[0]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
        self->effect_handles[1]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
    }
    else
    {
        self->participant_handles[0]->SetPlaybackStep(0);
        self->participant_handles[1]->SetPlaybackStep(0);

        self->contestant_handles[0]->SetPlaybackStep(0);
        self->contestant_handles[1]->SetPlaybackStep(0);

        self->effect_handles[0]->SetPlaybackStep(0);
        self->effect_handles[1]->SetPlaybackStep(0);

        self->paused = 1;
    }
}

extern "C" void UpdateChickenFestivalRoundInput(ChickenFestivalMinigameCore * self)
{
    u32 const keys = GetHardwareRepeatedKeys(&self->state);

    if (self->slots[0].allow_action_choice == 1 && (keys & 1) != 0)
    {
        self->slots[0].cheer_timer_active = 1;

        if (self->slots[0].state <= ChickenFestivalSlot::MOVING)
        {
            self->slots[0].allow_action_choice = 0;
            self->slots[0].attack_frame = 0;
            self->slots[0].attack_active = 1;
            self->slots[0].state = ChickenFestivalSlot::ATTACKING;

            self->chicken_audio.Start(AUDIO_SFX_CHICKEN_CLUCK);
        }
    }

    if (self->slots[1].allow_action_choice == 1)
    {
        self->opponent_response_ticks++;

        if (self->opponent_response_ticks > self->opponent_response_interval - 1)
        {
            self->opponent_response_ticks = 0;

            UpdateChickenFestivalOpponentResponse(self);
        }
    }
}

extern "C" void CheckChickenFestivalRoundWinner(ChickenFestivalMinigameCore * self)
{
    if (self->slots[0].ring_boundary_result < 0)
    {
        if ((self->slots[0].position.y >> 8) <= 0x47)
        {
            self->slots[0].sprite_priority = 2;
        }

        self->slots[0].position.y += 0x300;

        self->phase = ChickenFestivalMinigameCore::ROUND_RESULT;
        self->contestant_frames[0] = CHICKEN_CONTESTANT_IDLE;
        self->contestant_frames[1] = CHICKEN_CONTESTANT_WIN;
        self->referee_frame = CHICKEN_REFEREE_SIGNAL;
    }
    else if (self->slots[1].ring_boundary_result < 0)
    {
        if ((self->slots[0].position.y >> 8) <= 0x47)
        {
            self->slots[1].sprite_priority = 2;
        }

        self->slots[1].position.y += 0x300;

        self->phase = ChickenFestivalMinigameCore::ROUND_RESULT;
        self->contestant_frames[1] = CHICKEN_CONTESTANT_WATCH;
        self->contestant_frames[0] = CHICKEN_CONTESTANT_WIN;
        self->referee_frame = CHICKEN_REFEREE_SIGNAL;
    }
}

extern "C" void DrawChickenFestivalCachedArenaSprites(ChickenFestivalMinigameCore * core,
                                                      u32 first_tile)
{
    // Binding the tile offsets and transfer sizes by reference preserves the Thumb spill order.
    DmaTransferDescriptor transfer;
    for (u32 i = 0; i < CHICKEN_SPECTATOR_COUNT; ++i) {
        u32 const & tile = i * CHICKEN_DECORATION_TILES + first_tile;
        core->spectator_parameters[i]->tile_offset = tile;
    }

    u32 second = 0;
    u32 referee_tile = first_tile + CHICKEN_REFEREE_TILE_OFFSET;
    for (; second < CHICKEN_PARTICIPANT_COUNT; ++second) {
        u32 const & tile = second * CHICKEN_DECORATION_TILES + first_tile + CHICKEN_CONTESTANT_TILE_OFFSET;
        core->contestant_parameters[second]->tile_offset = tile;
    }
    core->referee_parameters->tile_offset = referee_tile;

    for (u32 i = 0; i < CHICKEN_SPECTATOR_COUNT; ++i) {
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            // Form the group stride before adding the tile field, then release the scratch address.
            u32 const & stride = i * sizeof(core->spectator_groups[0]);
            uptr entry = stride + reinterpret_cast<uptr>(core);
            IndexedResourceTileUnit const * tiles =
                reinterpret_cast<IndexedResourceTileRange *>(
                    entry + offsetof(ChickenFestivalMinigameCore, spectator_groups[0].tiles))
                    ->data;
            entry = 0;
            u32 const & tile = i * CHICKEN_DECORATION_TILES + first_tile;
            u32 const & bytes = core->spectator_groups[i].tiles.GetByteCount();
            TransferChickenGraphics(queue, transfer, tiles, tile, OBJ_VRAM_TILES, bytes);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->spectator_groups[i].sprites.Data(),
            core->spectator_groups[i].sprites.Count(), core->spectator_parameters[i].Get());
    }

    for (u32 i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileUnit const * tiles = core->contestant_groups[i].tiles.GetData();
            u32 const & bytes = core->contestant_groups[i].tiles.GetByteCount();
            // Scale the second row's tile index before adding the VRAM base.
            uptr destination = i * CHICKEN_DECORATION_TILES + first_tile;
            destination = (destination + CHICKEN_CONTESTANT_TILE_OFFSET) * TILE_SIZE_4BPP + OBJ_VRAM0;
            transfer.SetCopy(tiles, reinterpret_cast<void *>(destination), bytes);
            queue->Append<true>(transfer);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->contestant_groups[i].sprites.Data(),
            core->contestant_groups[i].sprites.Count(), core->contestant_parameters[i].Get());
    }

    TransferChickenGraphics(
        GetHardwareDmaQueue(&core->state), transfer, core->referee_group.tiles.GetData(), first_tile,
        OBJ_VRAM_TILES + CHICKEN_REFEREE_TILE_OFFSET, core->referee_group.tiles.GetByteCount());
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    DrawIndexedResourceSprites(buffer, core->referee_group.sprites.Data(),
        core->referee_group.sprites.Count(), core->referee_parameters.Get());
}

// Prepare palette DMA separately so the descriptor address is recomputed at the call site.
extern "C" void LoadChickenFestivalArenaSprites(ChickenFestivalMinigameCore * core, u32 first_tile)
{
    // Reuse the index across setup and uploads to preserve the original loop strides.
    i32 i;
    ChickenFestivalDecorationPosition positions[CHICKEN_DECORATION_COUNT];
    memcpy(positions, gChickenFestivalArenaDecorationPositions, sizeof(positions));

    for (i = 0; i < CHICKEN_SPECTATOR_COUNT; ++i) {
        core->spectator_handles[i] = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->spectator_parameters[i] = new IndexedResourceSpriteParameters;
        IndexedResourceHandle * handle = core->spectator_handles[i].Get();
        ResolveIndexedResourceHandle(handle, core->GetSpriteAnimationIndex(CHICKEN_SPRITE_SPECTATOR, i, 0));
        core->spectator_parameters[i]->tile_offset = i * CHICKEN_DECORATION_TILES + first_tile;
        core->spectator_parameters[i]->palette_offset = core->arena_palettes[i].GetIndex();
        core->spectator_parameters[i]->priority = 1;
        core->spectator_parameters[i]->mosaic = 1;
        core->spectator_parameters[i]->x = positions[i].x;
        core->spectator_parameters[i]->y = positions[i].y;
    }

    for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        core->contestant_handles[i] = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->contestant_parameters[i] = new IndexedResourceSpriteParameters;
        IndexedResourceHandle * handle = core->contestant_handles[i].Get();
        ResolveIndexedResourceHandle(handle,
                                     core->GetSpriteAnimationIndex(CHICKEN_SPRITE_CONTESTANT, i, core->contestant_frames[i]));
        core->contestant_parameters[i]->tile_offset =
            first_tile + CHICKEN_CONTESTANT_TILE_OFFSET + i * CHICKEN_DECORATION_TILES;
        core->contestant_parameters[i]->palette_offset = core->arena_palettes[CHICKEN_FIRST_CONTESTANT + i].GetIndex();
        core->contestant_parameters[i]->priority = 1;
        u8 & mosaic = core->contestant_parameters[i]->mosaic;
        mosaic = 1;
        core->contestant_parameters[i]->x = positions[CHICKEN_FIRST_CONTESTANT + i].x;
        core->contestant_parameters[i]->y = positions[CHICKEN_FIRST_CONTESTANT + i].y;
    }

    {
        core->referee_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->referee_parameters = new IndexedResourceSpriteParameters;
        IndexedResourceHandle * handle = core->referee_handle.Get();
        ResolveIndexedResourceHandle(handle,
                                     core->GetSpriteAnimationIndex(CHICKEN_SPRITE_REFEREE, 0, core->referee_frame));
        core->referee_parameters->tile_offset = first_tile + CHICKEN_REFEREE_TILE_OFFSET;
        core->referee_parameters->palette_offset = core->arena_palettes[CHICKEN_REFEREE].GetIndex();
        core->referee_parameters->priority = 1;
        core->referee_parameters->mosaic = 1;
        core->referee_parameters->x = positions[CHICKEN_REFEREE].x;
        core->referee_parameters->y = positions[CHICKEN_REFEREE].y;
    }

    for (i = 0; i < CHICKEN_SPECTATOR_COUNT; ++i) {
        core->spectator_groups[i] = core->spectator_handles[i]->GetGroupData();
        DmaTransferDescriptor transfer;
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileUnit const * tiles = core->spectator_groups[i].tiles.GetData();
            u32 bytes = core->spectator_groups[i].tiles.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, transfer, tiles,
                i * CHICKEN_DECORATION_TILES + first_tile, OBJ_VRAM_TILES, bytes);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            // Form the group stride before the palette offset and end the address lifetime here.
            u32 stride = i * sizeof(core->spectator_groups[0]);
            uptr entry = stride + reinterpret_cast<uptr>(core);
            IndexedResourcePaletteBank const * palette =
                reinterpret_cast<IndexedResourcePaletteRange *>(
                    entry + offsetof(ChickenFestivalMinigameCore, spectator_groups[0].palettes))
                    ->data;
            entry = 0;
            u32 bank = core->arena_palettes[i].GetIndex();
            u32 bytes = core->spectator_groups[i].palettes.GetByteCount();
            TransferChickenGraphics(queue, transfer, palette, bank, OBJ_PLTT_BANKS, bytes);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->spectator_groups[i].sprites.Data(),
            core->spectator_groups[i].sprites.Count(), core->spectator_parameters[i].Get());
    }

    for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        core->contestant_groups[i] = core->contestant_handles[i]->GetGroupData();
        DmaTransferDescriptor transfer;
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileUnit const * tiles = core->contestant_groups[i].tiles.GetData();
            u32 bytes = core->contestant_groups[i].tiles.GetByteCount();
            HardwareDmaQueue * pending = queue;
            // Scale the second row's tile index before adding the VRAM base.
            uptr destination = i * CHICKEN_DECORATION_TILES + first_tile;
            destination = (destination + CHICKEN_CONTESTANT_TILE_OFFSET) * TILE_SIZE_4BPP + OBJ_VRAM0;
            transfer.SetCopy(tiles, reinterpret_cast<void *>(destination), bytes);
            DmaTransferDescriptor * element = &transfer;
            pending->Append<true>(*element);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourcePaletteBank const * palette = core->contestant_groups[i].palettes.GetData();
            u32 bank = core->arena_palettes[CHICKEN_FIRST_CONTESTANT + i].GetIndex();
            u32 bytes = core->contestant_groups[i].palettes.GetByteCount();
            TransferChickenGraphics(queue, transfer, palette, bank, OBJ_PLTT_BANKS, bytes);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->contestant_groups[i].sprites.Data(),
            core->contestant_groups[i].sprites.Count(), core->contestant_parameters[i].Get());
    }

    {
        DmaTransferDescriptor transfer;
        switch (core->player_entrant.outfit_color) {
        case OUTFIT_COLOR_BLUE:
            TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                gPlayerOutfitBluePalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
            break;
        case OUTFIT_COLOR_PINK:
            TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                gPlayerOutfitPinkPalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
            break;
        case OUTFIT_COLOR_GREEN:
            TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                gPlayerOutfitGreenPalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
            break;
        case OUTFIT_COLOR_ORANGE:
            TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                gPlayerOutfitOrangePalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
            break;
        case OUTFIT_COLOR_WHITE:
            TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                gPlayerOutfitWhitePalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
            break;
        case OUTFIT_COLOR_RED:
            TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                gPlayerOutfitRedPalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
            break;
        }
    }

    {
        core->referee_group = core->referee_handle->GetGroupData();
        DmaTransferDescriptor transfer;
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileUnit const * tiles = core->referee_group.tiles.GetData();
            u32 bytes = core->referee_group.tiles.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, transfer, tiles,
                first_tile, OBJ_VRAM_TILES + CHICKEN_REFEREE_TILE_OFFSET, bytes);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourcePaletteBank const * palette = core->referee_group.palettes.data;
            u32 bank = core->arena_palettes[CHICKEN_REFEREE].GetIndex();
            u32 bytes = core->referee_group.palettes.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, transfer, palette, bank, OBJ_PLTT_BANKS, bytes);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->referee_group.sprites.Data(),
            core->referee_group.sprites.Count(), core->referee_parameters.Get());
    }
}

u16 ChickenFestivalMinigameCore::GetSpriteAnimationIndex(i32 kind, u32 index, u32 frame) const
{
    u16 animation = 0;
    switch (kind) {
    case CHICKEN_SPRITE_SPECTATOR:
        animation = gChickenFestivalSpectatorAnimations[index];
        break;
    case CHICKEN_SPRITE_CONTESTANT:
        if (index != 0)
            index += round_index;
        animation = gChickenFestivalContestantAnimations[index][frame];
        break;
    case CHICKEN_SPRITE_REFEREE:
        animation = gChickenFestivalRefereeAnimations[frame];
        break;
    }
    return animation;
}

extern "C" void DrawChickenFestivalArenaSprites(ChickenFestivalMinigameCore * core, u32 first_tile)
{

    i32 i;
    // Both rows reuse the counter and each DMA upload retains its queue through setup.
    for (i = 0; i < CHICKEN_SPECTATOR_COUNT; ++i) {
        if (UpdateIndexedResourceHandle(core->spectator_handles[i].Get()).flags.group_changed) {
            core->spectator_groups[i] = core->spectator_handles[i]->GetGroupData();
            DmaTransferDescriptor transfer;
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                IndexedResourceTileUnit const * tiles = core->spectator_groups[i].tiles.GetData();
                u32 bytes = core->spectator_groups[i].tiles.GetByteCount();
                HardwareDmaQueue * pending = queue;
                // Keep the induction variable in tiles through the destination lookup.
                u32 tile = i * CHICKEN_DECORATION_TILES + first_tile + (static_cast<u16>(i) >> 16);
                TransferChickenGraphics(pending, transfer, tiles, tile, OBJ_VRAM_TILES, bytes);
            }
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                IndexedResourcePaletteBank const * palette = core->spectator_groups[i].palettes.GetData();
                u32 bank = core->arena_palettes[i].GetIndex();
                u32 bytes = core->spectator_groups[i].palettes.GetByteCount();
                TransferChickenGraphics(queue, transfer, palette, bank, OBJ_PLTT_BANKS, bytes);
            }
        }

        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->spectator_groups[i].sprites.Data(),
            core->spectator_groups[i].sprites.Count(), core->spectator_parameters[i].Get());
    }

    for (i = 0; i < CHICKEN_PARTICIPANT_COUNT; ++i) {
        if (core->cached_contestant_frames[i] != core->contestant_frames[i]) {
            ResolveIndexedResourceHandle(
                core->contestant_handles[i].Get(),
                core->GetSpriteAnimationIndex(CHICKEN_SPRITE_CONTESTANT, i, core->contestant_frames[i]));
            core->cached_contestant_frames[i] = core->contestant_frames[i];
        }

        if (UpdateIndexedResourceHandle(core->contestant_handles[i].Get()).flags.group_changed) {
            core->contestant_groups[i] = core->contestant_handles[i]->GetGroupData();
            DmaTransferDescriptor transfer;
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                IndexedResourceTileUnit const * tiles = core->contestant_groups[i].tiles.GetData();
                u32 bytes = core->contestant_groups[i].tiles.GetByteCount();
                HardwareDmaQueue * pending = queue;
                // Scale the second row's index before forming the DMA destination.
                uptr destination = i * CHICKEN_DECORATION_TILES + first_tile;
                destination = (destination + CHICKEN_CONTESTANT_TILE_OFFSET) * TILE_SIZE_4BPP + OBJ_VRAM0;
                transfer.SetCopy(tiles, reinterpret_cast<void *>(destination), bytes);
                pending->Append<true>(transfer);
            }
            if (i == 0) {
                switch (core->player_entrant.outfit_color) {
                case OUTFIT_COLOR_BLUE:
                    TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                        gPlayerOutfitBluePalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                        OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
                    break;
                case OUTFIT_COLOR_PINK:
                    TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                        gPlayerOutfitPinkPalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                        OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
                    break;
                case OUTFIT_COLOR_GREEN:
                    TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                        gPlayerOutfitGreenPalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                        OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
                    break;
                case OUTFIT_COLOR_ORANGE:
                    TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                        gPlayerOutfitOrangePalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                        OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
                    break;
                case OUTFIT_COLOR_WHITE:
                    TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                        gPlayerOutfitWhitePalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                        OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
                    break;
                case OUTFIT_COLOR_RED:
                    TransferChickenGraphics(GetHardwareDmaQueue(&core->state), transfer,
                        gPlayerOutfitRedPalette, core->arena_palettes[CHICKEN_FIRST_CONTESTANT].GetIndex(),
                        OBJ_PLTT_BANKS, core->contestant_groups[0].palettes.GetByteCount());
                    break;
                }
            } else {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                IndexedResourcePaletteBank const * palette = core->contestant_groups[i].palettes.GetData();
                u32 bank = core->arena_palettes[CHICKEN_FIRST_CONTESTANT + i].GetIndex();
                u32 bytes = core->contestant_groups[i].palettes.GetByteCount();
                HardwareDmaQueue * pending = queue;
                TransferChickenGraphics(pending, transfer, palette, bank, OBJ_PLTT_BANKS, bytes);
            }
        }

        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->contestant_groups[i].sprites.Data(),
            core->contestant_groups[i].sprites.Count(), core->contestant_parameters[i].Get());
    }

    if (core->cached_referee_frame != core->referee_frame) {
        ResolveIndexedResourceHandle(core->referee_handle.Get(),
                                     core->GetSpriteAnimationIndex(CHICKEN_SPRITE_REFEREE, 0, core->referee_frame));
        core->cached_referee_frame = core->referee_frame;
    }

    if (UpdateIndexedResourceHandle(core->referee_handle.Get()).flags.group_changed) {
        core->referee_group = core->referee_handle->GetGroupData();
        DmaTransferDescriptor transfer;
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileUnit const * tiles = core->referee_group.tiles.data;
            u32 bytes = core->referee_group.tiles.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, transfer, tiles,
                first_tile + CHICKEN_REFEREE_TILE_OFFSET, OBJ_VRAM_TILES, bytes);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourcePaletteBank const * palette = core->referee_group.palettes.data;
            u32 bank = core->arena_palettes[CHICKEN_REFEREE].GetIndex();
            u32 bytes = core->referee_group.palettes.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, transfer, palette, bank, OBJ_PLTT_BANKS, bytes);
        }
    }

    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    DrawIndexedResourceSprites(buffer, core->referee_group.sprites.Data(),
        core->referee_group.sprites.Count(), core->referee_parameters.Get());
}

extern "C" char * CopyChickenFestivalNamePart(ChickenFestivalMinigameCore * self, i32 pair_count,
    i32 pair_offset, char const * name)
{
    for (i32 i = 0; i < pair_count * 2; i++)
    {
        self->name_part[i] = name[pair_offset * 2 + i];
    }

    return self->name_part;
}

extern "C" void InitializeChickenFestivalRoundOverlaySprites(ChickenFestivalMinigameCore * core,
                                                             ObjPaletteCollectionEntry palette)
{
    ObjTileCollectionEntry participant_tiles;
    ObjTileCollectionEntry decoration_tiles;
    participant_tiles.Reset(2);
    decoration_tiles.Reset(3);

    ChickenFestivalDecorationPosition positions[CHICKEN_DECORATION_COUNT];
    memcpy(positions, gChickenFestivalResultDecorationPositions, sizeof(positions));

    core->participant_shadow_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->default_shadow_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    ResolveIndexedResourceHandle(core->participant_shadow_handle.Get(), ANIMATION_SHADOW_SMALL_ANIMAL);
    ResolveIndexedResourceHandle(core->default_shadow_handle.Get(), ANIMATION_SHADOW_DEFAULT);

    core->participant_shadow_group = core->participant_shadow_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * data = core->participant_shadow_group.tiles.data;
        u32 index = participant_tiles.GetTileIndex();
        u32 bytes = core->participant_shadow_group.tiles.GetByteCount();

        DmaTransferDescriptor transfer;
        TransferChickenGraphics(queue, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * data = core->participant_shadow_group.palettes.data;
        u32 index = palette.GetIndex();
        u32 bytes = core->participant_shadow_group.palettes.GetByteCount();

        // Retain the queue through descriptor setup in the last two transfers.
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_PLTT_BANKS, bytes);
    }

    core->default_shadow_group = core->default_shadow_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * data = core->default_shadow_group.tiles.data;
        u32 index = decoration_tiles.GetTileIndex();
        u32 bytes = core->default_shadow_group.tiles.GetByteCount();

        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    // The first eight entries are fixed. Keep the participant cursor as an integer
    // until the last two entries reach the actual slots.
    u32 i = 0;
    SmartPtr<IndexedResourceSpriteParameters> * current = core->shadow_parameters;
    uptr position_address = reinterpret_cast<uptr>(&core->slots[0].position) - 8 * sizeof(ChickenFestivalSlot);
    u32 offset = 0;
    for (; i < CHICKEN_SHADOW_COUNT; ++i) {
        IndexedResourceSpriteParameters * parameters = new IndexedResourceSpriteParameters;
        *current = parameters;
        if (i < CHICKEN_DECORATION_COUNT) {
            parameters->x = positions[i].x;
            parameters->y = positions[i].y;
            parameters->tile_offset = decoration_tiles.GetTileIndex();
            current->Get()->palette_offset = palette.GetIndex();
            current->Get()->priority = 2;
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
            HardwareSpriteOamRecord const * sprites = core->default_shadow_group.sprites.Data();
            u32 count = 0;
            // Compute the owner stride before the member offset, independently of the write cursor.
            uptr base = offset + reinterpret_cast<uptr>(core);
            if (sprites != nullptr)
                count = core->default_shadow_group.sprites.Count();
            SmartPtr<IndexedResourceSpriteParameters> * owner =
                reinterpret_cast<SmartPtr<IndexedResourceSpriteParameters> *>(
                    base + offsetof(ChickenFestivalMinigameCore, shadow_parameters));
            DrawIndexedResourceSprites(buffer, sprites, count, owner->Get());
        } else {
            ChickenFestivalSlot const & slot = *reinterpret_cast<ChickenFestivalSlot const *>(
                position_address - offsetof(ChickenFestivalSlot, position));
            ChickenFestivalPosition const & point = slot.position;
            parameters->x = point.x >> 8;
            parameters->y = point.y >> 8;
            parameters->tile_offset = participant_tiles.GetTileIndex();
            current->Get()->palette_offset = palette.GetIndex();
            current->Get()->x = point.x >> 8;
            current->Get()->y = point.y >> 8;
            current->Get()->priority = slot.sprite_priority;
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
            HardwareSpriteOamRecord const * sprites = core->participant_shadow_group.sprites.Data();
            u32 count = 0;
            uptr base = offset + reinterpret_cast<uptr>(core);
            if (sprites != nullptr)
                count = core->participant_shadow_group.sprites.Count();
            SmartPtr<IndexedResourceSpriteParameters> * owner =
                reinterpret_cast<SmartPtr<IndexedResourceSpriteParameters> *>(
                    base + offsetof(ChickenFestivalMinigameCore, shadow_parameters));
            DrawIndexedResourceSprites(buffer, sprites, count, owner->Get());
        }

        current->Get()->mosaic = 1;
        ++current;
        position_address += sizeof(ChickenFestivalSlot);
        offset += sizeof(*current);
    }
}

ChickenFestivalMinigameScene::ChickenFestivalMinigameScene(ChickenFestivalEntrant const & entrant)
    : core(new ChickenFestivalMinigameCore(entrant))
{
}

ChickenFestivalMinigameScene::~ChickenFestivalMinigameScene()
{
    delete core;
}

bool ChickenFestivalMinigameScene::HasWon() const
{
    return core->HasWon();
}

SceneTransitionOwner ChickenFestivalMinigameScene::Run()
{
    return core->Run();
}

#include FOMT_TEXT_INCLUDE(scene_chicken_festival_1.cc)

// The native Chicken Festival code selects a row with a twelve-byte stride,
// then adds one of these four byte offsets to the selected u16 value.  JP
// places the table at a two-byte (rather than four-byte) boundary.
u16 const gChickenFestivalParticipantAnimations[4][6] ALIGN(2) = {
    {
        ANIMATION_CHICKEN_IDLE,
        ANIMATION_CHICKEN_WALK,
        ANIMATION_CHICKEN_WAITING,
        ANIMATION_CHICKEN_RETREAT,
        ANIMATION_CHICKEN_REST,
        ANIMATION_CHICKEN_HUNGRY,
    },
    {
        ANIMATION_CHICKEN_FIRST_ROUND_IDLE,
        ANIMATION_CHICKEN_FIRST_ROUND_WALK,
        ANIMATION_CHICKEN_FIRST_ROUND_WAITING,
        ANIMATION_CHICKEN_FIRST_ROUND_RETREAT,
        ANIMATION_CHICKEN_FIRST_ROUND_REST,
        ANIMATION_CHICKEN_FIRST_ROUND_ATTACK,
    },
    {
        ANIMATION_CHICKEN_SEMIFINAL_ROUND_IDLE,
        ANIMATION_CHICKEN_SEMIFINAL_ROUND_WALK,
        ANIMATION_CHICKEN_SEMIFINAL_ROUND_WAITING,
        ANIMATION_CHICKEN_SEMIFINAL_ROUND_RETREAT,
        ANIMATION_CHICKEN_SEMIFINAL_ROUND_REST,
        ANIMATION_CHICKEN_SEMIFINAL_ROUND_ATTACK,
    },
    {
        ANIMATION_CHICKEN_FINAL_ROUND_IDLE,
        ANIMATION_CHICKEN_FINAL_ROUND_WALK,
        ANIMATION_CHICKEN_FINAL_ROUND_WAITING,
        ANIMATION_CHICKEN_FINAL_ROUND_RETREAT,
        ANIMATION_CHICKEN_FINAL_ROUND_REST,
        ANIMATION_CHICKEN_FINAL_ROUND_ATTACK,
    },
};

u8 const gChickenFestivalDirectionOffsets[4] = {
    1, 3, 0, 2,
};

#include FOMT_TEXT_INCLUDE(scene_chicken_festival_2.cc)

ChickenFestivalDecorationPosition const gChickenFestivalArenaDecorationPositions[CHICKEN_DECORATION_COUNT] = {
    {  75,  40 },
    { 200, 114 },
    { 205,  48 },
    {  90, 146 },
    {  36, 125 },
    { 120,  22 },
    { 120, 142 },
    {  58,  80 },
};

u16 const gChickenFestivalSpectatorAnimations[CHICKEN_SPECTATOR_COUNT] ALIGN(2) = {
    ANIMATION_SAIBARA_IDLE,
    ANIMATION_DOUG_IDLE_LEFT,
    ANIMATION_DUKE_IDLE_LEFT,
    ANIMATION_POPURI_IDLE_UP,
    ANIMATION_BARLEY_IDLE_RIGHT,
};
u16 const gChickenFestivalContestantAnimations[CHICKEN_ROUND_COUNT + 1][CHICKEN_CONTESTANT_POSE_COUNT] ALIGN(2) = {
    {
        ANIMATION_PLAYER_IDLE_EMPTY_HANDED,
        ANIMATION_PLAYER_CHICKEN_FESTIVAL_WATCH,
        ANIMATION_PLAYER_CHICKEN_FESTIVAL_CHEER,
        ANIMATION_PLAYER_CHICKEN_FESTIVAL_WIN,
    },
    {
        ANIMATION_FESTIVAL_CONTESTANT_1_WIN_UP,
        ANIMATION_FESTIVAL_CONTESTANT_1_WATCH_UP,
        ANIMATION_FESTIVAL_CONTESTANT_1_CHEER_UP,
        ANIMATION_FESTIVAL_CONTESTANT_1_WIN_UP,
    },
    {
        ANIMATION_FESTIVAL_CONTESTANT_2_WIN_UP,
        ANIMATION_FESTIVAL_CONTESTANT_2_WATCH_UP,
        ANIMATION_FESTIVAL_CONTESTANT_2_CHEER_UP,
        ANIMATION_FESTIVAL_CONTESTANT_2_WIN_UP,
    },
    {
        ANIMATION_FESTIVAL_CONTESTANT_0_WIN_UP,
        ANIMATION_FESTIVAL_CONTESTANT_0_WATCH_UP,
        ANIMATION_FESTIVAL_CONTESTANT_0_CHEER_UP,
        ANIMATION_FESTIVAL_CONTESTANT_0_WIN_UP,
    },
};
u16 const gChickenFestivalRefereeAnimations[3] ALIGN(2) = {
    ANIMATION_RICK_IDLE_RIGHT,
    ANIMATION_RICK_CHICKEN_FESTIVAL_SIGNAL_RIGHT,
    0,
};

ChickenFestivalDecorationPosition const gChickenFestivalResultDecorationPositions[CHICKEN_DECORATION_COUNT] = {
    {  75,  40 },
    { 200, 114 },
    { 205,  48 },
    {  90, 146 },
    {  36, 125 },
    { 120,  22 },
    { 120, 142 },
    {  58,  80 },
};
