#include "graphics/archives/festival_chicken_round_label/layout.h"
#include "constants/songs.h"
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
void func_080BA1F4(void *);
void func_080BA1F8(void *);
void func_080BA1FC(void *);
void func_080BA200(void *);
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
    : HardwareContext(), music_player_0(0), music_player_1(1), music_player_2(2),
      music_player_3(3), music_player_4(4),
      ui_state(new UiStateOwner(0, 15, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      palette_71C(false), palette_724(false),
      archive_77C(new IndexedResourceArchive(&gActorIndexedResourceArchive)),
      archive_780(new IndexedResourceArchive(&gMinigamePauseBannerArchive)),
      archive_784(new IndexedResourceArchive(&gCharacterEmotionBubbleArchive)),
      archive_788(new IndexedResourceArchive(&gChickenFestivalRoundLabelArchive)),
      archive_78C(new IndexedResourceArchive(&gChickenFestivalRightFacingPortraitArchive)),
      archive_790(new IndexedResourceArchive(&gChickenFestivalLeftFacingPortraitsArchive)),
      archive_794(new IndexedResourceArchive(&gChickenFestivalChickenIconArchive)),
      archive_798(new IndexedResourceArchive(&gChickenFestivalMatchBackdropArchive)),
      archive_79C(new IndexedResourceArchive(&gChickenFestivalVersusBadgeArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&state))),
      won(false)
{
    starting_round = 0;
    unk_B59 = 90;
    opponent_response_interval = 25;
    ai_turn_interval = 25;
    cone_radii[0] = 2;
    cone_radii[1] = 16;
    default_movement_step = 25;
    unk_B60 = 25;
    unk_B62 = 25;
    unk_B64 = 34;
    unk_B66 = 25;
    unk_B68 = 36;

    response_thresholds[0].high_affection = 70;
    response_thresholds[0].low_affection = 20;
    response_thresholds[1].high_affection = 60;
    response_thresholds[1].low_affection = 115;
    response_thresholds[2].high_affection = 60;
    response_thresholds[2].low_affection = 115;
    response_thresholds[3].high_affection = 60;
    response_thresholds[3].low_affection = 115;
    cone_half_angle = 45;
    unk_B74 = 180;
    unk_B75 = 120;
    unk_B76 = 180;
    unk_B77 = 180;

    player_entrant.name = entrant.name;
    player_entrant.year = entrant.year;
    player_entrant.affection = entrant.affection;
    player_entrant.outfit_color = entrant.outfit_color;
    // Convert degrees to the 16-bit angle used by the attack cone.
    cone_half_angle = (cone_half_angle << 16) / 360;

    palette_71C.Reset();
    palette_724.Reset();
    for (i32 i = 0; i < 2; ++i)
        palettes_72C[i].Reset();
    for (i32 i = 0; i < 8; ++i)
        palettes_73C[i].Reset();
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
    music_player_0.Start(0x21);
    while (!finished) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case 1: UpdateRoundIntroduction(); break;
        case 2: UpdateActiveRound(); break;
        case 0: UpdateRoundPreview(); break;
        case 3: UpdateRoundResult(); break;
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
    phase = 0;
    opponent_indices[0] = 22;
    opponent_indices[1] = 22;
    opponent_indices[2] = 22;
    UiStateOwner * window = ui_state.Get();
    HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
    HardwareMusicPlayerSlot * music = &music_player_1;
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
    unk_B33[0] = 0;
    unk_B33[1] = 0;
    unk_B3B[1] = 1;
    unk_B3B[0] = 0;
    LoadChickenFestivalGraphics(this);
    InitializeChickenFestivalRoundOverlaySprites(this, result_palette);

    for (u32 index = 0; index < ARRAY_COUNT(handles_91C); ++index) {
        handles_91C[index] = new IndexedResourceHandle(archive_784.Get(), 0, 256);
        parameters_924[index] = new IndexedResourceSpriteParameters;
        ResolveIndexedResourceHandle(handles_91C[index].Get(), 2);
        parameters_924[index]->x = (slots[index].position.x >> 8) - 9;
        parameters_924[index]->y = (slots[index].position.y >> 8) - 32;
        parameters_924[index]->tile_offset = index * 4 + effect_tile_index;
        parameters_924[index]->palette_offset = palette_71C.GetIndex();
        groups_92C[index] = handles_91C[index]->GetGroupData();

        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
            void const * data = groups_92C[index].tiles.GetData();
            u32 tile = index * 4 + effect_tile_index;
            u32 bytes = groups_92C[index].tiles.GetByteCount();
            // Keep the queue live across descriptor construction.
            HardwareDmaQueue * pending = queue;
            DmaTransferDescriptor transfer;
            TransferChickenGraphics(pending, transfer, data, tile, OBJ_VRAM_TILES, bytes);
        }
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
            void const * data = groups_92C[index].palettes.GetData();
            u32 bank = palette_71C.GetIndex();
            u32 bytes = groups_92C[index].palettes.GetByteCount();
            HardwareDmaQueue * pending = queue;
            DmaTransferDescriptor transfer;
            TransferChickenGraphics(pending, transfer, data, bank, OBJ_PLTT_BANKS, bytes);
        }
    }

    cached_round_sprite_frames[0] = cached_round_sprite_frames[1] = round_sprite_frames[0] =
        round_sprite_frames[1] = 1;
    cached_match_sprite_frame = match_sprite_frame = 0;
    LoadChickenFestivalArenaSprites(this, arena_tile_index);

    // Share the frame cursor across iterations to retain the original spill order.
    i32 participant;
    bool faded_in = false;
    while (phase == 1) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        if (!blend.IsQueued()) {
            if (round_index == 0 || unk_B33[0] == 1) {
                timer = UpdateChickenFestivalDialogue(this, timer);
            } else if (static_cast<u32>(round_index - 1) <= 1) {
                i32 previous_state = ui_state->GetState();
                UiStateOwner const * window = ui_state.Get();
                HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
                HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
                HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
                HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
                HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
                HardwareMusicPlayerSlot * music = &music_player_1;
                switch (window->Update(input, sprites, display, commands, interrupts, music)) {
                case 0:
                    if (unk_B33[1])
                        phase = 2;
                    else
                        OpenUiWindow(ui_state.Get());
                    break;
                case 3:
                    switch (previous_state) {
                    default:
                        CloseUiWindow(ui_state.Get());
                        break;
                    case 1:
                        if (round_index == 1)
                            SetUiWindowText(
                                ui_state.Get(),
                                gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsAnnouncement);
                        else if (round_index == 2)
                            SetUiWindowText(
                                ui_state.Get(),
                                gText_HarvestSpriteMiniGame_ChickenFestival_FinalRoundAnnouncement);
                        break;
                    case 4:
                    case 5:
                        if (!unk_B33[1])
                            SetUiWindowPromptChoices(
                                ui_state.Get(),
                                gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationQuestion,
                                gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationNo,
                                gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes, nullptr,
                                nullptr, nullptr);
                        break;
                    case 6:
                        switch (ui_state->GetChoiceResult()) {
                        case 1:
                            switch (round_index) {
                            case 0:
                                SetUiWindowText(
                                    ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart);
                                break;
                            case 1:
                                SetUiWindowText(
                                    ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart);
                                break;
                            case 2:
                                SetUiWindowText(
                                    ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart);
                                break;
                            }
                            ui_state->DisableResume();
                            timer = 0;
                            break;
                        case 2:
                            unk_B33[0] = 1;
                            break;
                        }
                        break;
                    }
                    // Fall through to advance the announcement timer.
                case 1:
                case 2:
                case 4:
                case 5:
                case 6:
                    if (timer <= 119)
                        ++timer;
                    if (timer == 120) {
                        match_sprite_frame = 1;
                        timer = 122;
                        ui_state->EnableResume();
                        SetUiWindowText(ui_state.Get(),
                                        gText_HarvestSpriteMiniGame_ChickenFestival_Start);
                        ui_state->DisableResume();
                    }
                    if (static_cast<u32>(timer - 122) <= 89)
                        ++timer;
                    if (timer == 212) {
                        match_sprite_frame = 0;
                        timer = 121;
                        ui_state->EnableResume();
                        CloseUiWindow(ui_state.Get());
                        unk_B33[0] = 0;
                        unk_B33[1] = 1;
                    }
                    break;
                }
            }
        }

        DrawChickenFestivalArenaSprites(this, arena_tile_index);
        UpdateParticipantSlots();
        for (participant = 0; participant < 2; ++participant) {
            DrawChickenFestivalParticipant(this, participant, participant_tile_index);
            if (!slots[participant].presentation.effect_active)
                continue;

            parameters_924[participant]->x = (slots[participant].position.x >> 8) - 9;
            parameters_924[participant]->y = (slots[participant].position.y >> 8) - 32;
            if (UpdateIndexedResourceHandle(handles_91C[participant].Get()).flags.group_changed) {
                groups_92C[participant] = handles_91C[participant]->GetGroupData();
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = groups_92C[participant].tiles.GetData();
                    u32 tile = participant * 4 + effect_tile_index;
                    u32 bytes = groups_92C[participant].tiles.GetByteCount();
                    HardwareDmaQueue * pending = queue;
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(pending, transfer, data, tile, OBJ_VRAM_TILES, bytes);
                }
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = groups_92C[participant].palettes.GetData();
                    u32 bank = palette_71C.GetIndex();
                    u32 bytes = groups_92C[participant].palettes.GetByteCount();
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(queue, transfer, data, bank, OBJ_PLTT_BANKS, bytes);
                }
            }
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, groups_92C[participant].sprites.Data(),
                                       groups_92C[participant].sprites.Count(),
                                       parameters_924[participant].Get());
        }
        for (i32 i = 0; i < 10; ++i) {
            if (i < 8) {
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, group_ACC.sprites.Data(), group_ACC.sprites.Count(),
                                           parameters_AEC[i].Get());
            } else {
                ChickenFestivalSlot const & slot = slots[i - 8];
                parameters_AEC[i]->x = slot.position.x >> 8;
                parameters_AEC[i]->y = slot.position.y >> 8;
                parameters_AEC[i]->priority = slot.sprite_priority;
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, group_AA8.sprites.Data(), group_AA8.sprites.Count(),
                                           parameters_AEC[i].Get());
            }
        }
        if (!faded_in) {
            HardwareBlendObject * effect = blend.object;
            i16 step = 0x889;
            effect->blend.Begin(step, 1, 1);
            GetHardwareCommandList(&this->state)->Append(blend.object);
            faded_in = true;
        }
    }
}

extern "C" i32 GetChickenFestivalRingBoundaryResult(ChickenFestivalMinigameCore *, u32, u32);

extern "C" void UpdateChickenFestivalInstructionDemo(ChickenFestivalMinigameCore * core)
{
    if (core->unk_B3B[1] > 6)
        return;
    switch (core->unk_B3B[1])
    {
    case 1:
        core->round_sprite_frames[0] = 0;
        core->round_sprite_frames[1] = 1;
        break;
    case 2:
        core->slots[0].state = 0;
        core->slots[0].direction = ChickenFestivalSlot::DIRECTION_DOWN;
        core->unk_B3B[0] = 0;
        core->slots[0].unk_1C = 0;
        core->round_sprite_frames[0] = 1;
        core->round_sprite_frames[1] = 1;
        core->music_player_2.StartIfChangedOrPaused(204);
        break;
    case 3:
        if (core->unk_B3B[0] == 1)
        {
            core->music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
            ResolveIndexedResourceHandle(core->handles_91C[1].Get(), 2);
            core->slots[1].presentation.effect_active = 1;
        }
        if (core->unk_B3B[0] <= 59)
        {
            core->round_sprite_frames[0] = 2;
            ++core->slots[0].unk_1C;
            core->slots[0].state = 5;
            core->slots[1].state = 3;
        }
        else if (core->unk_B3B[0] <= 179)
        {
            core->round_sprite_frames[0] = 1;
            core->slots[0].state = 1;
            core->slots[1].state = 1;
            core->slots[1].movement_step = core->unk_B64;
            core->slots[1].direction = ChickenFestivalSlot::DIRECTION_DOWN;
        }
        else
        {
            core->slots[1].presentation.effect_active = 0;
            core->slots[0].state = 0;
            core->slots[1].state = 0;
            core->unk_B3B[0] = 180;
        }
        break;
    case 4:
        core->music_player_2.StartIfChangedOrPaused(204);
        core->unk_B3B[0] = 0;
        core->slots[0].unk_1C = 0;
        core->slots[1].state = 2;
        core->slots[1].direction = ChickenFestivalSlot::DIRECTION_RIGHT;
        core->slots[0].direction = ChickenFestivalSlot::DIRECTION_LEFT;
        core->slots[0].ring_boundary_result = GetChickenFestivalRingBoundaryResult(
            core, core->slots[0].position.x, core->slots[0].position.y);
        if (core->slots[0].ring_boundary_result > 0)
            core->slots[0].state = 1;
        else if (core->slots[0].ring_boundary_result == 0)
        {
            core->slots[0].state = 0;
            core->ui_state->EnableResume();
        }
        break;
    case 5:
        core->slots[1].state = 2;
        core->slots[1].direction = ChickenFestivalSlot::DIRECTION_RIGHT;
        if (core->unk_B3B[0] == 1)
            core->music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
        if (core->unk_B3B[0] <= 59)
        {
            core->round_sprite_frames[0] = 2;
            ++core->slots[0].unk_1C;
            core->slots[0].state = 5;
        }
        else if (core->unk_B3B[0] <= 179)
        {
            core->slots[0].state = 1;
            core->round_sprite_frames[0] = 1;
        }
        else
            core->unk_B3B[0] = 180;
        if (core->slots[0].ring_boundary_result >= 0)
        {
            core->slots[0].ring_boundary_result = GetChickenFestivalRingBoundaryResult(
                core, core->slots[0].position.x, core->slots[0].position.y);
            if (core->slots[0].ring_boundary_result < 0)
            {
                core->ui_state->EnableResume();
                core->unk_B3B[0] = 180;
                core->slots[0].state = 0;
                if (core->slots[0].position.y >> 11 <= 9)
                    core->slots[0].sprite_priority = 2;
                core->slots[0].position.y += 768;
            }
        }
        break;
    case 6:
        core->slots[0].unk_1C = 0;
        core->unk_B3B[0] = 0;
        core->slots[0].sprite_priority = 1;
        for (u32 index = 0; index < 2; ++index)
        {
            core->slots[index].state = 2;
            core->slots[index].position.x = 120 << 8;
            core->slots[index].position.y = (index * 24 + 58) << 8;
        }
        core->slots[0].direction = ChickenFestivalSlot::DIRECTION_DOWN;
        core->slots[1].direction = ChickenFestivalSlot::DIRECTION_UP;
        core->round_sprite_frames[0] = 0;
        break;
    }
    ++core->unk_B3B[0];
}

void LoadChickenFestivalGraphics(ChickenFestivalMinigameCore * core)
{
    u16 tilemap[4096];
    EnableHardwareForcedBlank(core);
    Unpack(gMapRoseSquareTilemapLayer0Lz, tilemap);
    enum {
        MAP_ROW_TILES = 60,
        CROP_COLUMN = 13,
        CROP_ROW = 18,
        SCREEN_ROW_TILES = 32,
        SCREEN_ROWS = 32,
    };
    u16 * screen = BG_SCREEN_BLOCKS[30];
    for (i32 row = 0; row < SCREEN_ROWS; ++row) {
        u16 const * source = tilemap + (CROP_ROW + row) * MAP_ROW_TILES + CROP_COLUMN;
        CopyHardwareDma3(source, screen + row * SCREEN_ROW_TILES, SCREEN_ROW_TILES * sizeof(u16));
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
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    ui->Update(&hardware->input, sprites, display, commands, interrupts, music);
}

extern "C" void LoadChickenFestivalParticipantGraphic(ChickenFestivalMinigameCore *, u8 index);

extern "C" void ResetChickenFestivalParticipants(ChickenFestivalMinigameCore * core)
{
    for (i32 i = 0; i < 2; ++i) {
        core->slots[i].position.x = 120 << 8;
        core->slots[i].position.y = (58 + i * 24) << 8;
        core->slots[i].movement_step = core->default_movement_step;
        core->slots[i].unk_31 = 1;
        core->slots[i].sprite_priority = 1;
        core->slots[i].state = 2;
        core->slots[i].cached_state = 2;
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
        part.size = 2;
        part.shape = 1;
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

    sprite_96C_handle = new IndexedResourceHandle(archive_788.Get(), 0, 256);
    sprite_96C_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(sprite_96C_handle.Get(), round_index);
    sprite_96C_parameters->x = CHICKEN_ROUND_LABEL_X;
    sprite_96C_parameters->y = CHICKEN_ROUND_LABEL_Y;
    sprite_96C_parameters->tile_offset = label_tile;
    sprite_96C_parameters->palette_offset = 1;
    sprite_96C_parameters->mosaic = 1;
    sprite_96C_group = sprite_96C_handle->GetGroupData();
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), sprite_96C_group.tiles.GetData(),
        OBJ_VRAM_TILES[label_tile], sprite_96C_group.tiles.GetByteCount());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), sprite_96C_group.palettes.GetData(),
        OBJ_PLTT_BANKS[1], sprite_96C_group.palettes.GetByteCount());

    sprite_994_handle = new IndexedResourceHandle(archive_78C.Get(), 0, 256);
    sprite_994_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(sprite_994_handle.Get(), 0);
    sprite_994_parameters->x = 16;
    sprite_994_parameters->y = 74;
    sprite_994_parameters->tile_offset = portrait_tile;
    sprite_994_parameters->palette_offset = 2;
    sprite_994_parameters->mosaic = 1;
    sprite_994_group = sprite_994_handle->GetGroupData();
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), sprite_994_group.tiles.GetData(),
        OBJ_VRAM_TILES[portrait_tile], sprite_994_group.tiles.GetByteCount());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), sprite_994_group.palettes.GetData(),
        OBJ_PLTT_BANKS[2], sprite_994_group.palettes.GetByteCount());

    IndexedResourceSpriteParameters opponent;
    opponent.x = 144;
    opponent.y = 38;
    opponent.tile_offset = portrait_tile + 110;
    opponent.palette_offset = 3;
    opponent.mosaic = 1;
    IndexedResourceGroupResult base = archive_790->GetGroupData(0);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), base.tiles.GetData(),
        OBJ_VRAM_TILES[portrait_tile + 110], base.tiles.GetByteCount());

    sprite_9BC_handle = new IndexedResourceHandle(archive_790.Get(), 0, 256);
    sprite_9BC_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(sprite_9BC_handle.Get(), opponent_indices[round_index]);
    sprite_9BC_parameters->x = 144;
    sprite_9BC_parameters->y = 38;
    sprite_9BC_parameters->tile_offset = portrait_tile + 220;
    sprite_9BC_parameters->palette_offset = 3;
    sprite_9BC_parameters->mosaic = 1;
    sprite_9BC_group = sprite_9BC_handle->GetGroupData();
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), sprite_9BC_group.tiles.GetData(),
        OBJ_VRAM_TILES[portrait_tile + 220], sprite_9BC_group.tiles.GetByteCount());
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), sprite_9BC_group.palettes.GetData(),
        OBJ_PLTT_BANKS[3], sprite_9BC_group.palettes.GetByteCount());

    icon = new IndexedResourceHandle(archive_794.Get(), 0, 256);
    handle_9E4 = icon;
    ResolveIndexedResourceHandle(icon, 0);
    // Share one zero for the two word-sized modes across both icons.
    u32 modes = 0;
    for (i = 0; i < 2; ++i) {
        i32 tile = icon_tile + i * 4;
        IndexedResourceSpriteParameters * sprite = new IndexedResourceSpriteParameters(modes, modes);
        SmartPtr<IndexedResourceSpriteParameters> & entry = parameters_9E8[i];
        entry = sprite;
        sprite->x = 40 + i * 158;
        sprite->y = 14;
        sprite->tile_offset = tile;
        sprite->palette_offset = 4;
        sprite->mosaic = 1;

        if (i == 0) {
            parameters_9E8[i]->flips = 1;
        }
        groups_9F0[i] = handle_9E4->GetGroupData();
        QueuePreviewTiles(GetHardwareDmaQueue(&state), groups_9F0[i].tiles.GetData(),
            tile, groups_9F0[i].tiles.GetByteCount());
        InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state), groups_9F0[i].palettes.GetData(),
            OBJ_PLTT_BANKS[4], groups_9F0[i].palettes.GetByteCount());
    }

    backdrop = new IndexedResourceHandle(archive_798.Get(), 0, 256);
    handle_A30 = backdrop;
    ResolveIndexedResourceHandle(backdrop, 0);
    handle_A30->SetScrollDelta(144);
    for (i = 0; i < 2; ++i) {
        i32 offset = i * 36;
        IndexedResourceSpriteParameters * sprite = new IndexedResourceSpriteParameters;
        parameters_A34[i] = sprite;
        sprite->x = 16 + (i << 7);
        sprite->y = 74 - offset;
        sprite->tile_offset = backdrop_tile;
        sprite->palette_offset = 5;
        sprite->mosaic = 1;
    }

    IndexedResourceHandle * versus = new IndexedResourceHandle(archive_79C.Get(), 0, 256);
    sprite_A7C_handle = versus;
    ResolveIndexedResourceHandle(versus, 0);
    IndexedResourceSpriteParameters * badge = new IndexedResourceSpriteParameters;
    sprite_A7C_parameters = badge;
    badge->x = 96;
    badge->y = 72;
    badge->tile_offset = versus_tile;
    badge->palette_offset = 6;
    badge->mosaic = 1;

    bool first_frame = true;
    bool finishing = false;
    if (phase == 0) {
        do {
            // Keep the fade owner and sprite buffers live in the original Thumb spill order.
            HardwareBlendOwner * const & fade = &blend;
            UpdateHardwareFrame(this);
            UpdateHardwareInput(&state);
            u32 keys = GetHardwareRepeatedKeys(&state);
            if (first_frame) {
                fade->Begin(0x889, 1, 1);
                GetHardwareCommandList(&state)->Append(fade->object);
                first_frame = false;
            }
            if (finishing) {
                if (!fade->IsQueued())
                    phase = 1;
            } else if ((keys &= A_BUTTON) != 0) {
                // Only A remains set. Recompute the blend owner here instead of reusing the loop address.
                u32 index = (keys >> 1) + 1;
                HardwareBlendOwner * exit_blend = &blend + (index - 1);
                if (!exit_blend->IsQueued()) {
                    finishing = true;
                    exit_blend->End(0x889, 1, 1);
                    GetHardwareCommandList(&state)->Append(exit_blend->object);
                }
            }

            for (i = 0; i < name_sprite_count; ++i)
                GetHardwareSpriteBuffer(&state)->AppendSprite(names[i]);
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, sprite_96C_group.sprites.Data(),
                                           sprite_96C_group.sprites.Count(),
                                           sprite_96C_parameters.Get());
            }
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, sprite_994_group.sprites.Data(),
                                           sprite_994_group.sprites.Count(),
                                           sprite_994_parameters.Get());
            }
            if (opponent_indices[round_index]) {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, sprite_9BC_group.sprites.Data(),
                                           sprite_9BC_group.sprites.Count(),
                                           sprite_9BC_parameters.Get());
            }
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, base.sprites.Data(), base.sprites.Count(),
                                           &opponent);
            }

            for (i = 0; i < 2; ++i) {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, groups_9F0[i].sprites.Data(),
                                           groups_9F0[i].sprites.Count(), parameters_9E8[i].Get());
            }

            for (i = 0; i < 2; ++i) {
                // Keep the owner address across the update, then read its current group.
                SmartPtr<IndexedResourceHandle> * const & backdrop_handle = &handle_A30;
                if (UpdateIndexedResourceHandle(handle_A30.Get()).flags.group_changed) {
                    groups_A3C[i] = (*backdrop_handle)->GetGroupData();
                    QueuePreviewTiles(GetHardwareDmaQueue(&state), groups_A3C[i].tiles.GetData(),
                        backdrop_tile, groups_A3C[i].tiles.GetByteCount());
                    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state),
                        groups_A3C[i].palettes.GetData(), OBJ_PLTT_BANKS[5],
                        groups_A3C[i].palettes.GetByteCount());
                }
                {
                    HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                    DrawIndexedResourceSprites(buffer, groups_A3C[i].sprites.Data(),
                                               groups_A3C[i].sprites.Count(), parameters_A34[i].Get());
                }
            }
            if (UpdateIndexedResourceHandle(sprite_A7C_handle.Get()).flags.group_changed) {
                sprite_A7C_group = sprite_A7C_handle->GetGroupData();
                QueuePreviewTiles(GetHardwareDmaQueue(&state), sprite_A7C_group.tiles.GetData(),
                    versus_tile, sprite_A7C_group.tiles.GetByteCount());
                InsertHardwareDmaTransfer(GetHardwareDmaQueue(&state),
                    sprite_A7C_group.palettes.GetData(), OBJ_PLTT_BANKS[6],
                    sprite_A7C_group.palettes.GetByteCount());
            }
            {
                HardwareSpriteBufferState * const & buffer = GetHardwareSpriteBuffer(&state);
                DrawIndexedResourceSprites(buffer, sprite_A7C_group.sprites.Data(),
                                           sprite_A7C_group.sprites.Count(),
                                           sprite_A7C_parameters.Get());
            }
        } while (phase == 0);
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
    enum {
        LowerLayerBlock = 30,
        UpperLayerBlock = 31,
        BlankBackgroundTile = 1535,
        NameParts = 3,
        NamePartCharacterPairs = 2,
    };
    typedef UiTextTileBuffer<4> NamePart;
    i32 part;

    EnableHardwareForcedBlank(core);
    Unpack(gUiTwoLayerBackgroundMap0, BG_SCREEN_BLOCKS[LowerLayerBlock]);
    Unpack(gUiTwoLayerBackgroundMap1, BG_SCREEN_BLOCKS[UpperLayerBlock]);
    Unpack(gUiTwoLayerBackgroundTiles, BG_CHAR_BLOCKS[0]);
    FillHardwareDma3(0, BG_VRAM_TILES[BlankBackgroundTile], TILE_SIZE_4BPP);
    CopyHardwareDma3(gChickenFestivalNameEntryBackgroundPalette, BG_PLTT_BANKS, BG_PLTT_SIZE);

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_SCREENBASE(UpperLayerBlock) | BGCNT_MOSAIC);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(LowerLayerBlock) | BGCNT_MOSAIC);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 0);

    volatile u16 * const colors = OBJ_PLTT_BANKS[0];
    colors[0] = RGB(0, 31, 0);
    colors[1] = RGB(30, 31, 31) | (1u << 15);
    colors[2] = RGB(20, 25, 31);

    for (part = 0; part < NameParts; ++part) {
        core->name_tiles[part].Clear();
        char const * name = CopyChickenFestivalNamePart(core, NamePartCharacterPairs,
            part * NamePartCharacterPairs,
            core->slots[0].presentation.name);
        core->name_tiles[part].DrawStringExt(0, 0, name, 0, 1);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->name_tiles[part].TileData(),
            OBJ_VRAM_TILES[first_tile + part * NamePart::TileCount],
            core->name_tiles[part].TileBytes());

        core->name_tiles[part + NameParts].Clear();
        name = CopyChickenFestivalNamePart(core, NamePartCharacterPairs,
            part * NamePartCharacterPairs,
            core->slots[1].presentation.name);
        core->name_tiles[part + NameParts].DrawStringExt(0, 0, name, 0, 1);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->name_tiles[part + NameParts].TileData(),
            OBJ_VRAM_TILES[first_tile + (NameParts + part) * NamePart::TileCount],
            core->name_tiles[part + NameParts].TileBytes());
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
    case 0:
        choice = RandomChickenFestivalChoice(6);
        break;
    case 1:
        choice = RandomChickenFestivalChoice(7);
        choice += 6;
        break;
    case 2:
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
void func_080BA284(ChickenFestivalMinigameCore *);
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

    sprite_8F4_handle = new IndexedResourceHandle(archive_780.Get(), 0, 256);
    sprite_8F4_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(sprite_8F4_handle.Get(), 0);
    sprite_8F4_parameters->x = 64;
    sprite_8F4_parameters->y = 64;
    sprite_8F4_parameters->tile_offset = pause_tile;
    sprite_8F4_parameters->palette_offset = palette_724.GetIndex();
    sprite_8F4_group = sprite_8F4_handle->GetGroupData();

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = sprite_8F4_group.tiles.GetData();
        u32 index = pause_tile;
        u32 bytes = sprite_8F4_group.tiles.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = sprite_8F4_group.palettes.GetData();
        u32 index = palette_724.GetIndex();
        u32 bytes = sprite_8F4_group.palettes.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_PLTT_BANKS, bytes);
    }

    InitializeChickenFestivalRound(this);

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = group_AA8.tiles.GetData();
        u32 index = marker_tiles.GetTileIndex();
        u32 bytes = group_AA8.tiles.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
        void const * data = group_ACC.tiles.GetData();
        u32 index = decoration_tiles.GetTileIndex();
        u32 bytes = group_ACC.tiles.GetByteCount();
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    i32 i;
    for (i = 0; i < 10; ++i) {
        if (i < 8)
            parameters_AEC[i]->tile_offset = decoration_tiles.GetTileIndex();
        else
            parameters_AEC[i]->tile_offset = marker_tiles.GetTileIndex();
        parameters_AEC[i]->mosaic = 1;
    }
    for (i = 0; i < 10; ++i) {
        if (i < 8) {
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, group_ACC.sprites.Data(), group_ACC.sprites.Count(),
                                       parameters_AEC[i].Get());
        } else {
            ChickenFestivalSlot const & slot = slots[i - 8];
            parameters_AEC[i]->x = slot.position.x >> 8;
            parameters_AEC[i]->y = slot.position.y >> 8;
            parameters_AEC[i]->priority = slot.sprite_priority;
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, group_AA8.sprites.Data(), group_AA8.sprites.Count(),
                                       parameters_AEC[i].Get());
        }
    }

    for (i = 0; i < 2; ++i) {
        parameters_924[i]->tile_offset = effect_tile + i * 4;

        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
            void const * data = groups_92C[i].tiles.GetData();
            u32 index = effect_tile + i * 4;
            u32 bytes = groups_92C[i].tiles.GetByteCount();
            DmaTransferDescriptor transfer;
            TransferChickenGraphics(queue, transfer, data, index, OBJ_VRAM_TILES, bytes);
        }
    }
    DrawChickenFestivalCachedArenaSprites(this, arena_tile);

    u8 participant;
    while (phase == 2) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        ToggleChickenFestivalPauseOnStart(this);

        if (!paused) {
            UpdateChickenFestivalRoundInput(this);
            func_080BA284(this);

            for (participant = 0; participant < 2; ++participant) {

                slots[participant].ring_boundary_result = GetChickenFestivalRingBoundaryResult(
                    this, slots[participant].position.x, slots[participant].position.y);
                if (!slots[participant].unk_30) {
                    if (slots[participant].unk_2C[1] && !slots[participant].unk_2C[2]) {
                        if (participant == 0)
                            UpdateChickenFestivalAttack(this, 0, 1);
                        else
                            UpdateChickenFestivalAttack(this, 1, 0);
                    }
                    if (slots[participant].unk_2C[2] == 1)
                        UpdateChickenFestivalParticipantAction(this, participant);
                    if (!slots[participant].unk_30)
                        continue;
                }

                if (slots[participant].unk_24[1] > unk_B59) {
                    SelectChickenFestivalParticipantAction(&slots[participant]);
                    slots[participant].unk_24[1] = 0;
                }
                // The action dispatcher compares the stored choice as a signed word.
                switch (static_cast<i32>(slots[participant].action_choice)) {
                case 0:
                    music_player_2.StartIfChangedOrPaused(AUDIO_SFX_CHICKEN_CLUCK);
                    UpdateChickenFestivalAiAction(this, participant);
                    break;
                case 1:
                    if (!slots[participant].unk_24[1])
                        SetSlotState2(participant);
                    break;
                case 2:
                    if (!slots[participant].unk_24[1])
                        SetSlotState4(participant);
                    break;
                case 3:
                    if (!slots[participant].unk_24[1])
                        UpdateChickenFestivalIdleFacing(this, participant);
                    break;
                }

                // Each action advances both timers, even when both chickens act in one frame.
                ++slots[0].unk_24[1];
                ++slots[1].unk_24[1];
            }
            CheckChickenFestivalRoundWinner(this);
            UpdateParticipantSlots();
        } else {
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, sprite_8F4_group.sprites.Data(),
                                       sprite_8F4_group.sprites.Count(), sprite_8F4_parameters.Get());
        }

        // The vertical screen position determines which chicken is submitted first.
        for (participant = 0; participant < 2; ++participant) {
            if (slots[0].position.y > slots[1].position.y)
                DrawChickenFestivalParticipant(this, participant, participant_tile);
            else
                DrawChickenFestivalParticipant(this, 1 - participant, participant_tile);
            if (!slots[participant].presentation.effect_active)
                continue;

            parameters_924[participant]->x = (slots[participant].position.x >> 8) - 9;
            parameters_924[participant]->y = (slots[participant].position.y >> 8) - 32;
            if (UpdateIndexedResourceHandle(handles_91C[participant].Get()).flags.group_changed) {
                groups_92C[participant] = handles_91C[participant]->GetGroupData();
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = groups_92C[participant].tiles.GetData();
                    u32 tile = participant * 4 + effect_tile;
                    u32 bytes = groups_92C[participant].tiles.GetByteCount();
                    HardwareDmaQueue * pending = queue;
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(pending, transfer, data, tile, OBJ_VRAM_TILES, bytes);
                }
                {
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->state);
                    void const * data = groups_92C[participant].palettes.GetData();
                    u32 bank = palette_71C.GetIndex();
                    u32 bytes = groups_92C[participant].palettes.GetByteCount();
                    DmaTransferDescriptor transfer;
                    TransferChickenGraphics(queue, transfer, data, bank, OBJ_PLTT_BANKS, bytes);
                }
            }
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
            DrawIndexedResourceSprites(buffer, groups_92C[participant].sprites.Data(),
                                       groups_92C[participant].sprites.Count(),
                                       parameters_924[participant].Get());
        }

        DrawChickenFestivalArenaSprites(this, arena_tile);
        for (i = 0; i < 10; ++i) {
            if (i < 8) {
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, group_ACC.sprites.Data(), group_ACC.sprites.Count(),
                                           parameters_AEC[i].Get());
            } else {
                ChickenFestivalSlot const & slot = slots[i - 8];
                parameters_AEC[i]->x = slot.position.x >> 8;
                parameters_AEC[i]->y = slot.position.y >> 8;
                parameters_AEC[i]->priority = slot.sprite_priority;
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, group_AA8.sprites.Data(), group_AA8.sprites.Count(),
                                           parameters_AEC[i].Get());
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
    for (u8 index = 0; index < 2; ++index) {
        core->slots[index].unk_2C[0] = 0;
        core->slots[index].unk_1C = 0;
        core->slots[index].unk_1D = 0;
        core->slots[index].unk_2C[1] = 0;
        core->slots[index].unk_2C[2] = 0;
        core->slots[index].position.x = 120 << 8;
        core->slots[index].position.y = (index * 24 + 58) << 8;
        core->slots[index].movement_step = core->default_movement_step;
        core->slots[index].unk_2F = 0;
        core->slots[index].state = 2;
        core->slots[index].cached_state = 2;
        core->slots[index].unk_31 = 1;
        core->slots[index].action_choice = 3;
        core->slots[index].flags = 0;
        core->slots[index].unk_24[0] = 0;
        core->slots[index].unk_30 = 1;
        core->slots[index].unk_24[1] = 0;
        core->slots[index].unk_26 = 0;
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
    core->round_sprite_frames[0] = core->round_sprite_frames[1] = 1;
    core->match_sprite_frame = 0;

    switch (core->round_index) {
    case 0:
        if (core->player_entrant.year == 0) {
            core->slots[1].affection = RandomChickenFestivalChoice(86);
        }
        else
            core->slots[1].affection = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
        break;
    case 1:
        if (core->player_entrant.year == 0) {
            core->slots[1].affection = RandomChickenFestivalChoice(171);
        }
        else
            core->slots[1].affection = (static_cast<u32>(rand()) & 0xFFFF) >> 8;
        break;
    case 2:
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
    slots[1].unk_31 = 1;
    slots[0].unk_31 = 1;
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

    enum { WINNER_MESSAGE_DELAY = 180 };
    i32 resume_timer = WINNER_MESSAGE_DELAY + 1;
    i32 message_step = 0;
    PrepareRoundDisplay();
    InitializeChickenFestivalRoundOverlaySprites(this, result_palette);
    DrawChickenFestivalParticipant(this, 0, participant_tile_index);
    DrawChickenFestivalParticipant(this, 1, participant_tile_index);
    LoadChickenFestivalArenaSprites(this, arena_tile_index);
    music_player_3.StartOrContinue(AUDIO_SFX_CHICKEN_FESTIVAL_ROUND);

    bool fading_out = false;
    while (phase == 3) {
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
        HardwareMusicPlayerSlot * music = &music_player_1;
        i32 state = window->Update(input, sprites, display, commands, interrupts, music);

        if (fading_out) {
            if (!blend.IsQueued())
                phase = 0;
        } else {
            switch (state) {
            case 0:
                if (message_step >= 2) {
                    fading_out = true;
                    blend.End(0x889, 1, 1);
                    GetHardwareCommandList(&this->state)->Append(blend.object);
                    if (slots[1].ring_boundary_result < 0) {
                        if (round_index < 2) {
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
            case 3:
                if (previous_state != 1) {
                    CloseUiWindow(dialogue.Get());
                } else {
                    switch (message_step) {
                    case 0:
                        SetUiWindowText(dialogue.Get(),
                            gText_HarvestSpriteMiniGame_ChickenFestival_Stop);
                        message_step = 1;
                        break;
                    case 1:
                        music_player_3.Stop();
                        round_sprite_frames[0] = 0;
                        round_sprite_frames[1] = 1;
                        match_sprite_frame = 0;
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

        if (resume_timer < WINNER_MESSAGE_DELAY)
            ++resume_timer;
        if (resume_timer == WINNER_MESSAGE_DELAY)
            dialogue->EnableResume();

        for (i32 i = 0; i < 2; ++i) {
            if (slots[0].ring_boundary_result < 0)
                DrawChickenFestivalParticipant(this, 1 - i, participant_tile_index);
            else
                DrawChickenFestivalParticipant(this, i, participant_tile_index);
        }
        DrawChickenFestivalArenaSprites(this, arena_tile_index);
        for (i32 i = 0; i < 10; ++i) {
            if (i < 8) {
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, group_ACC.sprites.Data(),
                    group_ACC.sprites.Count(), parameters_AEC[i].Get());
            } else {
                ChickenFestivalSlot const & slot = slots[i - 8];
                parameters_AEC[i]->x = slot.position.x >> 8;
                parameters_AEC[i]->y = slot.position.y >> 8;
                parameters_AEC[i]->priority = slot.sprite_priority;
                HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
                DrawIndexedResourceSprites(buffer, group_AA8.sprites.Data(),
                    group_AA8.sprites.Count(), parameters_AEC[i].Get());
            }
        }
    }
}

extern "C" u16 func_080B8DAC(ChickenFestivalMinigameCore * core, i32 a, i32 b, u8 c)
{
    if (c == 1)
        c = core->round_index + 1;

    return gUnk_HarvestSpriteMiniGameChickenFestivalValues[c][a]
         + gUnk_HarvestSpriteMiniGameChickenFestivalOffsets[b];
}

extern "C" void LoadChickenFestivalParticipantGraphic(ChickenFestivalMinigameCore * core, u8 index)
{
    const i16 scroll_delta = 0x100;
    core->handles_7A4[index] = new IndexedResourceHandle(core->archive_77C.Get(), 0, scroll_delta);
    core->parameters_7AC[index] = new IndexedResourceSpriteParameters;

    IndexedResourceHandle * handle = core->handles_7A4[index].Get();
    ResolveIndexedResourceHandle(handle,
        func_080B8DAC(core, core->slots[index].state, core->slots[index].direction, index));
    core->handles_7A4[index]->SetScrollDelta(scroll_delta);
}

extern "C" void DrawChickenFestivalParticipant(ChickenFestivalMinigameCore * core, u8 index,
                                               u32 first_tile)
{
    if (core->slots[index].cached_direction != core->slots[index].direction
        || core->slots[index].cached_state != core->slots[index].state) {
        core->slots[index].cached_direction = core->slots[index].direction;
        core->slots[index].cached_state = core->slots[index].state;
        ResolveIndexedResourceHandle(
            core->handles_7A4[index].Get(),
            func_080B8DAC(core, core->slots[index].state, core->slots[index].direction, index));
    }

    u32 changed = core->slots[index].unk_31 != 0;
    IndexedResourceUpdateResult update = UpdateIndexedResourceHandle(core->handles_7A4[index].Get());
    // The original tests the low byte of the group-change flags.
    changed |= ((static_cast<u8>(update.value) >> 1) & 1);
    core->slots[index].unk_31 = changed;

    IndexedResourceGroupResult group = core->handles_7A4[index]->GetGroupData();
    IndexedResourceSpriteParameters parameters;
    DmaTransferDescriptor copy;
    u32 state;
    // Keep the copied sprite parameters and the state in the same Thumb allocation scope.
    do {
        parameters = *core->parameters_7AC[index].Get();
        parameters.x = core->slots[index].position.x >> 8;
        state = core->slots[index].state;
    } while (0);
    if (state != 5)
        parameters.y = core->slots[index].position.y >> 8;
    else
        parameters.y = core->slots[index].sprite_y_q8 >> 8;
    u32 tile;
    parameters.tile_offset = tile = first_tile + index * 4;
    parameters.palette_offset = core->palettes_72C[index].GetIndex();
    parameters.mosaic = 1;
    parameters.priority = core->slots[index].sprite_priority;
    {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        // Retain the record pointer while resolving the optional sprite count.
        DrawIndexedResourceSprites(buffer, group.sprites.Data(), group.sprites.Count(), &parameters);
    }

    // Keep queue acquisition separate from the tile and palette lookups.
    if (core->slots[index].unk_31) {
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
            u32 bank = core->palettes_72C[index].GetIndex();
            u32 size = group.palettes.GetByteCount();
            HardwareDmaQueue * pending = queue;
            TransferChickenGraphics(pending, copy, palette, bank, OBJ_PLTT_BANKS, size);
        }
        core->slots[index].unk_31 = 0;
    }
}

extern "C" void UpdateChickenFestivalOpponentResponse(ChickenFestivalMinigameCore * core)
{
    if (core->slots[1].state <= 1) {
        if (IsChickenFestivalTargetInCone(core, core->slots[1].position.x, core->slots[1].position.y,
            core->slots[1].direction, core->slots[0].position.x, core->slots[0].position.y,
            core->cone_radii[1], core->cone_half_angle)) {
            if (core->slots[1].affection > 80) {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll < core->response_thresholds[0].high_affection)
                    func_080B9428(core);
            } else {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll > core->response_thresholds[0].low_affection)
                    func_080B9428(core);
            }
        } else if (core->GetRelativeTargetDirection(1, 0) == 0) {
            if (core->slots[1].affection > 80) {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll < core->response_thresholds[1].high_affection)
                    func_080B9428(core);
            } else {
                u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
                if (roll > core->response_thresholds[1].low_affection)
                    func_080B9428(core);
            }
        } else if (core->slots[1].affection > 80) {
            u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
            if (roll > core->response_thresholds[2].high_affection)
                func_080B9428(core);
        } else {
            u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
            if (roll < core->response_thresholds[2].low_affection)
                func_080B9428(core);
        }
    } else if (core->slots[1].affection > 80) {
        u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
        if (roll < core->response_thresholds[3].high_affection)
            func_080B9428(core);
    } else {
        u32 roll = (static_cast<u32>(rand()) & 0xFFFF) >> 9;
        if (roll > core->response_thresholds[3].low_affection)
            func_080B9428(core);
    }
}

extern "C" void func_080B9428(ChickenFestivalMinigameCore * self)
{
    self->slots[1].unk_2C[0] = 1;

    if (self->slots[1].state > 1)
    {
        return;
    }

    self->slots[1].unk_30 = 0;
    self->slots[1].unk_1C = 0;
    self->slots[1].unk_2C[1] = 1;
    self->slots[1].state = 5;

    self->music_player_2.Start(0xCC);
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

extern "C" void func_080B97FC(ChickenFestivalMinigameCore * self, u8 flag);
extern "C" void func_080B9828(ChickenFestivalMinigameCore * self, u8 flag);

extern "C" void UpdateChickenFestivalAttack(ChickenFestivalMinigameCore * core,
    u8 index, u8 target_index)
{
    ++core->slots[index].unk_1C;
    ++core->slots[index].unk_1D;
    if (core->slots[index].unk_1D < core->cone_radii[0])
    {
        if (core->slots[target_index].state == 5)
        {
            if (IsChickenFestivalTargetInCone(core, core->slots[target_index].position.x, core->slots[target_index].position.y,
                    core->slots[target_index].direction, core->slots[index].position.x, core->slots[index].position.y,
                    core->cone_radii[1], core->cone_half_angle)
                && IsChickenFestivalTargetInCone(core, core->slots[index].position.x, core->slots[index].position.y,
                    core->slots[index].direction, core->slots[target_index].position.x, core->slots[target_index].position.y,
                    core->cone_radii[1], core->cone_half_angle))
            {
                core->slots[index].unk_2C[1] = 0;
                core->slots[index].unk_2C[2] = 1;
                core->slots[target_index].unk_2C[1] = 0;
                core->slots[target_index].unk_2C[2] = 1;
                core->slots[target_index].unk_30 = 0;
                core->slots[index].unk_24[0] = 0;
                core->slots[target_index].unk_24[0] = 0;
                ResolveChickenFestivalClash(core);
                return;
            }
        }
    }
    else
    {
        if (IsChickenFestivalTargetInCone(core, core->slots[index].position.x, core->slots[index].position.y,
            core->slots[index].direction, core->slots[target_index].position.x, core->slots[target_index].position.y,
            core->cone_radii[1], core->cone_half_angle))
        {
            func_080B97FC(core, index);
            ResolveIndexedResourceHandle(core->handles_91C[target_index].Get(), 2);
            core->slots[target_index].presentation.effect_active = 1;
            core->slots[index].unk_2F = 1;
            core->slots[index].unk_2C[1] = 0;
            core->slots[index].unk_2C[2] = 1;
            core->slots[target_index].unk_2C[1] = 0;
            core->slots[target_index].unk_2C[2] = 1;
            core->slots[target_index].unk_30 = 0;
            core->slots[target_index].unk_24[0] = 0;
            return;
        }
    }
    if (core->slots[index].unk_1D > 1)
        core->slots[index].unk_1D = 0;
    if (core->slots[index].unk_1C > 59)
    {
        core->slots[index].unk_1C = 0;
        func_080B9828(core, index);
        core->slots[index].unk_2F = 0;
        core->slots[index].unk_2C[1] = 0;
        core->slots[index].unk_2C[2] = 1;
        core->music_player_3.Start(0xB5);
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
            core->slots[0].flags = 3;
            ResolveIndexedResourceHandle(core->handles_91C[1].Get(), 2);
            core->slots[1].presentation.effect_active = 1;
            core->slots[1].flags = 5;
        } else {
            core->slots[0].flags = 5;
            ResolveIndexedResourceHandle(core->handles_91C[0].Get(), 2);
            core->slots[0].presentation.effect_active = 1;
            core->slots[1].flags = 3;
        }
    } else {
        if (roll >= 90) {
            core->slots[0].flags = 3;
            ResolveIndexedResourceHandle(core->handles_91C[1].Get(), 2);
            core->slots[1].presentation.effect_active = 1;
            core->slots[1].flags = 5;
        } else {
            core->slots[0].flags = 5;
            ResolveIndexedResourceHandle(core->handles_91C[0].Get(), 2);
            core->slots[0].presentation.effect_active = 1;
            core->slots[1].flags = 3;
        }
    }
    for (i32 index = 0; index < 2; ++index) {
        if (core->slots[index].flags == 5)
            core->slots[index].unk_2F = 0;
        else
            core->slots[index].unk_2F = 1;
    }
}

extern "C" void func_080B97FC(ChickenFestivalMinigameCore * self, u8 flag)
{
    if (flag != 0)
    {
        self->slots[0].flags = 4;
        self->slots[1].flags = 2;
    }
    else
    {
        self->slots[0].flags = 2;
        self->slots[1].flags = 4;
    }
}

extern "C" void func_080B9828(ChickenFestivalMinigameCore * self, u8 flag)
{
    if (flag)
        self->slots[1].flags = 1;
    else
        self->slots[0].flags = 1;
}

static inline void ResetChickenFestivalParticipantAction(ChickenFestivalMinigameCore * core,
    u32 index)
{
    core->slots[index].unk_24[0] = 0;
    core->slots[index].flags = 0;
    core->slots[index].unk_30 = 1;
    core->slots[index].unk_2C[2] = 0;
    core->slots[index].movement_step = core->default_movement_step;
    core->slots[index].unk_24[1] = core->unk_B59 + 1;
}

extern "C" void UpdateChickenFestivalParticipantAction(ChickenFestivalMinigameCore * core, u8 index)
{
    u8 other = index + 1;
    if (other > 1)
        other = 0;
    if (static_cast<u8>(core->slots[index].unk_1C - 1) <= 58 && core->slots[index].state == 5) {
        if (++core->slots[index].unk_1C > 59) {
            core->slots[index].unk_1C = 0;
            core->music_player_3.Start(AUDIO_SFX_VICTORY);
        }
        return;
    }

    switch (core->slots[index].flags) {
    case 0:
        core->slots[index].unk_30 = 1;
        core->slots[index].unk_2C[2] = 0;
        break;
    case 1:
        if (core->slots[index].unk_24[0] < core->unk_B75) {
            core->slots[index].movement_step = core->unk_B60;
            core->slots[index].state = 1;
        } else
            ResetChickenFestivalParticipantAction(core, index);
        break;
    case 2:
        if (core->slots[index].unk_24[0] < core->unk_B74 - 60) {
            core->slots[index].movement_step = core->unk_B62;
            core->slots[index].state = 1;
        } else
            ResetChickenFestivalParticipantAction(core, index);
        break;
    case 3:
        if (core->slots[index].unk_24[0] < 60) {
            core->slots[index].state = 5;
            core->slots[index].unk_1C = 1;
            core->slots[index].unk_24[0] = 60;
        } else if (core->slots[index].unk_24[0] < core->unk_B76) {
            core->slots[index].movement_step = core->unk_B64;
            core->slots[index].state = 1;
        } else
            ResetChickenFestivalParticipantAction(core, index);
        break;
    case 4:
        if (core->slots[index].unk_24[0] < 60) {
            if (core->slots[index].unk_24[0] == 0) {
                if (core->slots[index].state <= 1)
                    core->slots[index].movement_step = core->unk_B66;
                if (core->slots[index].state == 2 || core->slots[index].state == 4)
                    core->slots[index].movement_step = core->unk_B64;
            }
            core->slots[index].state = 3;
        } else if (core->slots[index].unk_24[0] < core->unk_B74) {
            if (core->slots[index].unk_24[0] == 60)
                core->slots[index].direction = core->slots[other].direction;
            core->slots[index].state = 1;
        } else {
            core->slots[index].presentation.effect_active = 0;
            ResetChickenFestivalParticipantAction(core, index);
        }
        break;
    case 5:
        if (core->slots[index].unk_24[0] < 30)
            core->slots[index].state = 3;
        else if (core->slots[index].unk_24[0] < core->unk_B77 - 60) {
            if (core->slots[index].unk_24[0] == 30)
                core->slots[index].direction = core->slots[other].direction;
            core->slots[index].movement_step = core->unk_B68;
            core->slots[index].state = 1;
        } else {
            core->slots[index].presentation.effect_active = 0;
            ResetChickenFestivalParticipantAction(core, index);
        }
        break;
    }
    ++core->slots[index].unk_24[0];
}

void ChickenFestivalMinigameCore::UpdateParticipantSlots()
{
    for (u32 index = 0; index < 2; ++index) {
        switch (slots[index].state) {
        case 1:
            slots[index].Move();
            break;
        case 2:
            func_080BA1F4(&slots[index]);
            break;
        case 4:
            func_080BA1F8(&slots[index]);
            break;
        case 0:
            func_080BA1FC(&slots[index]);
            break;
        case 3:
            func_080BA200(&slots[index]);
            break;
        case 5:
            UpdateChickenFestivalState5Offset(&slots[index]);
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
            case 0:
                if (roll >= 90 && roll <= 94)
                    // Give the facing pointer priority over the new direction in Thumb code.
                    THUMB_REGISTER_SCOPE(9, direction = core->slots[index].direction + 3);
                else if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case 1:
                if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 2;
                else if (roll <= 89)
                    direction = core->slots[index].direction + 1;
                break;
            case 2:
                if (roll >= 90 && roll <= 94)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                else
                    direction = core->slots[index].direction + 2;
                break;
            case 3:
                if (roll >= 95 && roll <= 99)
                    direction = core->slots[index].direction + 2;
                else if (roll <= 89)
                    direction = core->slots[index].direction + 3;
                break;
            }
        } else {
            i32 roll = RandomChickenFestivalChoice(100);
            switch (static_cast<i32>(core->GetRelativeTargetDirection(index, target))) {
            case 0:
                if (roll >= 75 && roll <= 79)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 80 && roll <= 89)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 90 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case 1:
                if (roll >= 10 && roll <= 19)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 20 && roll <= 24)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 25 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case 2:
                if (roll >= 5 && roll <= 79)
                    direction = core->slots[index].direction + 2;
                else if (roll >= 80 && roll <= 89)
                    direction = core->slots[index].direction + 3;
                else if (roll >= 90 && roll <= 99)
                    direction = core->slots[index].direction + 1;
                break;
            case 3:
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
                    if (core->slots[0].state <= 1) {
                        core->slots[0].unk_30 = 0;
                        core->slots[0].unk_1C = 0;
                        core->slots[0].unk_2C[1] = 1;
                        core->slots[0].state = 5;
                        core->music_player_2.Start(AUDIO_SFX_CHICKEN_CLUCK);
                    }
                } else if (index == 1) {
                    if (core->slots[1].state <= 1) {
                        core->slots[1].unk_30 = 0;
                        core->slots[1].unk_1C = 0;
                        core->slots[1].unk_2C[1] = 1;
                        core->slots[1].state = 5;
                        core->music_player_2.Start(AUDIO_SFX_CHICKEN_CLUCK);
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
                core->slots[index].state = 1;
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
        case 0:
            direction = core->slots[index].direction;
            break;
        case 4:
            if (choice <= 0)
                break;
        case 1:
            direction = core->slots[index].direction + 1;
            break;
        case 5:
            if (choice > 0) {
                direction = core->slots[index].direction + 1;
                break;
            }
        case 2:
            direction = core->slots[index].direction + 2;
            break;
        case 6:
            if (choice <= 0) {
                direction = core->slots[index].direction + 2;
                break;
            }
        case 3:
            direction = core->slots[index].direction + 3;
            break;
        case 7:
            if (choice > 0)
                direction = core->slots[index].direction + 3;
            break;
        }
    }

    if (direction > ChickenFestivalSlot::DIRECTION_LEFT)
        direction -= 4;
    core->slots[index].direction = direction;
    core->slots[index].state = 0;
}

void ChickenFestivalMinigameCore::SetSlotState2(u8 index)
{
    slots[index].state = 2;
    u32 choice = (static_cast<u32>(rand()) & 0xFFFF) >> 14;
    slots[index].direction = choice;
}

void ChickenFestivalMinigameCore::SetSlotState4(u8 index)
{
    slots[index].state = 4;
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
        if (slot->unk_2F) {
            if (roll < 30)
                slot->action_choice = 0;
            else if (roll < 45)
                slot->action_choice = 1;
            else if (roll < 60)
                slot->action_choice = 2;
            else
                slot->action_choice = 3;
        } else {
            if (roll < 35)
                slot->action_choice = 0;
            else if (roll < 55)
                slot->action_choice = 1;
            else if (roll < 75)
                slot->action_choice = 2;
            else
                slot->action_choice = 3;
        }
    } else if (static_cast<u8>(affection - 81) <= 159) {
        if (slot->unk_2F) {
            if (roll < 35)
                slot->action_choice = 0;
            else if (roll < 45)
                slot->action_choice = 1;
            else if (roll < 55)
                slot->action_choice = 2;
            else
                slot->action_choice = 3;
        } else {
            if (roll < 40)
                slot->action_choice = 0;
            else if (roll < 55)
                slot->action_choice = 1;
            else if (roll < 70)
                slot->action_choice = 2;
            else
                slot->action_choice = 3;
        }
    } else if (slot->affection > 240) {
        if (slot->unk_2F) {
            if (roll < 40)
                slot->action_choice = 0;
            else if (roll < 45)
                slot->action_choice = 1;
            else if (roll < 50)
                slot->action_choice = 2;
            else
                slot->action_choice = 3;
        } else {
            if (roll < 45)
                slot->action_choice = 0;
            else if (roll < 55)
                slot->action_choice = 1;
            else if (roll < 65)
                slot->action_choice = 2;
            else
                slot->action_choice = 3;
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

// Anonymous four-byte stubs reached from the minigame phase dispatch. The JP
// object keeps them as bare returns; the dispatch already holds the receiver
// in r0, so an unused parameter reproduces the same entry.
extern "C" void func_080BA1F4(void * self)
{
}

extern "C" void func_080BA1F8(void * self)
{
}

extern "C" void func_080BA1FC(void * self)
{
}

extern "C" void func_080BA200(void * self)
{
}

extern "C" void UpdateChickenFestivalState5Offset(ChickenFestivalSlot * slot)
{
    if (slot->unk_1C == 0 || slot->unk_1C == 1)
        slot->sprite_y_q8 = slot->position.y;
    else if (slot->unk_1C == 2)
        slot->sprite_y_q8 = slot->position.y;
    else if (slot->unk_1C == 9)
        slot->sprite_y_q8 = slot->position.y - 0x350;
    else if (slot->unk_1C == 19)
        slot->sprite_y_q8 = slot->position.y - 0x600;
    else if (slot->unk_1C == 29)
        slot->sprite_y_q8 = slot->position.y - 0x800;
    else if (slot->unk_1C == 39)
        slot->sprite_y_q8 = slot->position.y - 0x600;
    else if (slot->unk_1C == 49)
        slot->sprite_y_q8 = slot->position.y - 0x350;
    else if (slot->unk_1C == 57)
        slot->sprite_y_q8 = slot->position.y;
    else if (slot->unk_1C > 57)
        slot->sprite_y_q8 = slot->position.y;
}

extern "C" void func_080BA284(ChickenFestivalMinigameCore * self)
{
    for (i32 i = 0; i <= 1; i++)
    {
        if (self->slots[i].unk_2C[0] == 0)
            continue;

        self->round_sprite_frames[i] = 2;

        if (++self->slots[i].unk_26 > 0x3C)
        {
            self->round_sprite_frames[i] = 1;
            self->slots[i].unk_2C[0] = 0;
            self->slots[i].unk_26 = 0;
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
    HardwareMusicPlayerSlot * music = &core->music_player_1;
    switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music))
    {
    case 0:
        if (core->unk_B33[1])
            core->phase = 2;
        else
        {
            if (core->unk_B3B[1] == 3 && core->unk_B3B[0] <= 179)
                break;
            OpenUiWindow(core->ui_state.Get());
        }
        break;
    case 3:
        switch (previous_state)
        {
        default:
            CloseUiWindow(core->ui_state.Get());
            break;
        case 1:
            if (core->unk_B3B[1] == 4 && core->slots[0].ring_boundary_result > 0)
                core->ui_state->DisableResume();
            if (core->unk_B3B[1] == 5 && core->slots[0].ring_boundary_result == 0)
                core->ui_state->DisableResume();
            ShowChickenFestivalInstruction(core, core->unk_B3B[1]);
            break;
        case 4:
        case 5:
            ++core->unk_B3B[1];
            if (core->unk_B3B[1] == 6)
                SetUiWindowPromptChoices(core->ui_state.Get(),
                    gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandQuestion,
                    gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandYes,
#if defined(REGION_JP)
                    gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes,
#elif defined(REGION_US)
                    gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandAgain,
#endif
                    nullptr, nullptr, nullptr);
            break;
        case 6:
            switch (core->ui_state->GetChoiceResult())
            {
            case 1:
                switch (core->round_index)
                {
                case 0:
                    SetUiWindowText(core->ui_state.Get(), round_one);
                    break;
                case 1:
                    SetUiWindowText(core->ui_state.Get(), semifinals);
                    break;
                case 2:
                    SetUiWindowText(core->ui_state.Get(), finals);
                    break;
                }
                core->ui_state->DisableResume();
                timer = 0;
                break;
            case 2:
                core->unk_B3B[1] = 1;
                core->unk_B33[0] = 1;
                break;
            }
            break;
        }
        // Continue the inter-round timing even when no instruction changed.
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        if (timer <= 119)
            ++timer;
        if (timer == 120)
        {
            core->match_sprite_frame = 1;
            timer = 122;
            core->ui_state->EnableResume();
            SetUiWindowText(core->ui_state.Get(), start);
            core->ui_state->DisableResume();
        }
        if (static_cast<u32>(timer - 122) <= 89)
            ++timer;
        if (timer == 212)
        {
            core->match_sprite_frame = 0;
            timer = 121;
            core->ui_state->EnableResume();
            CloseUiWindow(core->ui_state.Get());
            core->unk_B33[0] = 0;
            core->unk_B33[1] = 1;
        }
        break;
    }
    UpdateChickenFestivalInstructionDemo(core);
    return timer;
}

void ShowChickenFestivalInstruction(ChickenFestivalMinigameCore * core, u32 instruction)
{
    switch (instruction) {
    case 1:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_Introduction);
        break;
    case 2:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_Rules);
        break;
    case 3:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_Encouragement);
        break;
    case 4:
        SetUiWindowText(core->ui_state.Get(),
            gText_HarvestSpriteMiniGame_ChickenFestival_CautionAtRingEdge);
        break;
    case 5:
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

    self->music_player_4.Start(0xB8);

    if (self->paused != 0)
    {
        self->paused = 0;

        self->handles_7A4[0]->SetScrollDelta(0x100);
        self->handles_7A4[1]->SetScrollDelta(0x100);

        self->handles_87C[0]->SetScrollDelta(0x100);
        self->handles_87C[1]->SetScrollDelta(0x100);

        self->handles_91C[0]->SetScrollDelta(0x100);
        self->handles_91C[1]->SetScrollDelta(0x100);
    }
    else
    {
        self->handles_7A4[0]->SetScrollDelta(0);
        self->handles_7A4[1]->SetScrollDelta(0);

        self->handles_87C[0]->SetScrollDelta(0);
        self->handles_87C[1]->SetScrollDelta(0);

        self->handles_91C[0]->SetScrollDelta(0);
        self->handles_91C[1]->SetScrollDelta(0);

        self->paused = 1;
    }
}

extern "C" void UpdateChickenFestivalRoundInput(ChickenFestivalMinigameCore * self)
{
    u32 const keys = GetHardwareRepeatedKeys(&self->state);

    if (self->slots[0].unk_30 == 1 && (keys & 1) != 0)
    {
        self->slots[0].unk_2C[0] = 1;

        if (self->slots[0].state <= 1)
        {
            self->slots[0].unk_30 = 0;
            self->slots[0].unk_1C = 0;
            self->slots[0].unk_2C[1] = 1;
            self->slots[0].state = 5;

            self->music_player_2.Start(0xCC);
        }
    }

    if (self->slots[1].unk_30 == 1)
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

        self->phase = 3;
        self->round_sprite_frames[0] = 0;
        self->round_sprite_frames[1] = 3;
        self->match_sprite_frame = 1;
    }
    else if (self->slots[1].ring_boundary_result < 0)
    {
        if ((self->slots[0].position.y >> 8) <= 0x47)
        {
            self->slots[1].sprite_priority = 2;
        }

        self->slots[1].position.y += 0x300;

        self->phase = 3;
        self->round_sprite_frames[1] = 1;
        self->round_sprite_frames[0] = 3;
        self->match_sprite_frame = 1;
    }
}

enum {
    ArenaTilesPerDecoration = 15,
    ArenaSecondRow = 5 * ArenaTilesPerDecoration,
    ArenaMatchBanner = 7 * ArenaTilesPerDecoration,
};

extern "C" void DrawChickenFestivalCachedArenaSprites(ChickenFestivalMinigameCore * core,
                                                      u32 first_tile)
{
    // Binding the tile offsets and transfer sizes by reference preserves the Thumb spill order.
    DmaTransferDescriptor transfer;
    for (u32 i = 0; i < 5; ++i) {
        u32 const & tile = i * ArenaTilesPerDecoration + first_tile;
        core->parameters_7C8[i]->tile_offset = tile;
    }

    u32 second = 0;
    u32 banner_tile = first_tile + ArenaMatchBanner;
    for (; second < 2; ++second) {
        u32 const & tile = second * ArenaTilesPerDecoration + first_tile + ArenaSecondRow;
        core->parameters_884[second]->tile_offset = tile;
    }
    core->sprite_8CC_parameters->tile_offset = banner_tile;

    for (u32 i = 0; i < 5; ++i) {
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            // Form the group stride before adding the tile field, then release the scratch address.
            u32 const & stride = i * sizeof(core->groups_7DC[0]);
            uptr entry = stride + reinterpret_cast<uptr>(core);
            IndexedResourceTileUnit const * tiles =
                reinterpret_cast<IndexedResourceTileRange *>(
                    entry + offsetof(ChickenFestivalMinigameCore, groups_7DC[0].tiles))
                    ->data;
            entry = 0;
            u32 const & tile = i * ArenaTilesPerDecoration + first_tile;
            u32 const & bytes = core->groups_7DC[i].tiles.GetByteCount();
            TransferChickenGraphics(queue, transfer, tiles, tile, OBJ_VRAM_TILES, bytes);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->groups_7DC[i].sprites.Data(),
            core->groups_7DC[i].sprites.Count(), core->parameters_7C8[i].Get());
    }

    for (u32 i = 0; i < 2; ++i) {
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileUnit const * tiles = core->groups_88C[i].tiles.GetData();
            u32 const & bytes = core->groups_88C[i].tiles.GetByteCount();
            // Scale the second row's tile index before adding the VRAM base.
            uptr destination = i * ArenaTilesPerDecoration + first_tile;
            destination = (destination + ArenaSecondRow) * TILE_SIZE_4BPP + OBJ_VRAM0;
            transfer.SetCopy(tiles, reinterpret_cast<void *>(destination), bytes);
            queue->Append<true>(transfer);
        }
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        DrawIndexedResourceSprites(buffer, core->groups_88C[i].sprites.Data(),
            core->groups_88C[i].sprites.Count(), core->parameters_884[i].Get());
    }

    TransferChickenGraphics(
        GetHardwareDmaQueue(&core->state), transfer, core->sprite_8CC_group.tiles.GetData(), first_tile,
        OBJ_VRAM_TILES + ArenaMatchBanner, core->sprite_8CC_group.tiles.GetByteCount());
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    DrawIndexedResourceSprites(buffer, core->sprite_8CC_group.sprites.Data(),
        core->sprite_8CC_group.sprites.Count(), core->sprite_8CC_parameters.Get());
}

// Select the arena sprites for the current outfit.
asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global LoadChickenFestivalArenaSprites\n"
    "    .type LoadChickenFestivalArenaSprites, %function\n"
    "    .thumb_func\n"
    "LoadChickenFestivalArenaSprites:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x120\n"
    "    mov sb, r0\n"
    "    str r1, [sp, #0xc0]\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord0\n"
    "    mov r0, sp\n"
    "    movs r2, #0x40\n"
    "    bl memcpy\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0xc4]\n"
    "    mov r1, sp\n"
    "    adds r1, #4\n"
    "    str r1, [sp, #0xd0]\n"
    "    mov r2, sp\n"
    "    adds r2, #0x40\n"
    "    str r2, [sp, #0xe8]\n"
    "    ldr r3, [sp, #0xc0]\n"
    "    str r3, [sp, #0x114]\n"
    "    mov sl, sb\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord1\n"
    "    add r4, sb\n"
    "    mov r8, r4\n"
    ".LLoadChickenFestivalArenaSprites_54:\n"
    "    movs r0, #0x14\n"
    "    bl __builtin_new\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord2\n"
    "    add r1, sb\n"
    "    ldr r1, [r1]\n"
    "    movs r2, #0\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0xc4]\n"
    "    lsls r6, r5, #2\n"
    "    mov r7, r8\n"
    "    ldr r0, [r7]\n"
    "    cmp r4, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_94\n"
    "    bl __builtin_delete\n"
    ".LLoadChickenFestivalArenaSprites_94:\n"
    "    mov r0, r8\n"
    "    str r4, [r0]\n"
    "    movs r0, #0x1c\n"
    "    bl __builtin_new\n"
    "    adds r4, r0, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r4]\n"
    "    strh r0, [r4, #2]\n"
    "    strh r0, [r4, #4]\n"
    "    strh r0, [r4, #6]\n"
    "    strh r0, [r4, #8]\n"
    "    str r0, [r4, #0xc]\n"
    "    movs r1, #0\n"
    "    strb r1, [r4, #0x10]\n"
    "    strb r1, [r4, #0x11]\n"
    "    str r0, [r4, #0x14]\n"
    "    strb r1, [r4, #0x18]\n"
    "    mov r2, sb\n"
    "    adds r5, r6, r2\n"
    "    movs r7, #0xf9\n"
    "    lsls r7, r7, #3\n"
    "    adds r5, r5, r7\n"
    "    ldr r0, [r5]\n"
    "    cmp r4, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_150\n"
    "    bl __builtin_delete\n"
    ".LLoadChickenFestivalArenaSprites_150:\n"
    "    str r4, [r5]\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord1\n"
    "    add r0, sl\n"
    "    ldr r4, [r0]\n"
    "    mov r0, sb\n"
    "    movs r1, #0\n"
    "    ldr r2, [sp, #0xc4]\n"
    "    movs r3, #0\n"
    "    bl GetSpriteAnimationIndex__C27ChickenFestivalMinigameCoreiUiUi\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    mov r3, sb\n"
    "    adds r0, r6, r3\n"
    "    adds r0, r0, r7\n"
    "    ldr r0, [r0]\n"
    "    add r4, sp, #0x114\n"
    "    ldrh r4, [r4]\n"
    "    strh r4, [r0, #6]\n"
    "    adds r0, r6, r3\n"
    "    adds r0, r0, r7\n"
    "    ldr r5, [r0]\n"
    "    ldr r0, [sp, #0xc4]\n"
    "    lsls r4, r0, #3\n"
    "    adds r0, r4, r3\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord3\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r5, #4]\n"
    "    mov r2, sb\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r1, [r0]\n"
    "    movs r0, #1\n"
    "    strh r0, [r1, #8]\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #1\n"
    "    strb r3, [r0, #0x18]\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r1, [r0]\n"
    "    mov r5, sp\n"
    "    adds r0, r5, r4\n"
    "    ldr r0, [r0]\n"
    "    strh r0, [r1]\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r1, [r0]\n"
    "    ldr r7, [sp, #0xd0]\n"
    "    adds r4, r7, r4\n"
    "    ldr r0, [r4]\n"
    "    strh r0, [r1, #2]\n"
    "    ldr r0, [sp, #0x114]\n"
    "    adds r0, #0xf\n"
    "    str r0, [sp, #0x114]\n"
    "    movs r1, #4\n"
    "    add sl, r1\n"
    "    add r8, r1\n"
    "    ldr r2, [sp, #0xc4]\n"
    "    adds r2, #1\n"
    "    str r2, [sp, #0xc4]\n"
    "    cmp r2, #4\n"
    "    ble .LLoadChickenFestivalArenaSprites_54\n"
    "    movs r3, #0\n"
    "    str r3, [sp, #0xc4]\n"
    "    ldr r4, [sp, #0xc0]\n"
    "    adds r4, #0x69\n"
    "    str r4, [sp, #0xec]\n"
    "    ldr r5, [sp, #0xc0]\n"
    "    lsls r5, r5, #5\n"
    "    str r5, [sp, #0xe0]\n"
    "    adds r7, #0x28\n"
    "    str r7, [sp, #0x104]\n"
    "    mov r0, sp\n"
    "    adds r0, #0x28\n"
    "    str r0, [sp, #0x108]\n"
    "    ldr r1, [sp, #0xc0]\n"
    "    adds r1, #0x4b\n"
    "    str r1, [sp, #0x10c]\n"
    "    mov r2, sb\n"
    "    str r2, [sp, #0x110]\n"
    "    ldr r3, .LLoadChickenFestivalArenaSpritesWord4\n"
    "    add r3, sb\n"
    "    mov sl, r3\n"
    ".LLoadChickenFestivalArenaSprites_334:\n"
    "    movs r0, #0x14\n"
    "    bl __builtin_new\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord2\n"
    "    add r1, sb\n"
    "    ldr r1, [r1]\n"
    "    movs r2, #0\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0xc4]\n"
    "    lsls r6, r5, #2\n"
    "    mov r7, sl\n"
    "    ldr r0, [r7]\n"
    "    cmp r4, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_374\n"
    "    bl __builtin_delete\n"
    ".LLoadChickenFestivalArenaSprites_374:\n"
    "    mov r0, sl\n"
    "    str r4, [r0]\n"
    "    movs r0, #0x1c\n"
    "    bl __builtin_new\n"
    "    adds r4, r0, #0\n"
    "    movs r1, #0\n"
    "    mov r8, r1\n"
    "    mov r2, r8\n"
    "    strh r2, [r4]\n"
    "    strh r2, [r4, #2]\n"
    "    strh r2, [r4, #4]\n"
    "    strh r2, [r4, #6]\n"
    "    strh r2, [r4, #8]\n"
    "    mov r3, r8\n"
    "    str r3, [r4, #0xc]\n"
    "    movs r5, #0\n"
    "    strb r5, [r4, #0x10]\n"
    "    strb r5, [r4, #0x11]\n"
    "    str r3, [r4, #0x14]\n"
    "    strb r5, [r4, #0x18]\n"
    "    mov r7, sb\n"
    "    adds r5, r6, r7\n"
    "    ldr r7, .LLoadChickenFestivalArenaSpritesWord5\n"
    "    adds r5, r5, r7\n"
    "    ldr r0, [r5]\n"
    "    cmp r4, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_434\n"
    "    bl __builtin_delete\n"
    ".LLoadChickenFestivalArenaSprites_434:\n"
    "    str r4, [r5]\n"
    "    ldr r1, [sp, #0x110]\n"
    "    ldr r2, .LLoadChickenFestivalArenaSpritesWord4\n"
    "    adds r0, r1, r2\n"
    "    ldr r4, [r0]\n"
    "    movs r0, #0xb4\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sb\n"
    "    adds r0, r0, r6\n"
    "    ldr r3, [r0]\n"
    "    mov r0, sb\n"
    "    movs r1, #1\n"
    "    ldr r2, [sp, #0xc4]\n"
    "    bl GetSpriteAnimationIndex__C27ChickenFestivalMinigameCoreiUiUi\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    mov r3, sb\n"
    "    adds r0, r6, r3\n"
    "    adds r0, r0, r7\n"
    "    ldr r0, [r0]\n"
    "    add r4, sp, #0x10c\n"
    "    ldrh r4, [r4]\n"
    "    strh r4, [r0, #6]\n"
    "    adds r0, r6, r3\n"
    "    adds r0, r0, r7\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [sp, #0xc4]\n"
    "    lsls r0, r5, #3\n"
    "    add r0, sb\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord6\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r4, #4]\n"
    "    mov r2, sb\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r0, [r0]\n"
    "    movs r3, #1\n"
    "    strh r3, [r0, #8]\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r0, [r0]\n"
    "    movs r4, #1\n"
    "    strb r4, [r0, #0x18]\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r1, [r0]\n"
    "    ldr r5, [sp, #0x108]\n"
    "    ldr r0, [r5]\n"
    "    strh r0, [r1]\n"
    "    adds r0, r6, r2\n"
    "    adds r0, r0, r7\n"
    "    ldr r1, [r0]\n"
    "    ldr r7, [sp, #0x104]\n"
    "    ldr r0, [r7]\n"
    "    strh r0, [r1, #2]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #8\n"
    "    str r0, [sp, #0x104]\n"
    "    adds r5, #8\n"
    "    str r5, [sp, #0x108]\n"
    "    ldr r1, [sp, #0x10c]\n"
    "    adds r1, #0xf\n"
    "    str r1, [sp, #0x10c]\n"
    "    ldr r2, [sp, #0x110]\n"
    "    adds r2, #4\n"
    "    str r2, [sp, #0x110]\n"
    "    movs r3, #4\n"
    "    add sl, r3\n"
    "    ldr r4, [sp, #0xc4]\n"
    "    adds r4, #1\n"
    "    str r4, [sp, #0xc4]\n"
    "    cmp r4, #1\n"
    "    bgt .LLoadChickenFestivalArenaSprites_598\n"
    "    b .LLoadChickenFestivalArenaSprites_334\n"
    ".LLoadChickenFestivalArenaSprites_598:\n"
    "    movs r0, #0x14\n"
    "    bl __builtin_new\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord2\n"
    "    add r1, sb\n"
    "    ldr r1, [r1]\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    movs r2, #0\n"
    "    bl __21IndexedResourceHandleP23IndexedResourceProviderUii\n"
    "    adds r5, r0, #0\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord7\n"
    "    add r4, sb\n"
    "    ldr r0, [r4]\n"
    "    cmp r5, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_636\n"
    "    bl __builtin_delete\n"
    ".LLoadChickenFestivalArenaSprites_636:\n"
    "    str r5, [r4]\n"
    "    movs r0, #0x1c\n"
    "    bl __builtin_new\n"
    "    adds r5, r0, #0\n"
    "    movs r0, #0\n"
    "    mov r7, r8\n"
    "    strh r7, [r5]\n"
    "    mov r1, r8\n"
    "    strh r1, [r5, #2]\n"
    "    strh r1, [r5, #4]\n"
    "    strh r1, [r5, #6]\n"
    "    strh r1, [r5, #8]\n"
    "    mov r2, r8\n"
    "    str r2, [r5, #0xc]\n"
    "    strb r0, [r5, #0x10]\n"
    "    strb r0, [r5, #0x11]\n"
    "    str r2, [r5, #0x14]\n"
    "    strb r0, [r5, #0x18]\n"
    "    movs r6, #0x8d\n"
    "    lsls r6, r6, #4\n"
    "    add r6, sb\n"
    "    ldr r0, [r6]\n"
    "    cmp r5, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_690\n"
    "    bl __builtin_delete\n"
    ".LLoadChickenFestivalArenaSprites_690:\n"
    "    str r5, [r6]\n"
    "    ldr r4, [r4]\n"
    "    movs r0, #0xb5\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sb\n"
    "    ldr r3, [r0]\n"
    "    mov r0, sb\n"
    "    movs r1, #2\n"
    "    movs r2, #0\n"
    "    bl GetSpriteAnimationIndex__C27ChickenFestivalMinigameCoreiUiUi\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r0, [r6]\n"
    "    add r3, sp, #0xec\n"
    "    ldrh r3, [r3]\n"
    "    strh r3, [r0, #6]\n"
    "    ldr r4, [r6]\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord8\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r4, #4]\n"
    "    ldr r0, [r6]\n"
    "    movs r1, #1\n"
    "    strh r1, [r0, #8]\n"
    "    ldr r0, [r6]\n"
    "    strb r1, [r0, #0x18]\n"
    "    ldr r1, [r6]\n"
    "    ldr r0, [sp, #0x38]\n"
    "    strh r0, [r1]\n"
    "    ldr r1, [r6]\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    strh r0, [r1, #2]\n"
    "    movs r4, #0\n"
    "    str r4, [sp, #0xc4]\n"
    "    ldr r5, [sp, #0xe8]\n"
    "    str r5, [sp, #0xc8]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #0xf0]\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord3\n"
    "    add r0, sb\n"
    "    str r0, [sp, #0xf4]\n"
    "    ldr r1, [sp, #0xc0]\n"
    "    lsls r0, r1, #5\n"
    "    ldr r2, .LLoadChickenFestivalArenaSpritesWord9\n"
    "    adds r2, r0, r2\n"
    "    str r2, [sp, #0xf8]\n"
    "    ldr r3, .LLoadChickenFestivalArenaSpritesWord1\n"
    "    add r3, sb\n"
    "    str r3, [sp, #0xfc]\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord10\n"
    "    add r4, sb\n"
    "    str r4, [sp, #0x100]\n"
    ".LLoadChickenFestivalArenaSprites_808:\n"
    "    ldr r5, [sp, #0xfc]\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0xc8]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldr r1, [sp, #0x100]\n"
    "    ldr r0, [sp, #0xc8]\n"
    "    ldm r0!, {r2, r3, r7}\n"
    "    stm r1!, {r2, r3, r7}\n"
    "    ldm r0!, {r4, r5, r7}\n"
    "    stm r1!, {r4, r5, r7}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r2, r0, #0\n"
    "    ldr r4, [sp, #0x100]\n"
    "    ldr r0, [r4, #8]\n"
    "    adds r1, r0, #0\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_882\n"
    "    ldrh r3, [r4, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_882:\n"
    "    adds r6, r2, #0\n"
    "    ldr r0, [sp, #0xc8]\n"
    "    ldr r2, [sp, #0xf8]\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r5, [sp, #0xc8]\n"
    "    mov sl, r5\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_972\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_920\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_920:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LLoadChickenFestivalArenaSprites_1170\n"
    ".LLoadChickenFestivalArenaSpritesWord0:\n"
    "    .word gChickenFestivalArenaDecorationPositions\n"
    ".LLoadChickenFestivalArenaSpritesWord1:\n"
    "    .word 0x7b4\n"
    ".LLoadChickenFestivalArenaSpritesWord2:\n"
    "    .word 0x77c\n"
    ".LLoadChickenFestivalArenaSpritesWord3:\n"
    "    .word 0x73c\n"
    ".LLoadChickenFestivalArenaSpritesWord4:\n"
    "    .word 0x87c\n"
    ".LLoadChickenFestivalArenaSpritesWord5:\n"
    "    .word 0x884\n"
    ".LLoadChickenFestivalArenaSpritesWord6:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord7:\n"
    "    .word 0x8cc\n"
    ".LLoadChickenFestivalArenaSpritesWord8:\n"
    "    .word 0x774\n"
    ".LLoadChickenFestivalArenaSpritesWord9:\n"
    "    .word 0x6010000\n"
    ".LLoadChickenFestivalArenaSpritesWord10:\n"
    "    .word 0x7dc\n"
    ".LLoadChickenFestivalArenaSprites_972:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x64]\n"
    "    ldr r0, [r6]\n"
    "    adds r4, r1, #0\n"
    "    subs r0, r4, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x60]\n"
    "    add r1, sp, #0x64\n"
    "    add r0, sp, #0x60\n"
    "    cmp r4, #1\n"
    "    bhs .LLoadChickenFestivalArenaSprites_998\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_998:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1028\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1032\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_1032\n"
    ".LLoadChickenFestivalArenaSprites_1028:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_1032:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r5, [sp, #0x118]\n"
    "    cmp r2, r5\n"
    "    beq .LLoadChickenFestivalArenaSprites_1072\n"
    ".LLoadChickenFestivalArenaSprites_1046:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1062\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1062:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    bne .LLoadChickenFestivalArenaSprites_1046\n"
    ".LLoadChickenFestivalArenaSprites_1072:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x64]\n"
    "    cmp r0, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_1100\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1096\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1096:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_1134\n"
    ".LLoadChickenFestivalArenaSprites_1100:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1132\n"
    ".LLoadChickenFestivalArenaSprites_1108:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1124\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1124:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1108\n"
    ".LLoadChickenFestivalArenaSprites_1132:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_1134:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_1150\n"
    ".LLoadChickenFestivalArenaSprites_1144:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_1144\n"
    ".LLoadChickenFestivalArenaSprites_1150:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1158\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_1158:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_1170:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [sp, #0xf0]\n"
    "    add r0, sb\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord11\n"
    "    adds r0, r0, r4\n"
    "    ldr r5, [r0]\n"
    "    ldr r0, [sp, #0xf4]\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, [sp, #0xf0]\n"
    "    add r1, sb\n"
    "    adds r1, r1, r4\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1214\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_1214:\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord12\n"
    "    adds r2, r2, r1\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r2, [sp, #0xe8]\n"
    "    mov sl, r2\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1272\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1256\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r3, r4, r5}\n"
    "    stm r0!, {r3, r4, r5}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1256:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LLoadChickenFestivalArenaSprites_1466\n"
    ".LLoadChickenFestivalArenaSpritesWord11:\n"
    "    .word 0x7ec\n"
    ".LLoadChickenFestivalArenaSpritesWord12:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_1272:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x6c]\n"
    "    ldr r0, [r6]\n"
    "    adds r7, r1, #0\n"
    "    subs r0, r7, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x68]\n"
    "    add r1, sp, #0x6c\n"
    "    add r0, sp, #0x68\n"
    "    cmp r4, #1\n"
    "    bhs .LLoadChickenFestivalArenaSprites_1298\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_1298:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1328\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1332\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_1332\n"
    ".LLoadChickenFestivalArenaSprites_1328:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_1332:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    b .LLoadChickenFestivalArenaSprites_1362\n"
    ".LLoadChickenFestivalArenaSprites_1342:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1358\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1358:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    ".LLoadChickenFestivalArenaSprites_1362:\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1342\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x6c]\n"
    "    cmp r0, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_1396\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1392\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1392:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_1430\n"
    ".LLoadChickenFestivalArenaSprites_1396:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1428\n"
    ".LLoadChickenFestivalArenaSprites_1404:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1420\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1420:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1404\n"
    ".LLoadChickenFestivalArenaSprites_1428:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_1430:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_1446\n"
    ".LLoadChickenFestivalArenaSprites_1440:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_1440\n"
    ".LLoadChickenFestivalArenaSprites_1446:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1454\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_1454:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_1466:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0xf0]\n"
    "    add r0, sb\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord13\n"
    "    adds r0, r0, r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r3, [sp, #0xf0]\n"
    "    add r3, sb\n"
    "    adds r3, r3, r1\n"
    "    ldr r0, [r3]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1500\n"
    "    ldrh r2, [r3, #4]\n"
    ".LLoadChickenFestivalArenaSprites_1500:\n"
    "    ldr r0, [sp, #0xfc]\n"
    "    ldr r3, [r0, #0x14]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    "    ldr r1, [sp, #0xf0]\n"
    "    adds r1, #0x20\n"
    "    str r1, [sp, #0xf0]\n"
    "    ldr r2, [sp, #0xf4]\n"
    "    adds r2, #8\n"
    "    str r2, [sp, #0xf4]\n"
    "    ldr r3, [sp, #0xf8]\n"
    "    movs r4, #0xf0\n"
    "    lsls r4, r4, #1\n"
    "    adds r3, r3, r4\n"
    "    str r3, [sp, #0xf8]\n"
    "    ldr r5, [sp, #0xfc]\n"
    "    adds r5, #4\n"
    "    str r5, [sp, #0xfc]\n"
    "    ldr r7, [sp, #0x100]\n"
    "    adds r7, #0x20\n"
    "    str r7, [sp, #0x100]\n"
    "    ldr r0, [sp, #0xc4]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0xc4]\n"
    "    cmp r0, #4\n"
    "    bgt .LLoadChickenFestivalArenaSprites_1558\n"
    "    b .LLoadChickenFestivalArenaSprites_808\n"
    ".LLoadChickenFestivalArenaSprites_1558:\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0xc4]\n"
    "    ldr r2, [sp, #0xe8]\n"
    "    str r2, [sp, #0xcc]\n"
    ".LLoadChickenFestivalArenaSprites_1566:\n"
    "    ldr r3, [sp, #0xc4]\n"
    "    lsls r3, r3, #5\n"
    "    mov r8, r3\n"
    "    mov r5, r8\n"
    "    add r5, sb\n"
    "    ldr r7, .LLoadChickenFestivalArenaSpritesWord14\n"
    "    adds r4, r5, r7\n"
    "    ldr r0, [sp, #0xc4]\n"
    "    lsls r6, r0, #2\n"
    "    mov r1, sb\n"
    "    adds r0, r6, r1\n"
    "    ldr r2, .LLoadChickenFestivalArenaSpritesWord15\n"
    "    adds r0, r0, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0xcc]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldr r0, [sp, #0xcc]\n"
    "    ldm r0!, {r1, r3, r7}\n"
    "    stm r4!, {r1, r3, r7}\n"
    "    ldm r0!, {r2, r3, r7}\n"
    "    stm r4!, {r2, r3, r7}\n"
    "    ldm r0!, {r1, r2}\n"
    "    stm r4!, {r1, r2}\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r2, r0, #0\n"
    "    ldr r3, .LLoadChickenFestivalArenaSpritesWord16\n"
    "    adds r5, r5, r3\n"
    "    ldr r0, [r5]\n"
    "    adds r1, r0, #0\n"
    "    movs r3, #0\n"
    "    str r6, [sp, #0xd8]\n"
    "    mov r4, r8\n"
    "    str r4, [sp, #0xe4]\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1670\n"
    "    ldrh r3, [r5, #4]\n"
    ".LLoadChickenFestivalArenaSprites_1670:\n"
    "    adds r6, r2, #0\n"
    "    ldr r5, [sp, #0xc4]\n"
    "    lsls r0, r5, #4\n"
    "    subs r0, r0, r5\n"
    "    ldr r7, [sp, #0xc0]\n"
    "    adds r2, r0, r7\n"
    "    lsls r0, r2, #5\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord17\n"
    "    adds r2, r0, r4\n"
    "    ldr r0, [sp, #0xcc]\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r5, [sp, #0xcc]\n"
    "    mov sl, r5\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1764\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1722\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1722:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    ldr r4, [sp, #0xc4]\n"
    "    lsls r4, r4, #3\n"
    "    str r4, [sp, #0xdc]\n"
    "    ldr r5, [sp, #0xc4]\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0xd4]\n"
    "    b .LLoadChickenFestivalArenaSprites_1974\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord13:\n"
    "    .word 0x7dc\n"
    ".LLoadChickenFestivalArenaSpritesWord14:\n"
    "    .word 0x88c\n"
    ".LLoadChickenFestivalArenaSpritesWord15:\n"
    "    .word 0x87c\n"
    ".LLoadChickenFestivalArenaSpritesWord16:\n"
    "    .word 0x894\n"
    ".LLoadChickenFestivalArenaSpritesWord17:\n"
    "    .word 0x6010960\n"
    ".LLoadChickenFestivalArenaSprites_1764:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x74]\n"
    "    ldr r0, [r6]\n"
    "    adds r7, r1, #0\n"
    "    subs r0, r7, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x70]\n"
    "    add r1, sp, #0x74\n"
    "    add r0, sp, #0x70\n"
    "    cmp r4, #1\n"
    "    bhs .LLoadChickenFestivalArenaSprites_1790\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_1790:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1820\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1824\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_1824\n"
    ".LLoadChickenFestivalArenaSprites_1820:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_1824:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r0, [sp, #0xc4]\n"
    "    lsls r0, r0, #3\n"
    "    str r0, [sp, #0xdc]\n"
    "    ldr r1, [sp, #0xc4]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0xd4]\n"
    "    ldr r4, [sp, #0x118]\n"
    "    cmp r2, r4\n"
    "    beq .LLoadChickenFestivalArenaSprites_1876\n"
    ".LLoadChickenFestivalArenaSprites_1850:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1866\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1866:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0x118]\n"
    "    cmp r2, r5\n"
    "    bne .LLoadChickenFestivalArenaSprites_1850\n"
    ".LLoadChickenFestivalArenaSprites_1876:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x74]\n"
    "    cmp r0, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_1904\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1900\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1900:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_1938\n"
    ".LLoadChickenFestivalArenaSprites_1904:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1936\n"
    ".LLoadChickenFestivalArenaSprites_1912:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1928\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_1928:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_1912\n"
    ".LLoadChickenFestivalArenaSprites_1936:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_1938:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_1954\n"
    ".LLoadChickenFestivalArenaSprites_1948:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_1948\n"
    ".LLoadChickenFestivalArenaSprites_1954:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_1962\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_1962:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, r8\n"
    "    ldr r1, [sp, #0x11c]\n"
    "    str r1, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_1974:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [sp, #0xe4]\n"
    "    add r0, sb\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord18\n"
    "    adds r0, r0, r4\n"
    "    ldr r5, [r0]\n"
    "    ldr r0, [sp, #0xdc]\n"
    "    add r0, sb\n"
    "    ldr r2, .LLoadChickenFestivalArenaSpritesWord19\n"
    "    adds r0, r0, r2\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, [sp, #0xe4]\n"
    "    add r1, sb\n"
    "    adds r1, r1, r4\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2024\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_2024:\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord20\n"
    "    adds r2, r2, r4\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r5, [sp, #0xe8]\n"
    "    mov sl, r5\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2088\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2066\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r5, #0\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2066:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LLoadChickenFestivalArenaSprites_2286\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord18:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord19:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord20:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_2088:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x7c]\n"
    "    ldr r0, [r6]\n"
    "    adds r4, r1, #0\n"
    "    subs r0, r4, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x78]\n"
    "    add r1, sp, #0x7c\n"
    "    add r0, sp, #0x78\n"
    "    cmp r4, #1\n"
    "    bhs .LLoadChickenFestivalArenaSprites_2114\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_2114:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2144\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2148\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_2148\n"
    ".LLoadChickenFestivalArenaSprites_2144:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_2148:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r5, [sp, #0x118]\n"
    "    cmp r2, r5\n"
    "    beq .LLoadChickenFestivalArenaSprites_2188\n"
    ".LLoadChickenFestivalArenaSprites_2162:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2178\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2178:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    bne .LLoadChickenFestivalArenaSprites_2162\n"
    ".LLoadChickenFestivalArenaSprites_2188:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    cmp r0, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_2216\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2212\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2212:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_2250\n"
    ".LLoadChickenFestivalArenaSprites_2216:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2248\n"
    ".LLoadChickenFestivalArenaSprites_2224:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2240\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2240:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2224\n"
    ".LLoadChickenFestivalArenaSprites_2248:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_2250:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_2266\n"
    ".LLoadChickenFestivalArenaSprites_2260:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_2260\n"
    ".LLoadChickenFestivalArenaSprites_2266:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2274\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_2274:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_2286:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0xe4]\n"
    "    add r0, sb\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord21\n"
    "    adds r0, r0, r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r3, [sp, #0xe4]\n"
    "    add r3, sb\n"
    "    adds r3, r3, r1\n"
    "    ldr r0, [r3]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2320\n"
    "    ldrh r2, [r3, #4]\n"
    ".LLoadChickenFestivalArenaSprites_2320:\n"
    "    ldr r0, [sp, #0xd8]\n"
    "    add r0, sb\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord22\n"
    "    adds r0, r0, r1\n"
    "    ldr r3, [r0]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    "    ldr r2, [sp, #0xd4]\n"
    "    str r2, [sp, #0xc4]\n"
    "    cmp r2, #1\n"
    "    bgt .LLoadChickenFestivalArenaSprites_2348\n"
    "    b .LLoadChickenFestivalArenaSprites_1566\n"
    ".LLoadChickenFestivalArenaSprites_2348:\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord23\n"
    "    add r0, sb\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #5\n"
    "    bls .LLoadChickenFestivalArenaSprites_2360\n"
    "    b .LLoadChickenFestivalArenaSprites_4052\n"
    ".LLoadChickenFestivalArenaSprites_2360:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord24\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord21:\n"
    "    .word 0x88c\n"
    ".LLoadChickenFestivalArenaSpritesWord22:\n"
    "    .word 0x884\n"
    ".LLoadChickenFestivalArenaSpritesWord23:\n"
    "    .word 0xb2e\n"
    ".LLoadChickenFestivalArenaSpritesWord24:\n"
    "    .word .LLoadChickenFestivalArenaSpritesTable2388\n"
    ".LLoadChickenFestivalArenaSpritesTable2388:\n"
    "    .word .LLoadChickenFestivalArenaSprites_2412\n"
    ".LLoadChickenFestivalArenaSpritesCase2392:\n"
    "    .word .LLoadChickenFestivalArenaSprites_2692\n"
    ".LLoadChickenFestivalArenaSpritesCase2396:\n"
    "    .word .LLoadChickenFestivalArenaSprites_2958\n"
    ".LLoadChickenFestivalArenaSpritesCase2400:\n"
    "    .word .LLoadChickenFestivalArenaSprites_3222\n"
    ".LLoadChickenFestivalArenaSpritesCase2404:\n"
    "    .word .LLoadChickenFestivalArenaSprites_3486\n"
    ".LLoadChickenFestivalArenaSpritesCase2408:\n"
    "    .word .LLoadChickenFestivalArenaSprites_3750\n"
    ".LLoadChickenFestivalArenaSprites_2412:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord25\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord26\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2446\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_2446:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord27\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord28\n"
    "    adds r2, r2, r4\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r5, [sp, #0xe8]\n"
    "    mov sl, r5\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2508\n"
    "    cmp r1, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2480\n"
    "    b .LLoadChickenFestivalArenaSprites_3828\n"
    ".LLoadChickenFestivalArenaSprites_2480:\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r5, #0\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    b .LLoadChickenFestivalArenaSprites_3824\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord25:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord26:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord27:\n"
    "    .word gPlayerOutfitBluePalette\n"
    ".LLoadChickenFestivalArenaSpritesWord28:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_2508:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x84\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r4, [sp, #0x118]\n"
    "    subs r0, r4, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x80\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_2536\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_2536:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2566\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2570\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_2570\n"
    ".LLoadChickenFestivalArenaSprites_2566:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_2570:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r5, [sp, #0x118]\n"
    "    cmp r2, r5\n"
    "    beq .LLoadChickenFestivalArenaSprites_2610\n"
    ".LLoadChickenFestivalArenaSprites_2584:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2600\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2600:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    bne .LLoadChickenFestivalArenaSprites_2584\n"
    ".LLoadChickenFestivalArenaSprites_2610:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x84]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_2638\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2634\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2634:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_2672\n"
    ".LLoadChickenFestivalArenaSprites_2638:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2670\n"
    ".LLoadChickenFestivalArenaSprites_2646:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2662\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2662:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2646\n"
    ".LLoadChickenFestivalArenaSprites_2670:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_2672:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_2684\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_2684:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_2684\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_2692:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord29\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord30\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2726\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_2726:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord31\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord32\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov sl, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2756\n"
    "    b .LLoadChickenFestivalArenaSprites_3812\n"
    ".LLoadChickenFestivalArenaSprites_2756:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x8c\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x88\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_2784\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_2784:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2832\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2836\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_2836\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord29:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord30:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord31:\n"
    "    .word gPlayerOutfitPinkPalette\n"
    ".LLoadChickenFestivalArenaSpritesWord32:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_2832:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_2836:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_2876\n"
    ".LLoadChickenFestivalArenaSprites_2850:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2866\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2866:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2850\n"
    ".LLoadChickenFestivalArenaSprites_2876:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x8c]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_2904\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2900\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2900:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_2938\n"
    ".LLoadChickenFestivalArenaSprites_2904:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2936\n"
    ".LLoadChickenFestivalArenaSprites_2912:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2928\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_2928:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_2912\n"
    ".LLoadChickenFestivalArenaSprites_2936:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_2938:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_2950\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_2950:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_2950\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_2958:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord33\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord34\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_2992\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_2992:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord35\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord36\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov sl, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3022\n"
    "    b .LLoadChickenFestivalArenaSprites_3812\n"
    ".LLoadChickenFestivalArenaSprites_3022:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x94\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x90\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_3050\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_3050:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3096\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3100\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_3100\n"
    ".LLoadChickenFestivalArenaSpritesWord33:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord34:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord35:\n"
    "    .word gPlayerOutfitGreenPalette\n"
    ".LLoadChickenFestivalArenaSpritesWord36:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_3096:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_3100:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_3140\n"
    ".LLoadChickenFestivalArenaSprites_3114:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3130\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3130:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3114\n"
    ".LLoadChickenFestivalArenaSprites_3140:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x94]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_3168\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3164\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3164:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_3202\n"
    ".LLoadChickenFestivalArenaSprites_3168:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3200\n"
    ".LLoadChickenFestivalArenaSprites_3176:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3192\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3192:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3176\n"
    ".LLoadChickenFestivalArenaSprites_3200:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_3202:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_3214\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_3214:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_3214\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_3222:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord37\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord38\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3256\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_3256:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord39\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord40\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov sl, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3286\n"
    "    b .LLoadChickenFestivalArenaSprites_3812\n"
    ".LLoadChickenFestivalArenaSprites_3286:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x9c\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x98\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_3314\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_3314:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3360\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3364\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_3364\n"
    ".LLoadChickenFestivalArenaSpritesWord37:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord38:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord39:\n"
    "    .word gPlayerOutfitOrangePalette\n"
    ".LLoadChickenFestivalArenaSpritesWord40:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_3360:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_3364:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_3404\n"
    ".LLoadChickenFestivalArenaSprites_3378:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3394\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3394:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3378\n"
    ".LLoadChickenFestivalArenaSprites_3404:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x9c]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_3432\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3428\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3428:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_3466\n"
    ".LLoadChickenFestivalArenaSprites_3432:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3464\n"
    ".LLoadChickenFestivalArenaSprites_3440:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3456\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3456:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3440\n"
    ".LLoadChickenFestivalArenaSprites_3464:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_3466:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_3478\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_3478:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_3478\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_3486:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord41\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord42\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3520\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_3520:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord43\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord44\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov sl, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3550\n"
    "    b .LLoadChickenFestivalArenaSprites_3812\n"
    ".LLoadChickenFestivalArenaSprites_3550:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xa4\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xa0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_3578\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_3578:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3624\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3628\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_3628\n"
    ".LLoadChickenFestivalArenaSpritesWord41:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord42:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord43:\n"
    "    .word gPlayerOutfitWhitePalette\n"
    ".LLoadChickenFestivalArenaSpritesWord44:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_3624:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_3628:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_3668\n"
    ".LLoadChickenFestivalArenaSprites_3642:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3658\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3658:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3642\n"
    ".LLoadChickenFestivalArenaSprites_3668:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xa4]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_3696\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3692\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3692:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_3730\n"
    ".LLoadChickenFestivalArenaSprites_3696:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3728\n"
    ".LLoadChickenFestivalArenaSprites_3704:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3720\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3720:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3704\n"
    ".LLoadChickenFestivalArenaSprites_3728:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_3730:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_3742\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_3742:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_3742\n"
    "    b .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_3750:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord45\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord46\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3784\n"
    "    ldrh r3, [r1, #4]\n"
    ".LLoadChickenFestivalArenaSprites_3784:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LLoadChickenFestivalArenaSpritesWord47\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord48\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov sl, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3852\n"
    ".LLoadChickenFestivalArenaSprites_3812:\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3828\n"
    "    adds r0, r1, #0\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    ".LLoadChickenFestivalArenaSprites_3824:\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3828:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LLoadChickenFestivalArenaSprites_4052\n"
    ".LLoadChickenFestivalArenaSpritesWord45:\n"
    "    .word 0x764\n"
    ".LLoadChickenFestivalArenaSpritesWord46:\n"
    "    .word 0x89c\n"
    ".LLoadChickenFestivalArenaSpritesWord47:\n"
    "    .word gPlayerOutfitRedPalette\n"
    ".LLoadChickenFestivalArenaSpritesWord48:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_3852:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xac\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xa8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_3880\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_3880:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3910\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3914\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_3914\n"
    ".LLoadChickenFestivalArenaSprites_3910:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_3914:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_3954\n"
    ".LLoadChickenFestivalArenaSprites_3928:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3944\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3944:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3928\n"
    ".LLoadChickenFestivalArenaSprites_3954:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xac]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_3982\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_3978\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_3978:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_4016\n"
    ".LLoadChickenFestivalArenaSprites_3982:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4014\n"
    ".LLoadChickenFestivalArenaSprites_3990:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4006\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4006:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_3990\n"
    ".LLoadChickenFestivalArenaSprites_4014:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_4016:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_4032\n"
    ".LLoadChickenFestivalArenaSprites_4026:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_4026\n"
    ".LLoadChickenFestivalArenaSprites_4032:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4040\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_4040:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_4052:\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord49\n"
    "    add r4, sb\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord50\n"
    "    add r0, sb\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    ldm r0!, {r1, r2, r3}\n"
    "    stm r4!, {r1, r2, r3}\n"
    "    ldm r0!, {r1, r5, r7}\n"
    "    stm r4!, {r1, r5, r7}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r4!, {r2, r3}\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r2, .LLoadChickenFestivalArenaSpritesWord51\n"
    "    add r2, sb\n"
    "    ldr r0, [r2]\n"
    "    adds r1, r0, #0\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4132\n"
    "    ldrh r3, [r2, #4]\n"
    ".LLoadChickenFestivalArenaSprites_4132:\n"
    "    adds r6, r4, #0\n"
    "    ldr r4, [sp, #0xe0]\n"
    "    ldr r5, .LLoadChickenFestivalArenaSpritesWord52\n"
    "    adds r2, r4, r5\n"
    "    ldr r0, [sp, #0xe8]\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r7, [sp, #0xe8]\n"
    "    mov sl, r7\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4200\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4174\n"
    "    adds r0, r1, #0\n"
    "    adds r1, r7, #0\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4174:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LLoadChickenFestivalArenaSprites_4400\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord49:\n"
    "    .word 0x8d4\n"
    ".LLoadChickenFestivalArenaSpritesWord50:\n"
    "    .word 0x8cc\n"
    ".LLoadChickenFestivalArenaSpritesWord51:\n"
    "    .word 0x8dc\n"
    ".LLoadChickenFestivalArenaSpritesWord52:\n"
    "    .word 0x6010d20\n"
    ".LLoadChickenFestivalArenaSprites_4200:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xb4\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xb0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_4228\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_4228:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4258\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_4262\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_4262\n"
    ".LLoadChickenFestivalArenaSprites_4258:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LLoadChickenFestivalArenaSprites_4262:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_4302\n"
    ".LLoadChickenFestivalArenaSprites_4276:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4292\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4292:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_4276\n"
    ".LLoadChickenFestivalArenaSprites_4302:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xb4]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_4330\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4326\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4326:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_4364\n"
    ".LLoadChickenFestivalArenaSprites_4330:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4362\n"
    ".LLoadChickenFestivalArenaSprites_4338:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4354\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4354:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_4338\n"
    ".LLoadChickenFestivalArenaSprites_4362:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_4364:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_4380\n"
    ".LLoadChickenFestivalArenaSprites_4374:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_4374\n"
    ".LLoadChickenFestivalArenaSprites_4380:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4388\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_4388:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_4400:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r4, .LLoadChickenFestivalArenaSpritesWord53\n"
    "    add r4, sb\n"
    "    ldr r7, [r4]\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord54\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r4]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4436\n"
    "    ldrh r3, [r4, #4]\n"
    ".LLoadChickenFestivalArenaSprites_4436:\n"
    "    adds r6, r5, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LLoadChickenFestivalArenaSpritesWord55\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r7, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [sp, #0xe8]\n"
    "    mov r8, r1\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4500\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4480\n"
    "    adds r0, r1, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4480:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LLoadChickenFestivalArenaSprites_4700\n"
    ".LLoadChickenFestivalArenaSpritesWord53:\n"
    "    .word 0x8e4\n"
    ".LLoadChickenFestivalArenaSpritesWord54:\n"
    "    .word 0x774\n"
    ".LLoadChickenFestivalArenaSpritesWord55:\n"
    "    .word 0x5000200\n"
    ".LLoadChickenFestivalArenaSprites_4500:\n"
    "    str r1, [sp, #0x118]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xbc\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r5, [sp, #0x118]\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xb8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LLoadChickenFestivalArenaSprites_4528\n"
    "    adds r0, r1, #0\n"
    ".LLoadChickenFestivalArenaSprites_4528:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4558\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_4562\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LLoadChickenFestivalArenaSprites_4562\n"
    ".LLoadChickenFestivalArenaSprites_4558:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LLoadChickenFestivalArenaSprites_4562:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x11c]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0x118]\n"
    "    cmp r2, r7\n"
    "    beq .LLoadChickenFestivalArenaSprites_4602\n"
    ".LLoadChickenFestivalArenaSprites_4576:\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4592\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4592:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x118]\n"
    "    cmp r2, r0\n"
    "    bne .LLoadChickenFestivalArenaSprites_4576\n"
    ".LLoadChickenFestivalArenaSprites_4602:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xbc]\n"
    "    cmp r1, #1\n"
    "    bne .LLoadChickenFestivalArenaSprites_4630\n"
    "    cmp r5, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4626\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4626:\n"
    "    adds r5, #0x10\n"
    "    b .LLoadChickenFestivalArenaSprites_4664\n"
    ".LLoadChickenFestivalArenaSprites_4630:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4662\n"
    ".LLoadChickenFestivalArenaSprites_4638:\n"
    "    cmp r2, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4654\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LLoadChickenFestivalArenaSprites_4654:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LLoadChickenFestivalArenaSprites_4638\n"
    ".LLoadChickenFestivalArenaSprites_4662:\n"
    "    adds r5, r2, #0\n"
    ".LLoadChickenFestivalArenaSprites_4664:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LLoadChickenFestivalArenaSprites_4680\n"
    ".LLoadChickenFestivalArenaSprites_4674:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LLoadChickenFestivalArenaSprites_4674\n"
    ".LLoadChickenFestivalArenaSprites_4680:\n"
    "    cmp r0, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4688\n"
    "    bl free\n"
    ".LLoadChickenFestivalArenaSprites_4688:\n"
    "    ldr r0, [sp, #0x11c]\n"
    "    add r0, sl\n"
    "    ldr r7, [sp, #0x11c]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LLoadChickenFestivalArenaSprites_4700:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r4, r0, #0\n"
    "    ldr r3, .LLoadChickenFestivalArenaSpritesWord56\n"
    "    add r3, sb\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LLoadChickenFestivalArenaSprites_4724\n"
    "    ldrh r2, [r3, #4]\n"
    ".LLoadChickenFestivalArenaSprites_4724:\n"
    "    movs r0, #0x8d\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sb\n"
    "    ldr r3, [r0]\n"
    "    adds r0, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    "    add sp, #0x120\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    movs r0, r0\n"
    ".LLoadChickenFestivalArenaSpritesWord56:\n"
    "    .word 0x8d4\n"
    "    .size LoadChickenFestivalArenaSprites, . - LoadChickenFestivalArenaSprites\n"
);



u16 ChickenFestivalMinigameCore::GetSpriteAnimationIndex(i32 kind, u32 index, u32 frame) const
{
    u16 animation = 0;
    switch (kind) {
    case 0:
        animation = gUnk_080BB890FirstValues[index];
        break;
    case 1:
        if (index != 0)
            index += round_index;
        animation = gUnk_080BB890TableValues[index][frame];
        break;
    case 2:
        animation = gUnk_080BB890LastValues[frame];
        break;
    }
    return animation;
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global DrawChickenFestivalArenaSprites\n"
    "    .type DrawChickenFestivalArenaSprites, %function\n"
    "    .thumb_func\n"
    "DrawChickenFestivalArenaSprites:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0xb0\n"
    "    mov sb, r0\n"
    "    str r1, [sp, #0x80]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x84]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x94]\n"
    "    ldr r2, .LDrawChickenFestivalArenaSpritesWord0\n"
    "    add r2, sb\n"
    "    str r2, [sp, #0x98]\n"
    "    ldr r3, [sp, #0x80]\n"
    "    str r3, [sp, #0x9c]\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord1\n"
    "    add r4, sb\n"
    "    str r4, [sp, #0xa0]\n"
    "    ldr r5, .LDrawChickenFestivalArenaSpritesWord2\n"
    "    add r5, sb\n"
    "    str r5, [sp, #0xa4]\n"
    ".LDrawChickenFestivalArenaSprites_46:\n"
    "    ldr r7, [sp, #0xa0]\n"
    "    ldr r0, [r7]\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawChickenFestivalArenaSprites_62\n"
    "    b .LDrawChickenFestivalArenaSprites_698\n"
    ".LDrawChickenFestivalArenaSprites_62:\n"
    "    ldr r0, [r7]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sp\n"
    "    mov r1, sp\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    ldr r1, [sp, #0xa4]\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r5, r7}\n"
    "    stm r1!, {r2, r5, r7}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r2, r0, #0\n"
    "    ldr r5, [sp, #0xa4]\n"
    "    ldr r0, [r5, #8]\n"
    "    adds r1, r0, #0\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_134\n"
    "    ldrh r3, [r5, #0xc]\n"
    ".LDrawChickenFestivalArenaSprites_134:\n"
    "    adds r6, r2, #0\n"
    "    ldr r7, [sp, #0x9c]\n"
    "    lsls r2, r7, #5\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord3\n"
    "    adds r2, r2, r0\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_200\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_176\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_176:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LDrawChickenFestivalArenaSprites_398\n"
    ".LDrawChickenFestivalArenaSpritesWord0:\n"
    "    .word 0x73c\n"
    ".LDrawChickenFestivalArenaSpritesWord1:\n"
    "    .word 0x7b4\n"
    ".LDrawChickenFestivalArenaSpritesWord2:\n"
    "    .word 0x7dc\n"
    ".LDrawChickenFestivalArenaSpritesWord3:\n"
    "    .word 0x6010000\n"
    ".LDrawChickenFestivalArenaSprites_200:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x24]\n"
    "    ldr r0, [r6]\n"
    "    adds r5, r1, #0\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x20]\n"
    "    add r1, sp, #0x24\n"
    "    add r0, sp, #0x20\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_226\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_226:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_256\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_260\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_260\n"
    ".LDrawChickenFestivalArenaSprites_256:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_260:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0xa8]\n"
    "    cmp r2, r7\n"
    "    beq .LDrawChickenFestivalArenaSprites_300\n"
    ".LDrawChickenFestivalArenaSprites_274:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_290\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_290:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0xa8]\n"
    "    cmp r2, r0\n"
    "    bne .LDrawChickenFestivalArenaSprites_274\n"
    ".LDrawChickenFestivalArenaSprites_300:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x24]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_328\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_324\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_324:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_362\n"
    ".LDrawChickenFestivalArenaSprites_328:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_360\n"
    ".LDrawChickenFestivalArenaSprites_336:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_352\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_352:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_336\n"
    ".LDrawChickenFestivalArenaSprites_360:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_362:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawChickenFestivalArenaSprites_378\n"
    ".LDrawChickenFestivalArenaSprites_372:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_372\n"
    ".LDrawChickenFestivalArenaSprites_378:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_386\n"
    "    bl free\n"
    ".LDrawChickenFestivalArenaSprites_386:\n"
    "    ldr r0, [sp, #0xac]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0xac]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawChickenFestivalArenaSprites_398:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [sp, #0x94]\n"
    "    add r0, sb\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord4\n"
    "    adds r0, r0, r4\n"
    "    ldr r5, [r0]\n"
    "    ldr r0, [sp, #0x98]\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, [sp, #0x94]\n"
    "    add r1, sb\n"
    "    adds r1, r1, r4\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_442\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_442:\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord5\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sp\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_500\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_482\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_482:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LDrawChickenFestivalArenaSprites_698\n"
    "    movs r0, r0\n"
    ".LDrawChickenFestivalArenaSpritesWord4:\n"
    "    .word 0x7ec\n"
    ".LDrawChickenFestivalArenaSpritesWord5:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_500:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x2c]\n"
    "    ldr r0, [r6]\n"
    "    adds r5, r1, #0\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x28]\n"
    "    add r1, sp, #0x2c\n"
    "    add r0, sp, #0x28\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_526\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_526:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_556\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_560\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_560\n"
    ".LDrawChickenFestivalArenaSprites_556:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_560:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0xa8]\n"
    "    cmp r2, r7\n"
    "    beq .LDrawChickenFestivalArenaSprites_600\n"
    ".LDrawChickenFestivalArenaSprites_574:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_590\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_590:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0xa8]\n"
    "    cmp r2, r0\n"
    "    bne .LDrawChickenFestivalArenaSprites_574\n"
    ".LDrawChickenFestivalArenaSprites_600:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x2c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_628\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_624\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_624:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_662\n"
    ".LDrawChickenFestivalArenaSprites_628:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_660\n"
    ".LDrawChickenFestivalArenaSprites_636:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_652\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_652:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_636\n"
    ".LDrawChickenFestivalArenaSprites_660:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_662:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawChickenFestivalArenaSprites_678\n"
    ".LDrawChickenFestivalArenaSprites_672:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_672\n"
    ".LDrawChickenFestivalArenaSprites_678:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_686\n"
    "    bl free\n"
    ".LDrawChickenFestivalArenaSprites_686:\n"
    "    ldr r0, [sp, #0xac]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0xac]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawChickenFestivalArenaSprites_698:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0x94]\n"
    "    add r0, sb\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord6\n"
    "    adds r0, r0, r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r3, [sp, #0x94]\n"
    "    add r3, sb\n"
    "    adds r3, r3, r1\n"
    "    ldr r0, [r3]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_732\n"
    "    ldrh r2, [r3, #4]\n"
    ".LDrawChickenFestivalArenaSprites_732:\n"
    "    ldr r0, [sp, #0xa0]\n"
    "    ldr r3, [r0, #0x14]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    "    ldr r1, [sp, #0x94]\n"
    "    adds r1, #0x20\n"
    "    str r1, [sp, #0x94]\n"
    "    ldr r2, [sp, #0x98]\n"
    "    adds r2, #8\n"
    "    str r2, [sp, #0x98]\n"
    "    ldr r3, [sp, #0x9c]\n"
    "    adds r3, #0xf\n"
    "    str r3, [sp, #0x9c]\n"
    "    ldr r4, [sp, #0xa0]\n"
    "    adds r4, #4\n"
    "    str r4, [sp, #0xa0]\n"
    "    ldr r5, [sp, #0xa4]\n"
    "    adds r5, #0x20\n"
    "    str r5, [sp, #0xa4]\n"
    "    ldr r7, [sp, #0x84]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x84]\n"
    "    cmp r7, #4\n"
    "    bgt .LDrawChickenFestivalArenaSprites_786\n"
    "    b .LDrawChickenFestivalArenaSprites_46\n"
    ".LDrawChickenFestivalArenaSprites_786:\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x84]\n"
    ".LDrawChickenFestivalArenaSpritesBranch790:\n"
    "    ldr r2, [sp, #0x84]\n"
    "    lsls r1, r2, #2\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord7\n"
    "    add r0, sb\n"
    "    adds r6, r0, r1\n"
    "    movs r0, #0xb4\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sb\n"
    "    adds r5, r0, r1\n"
    "    ldr r0, [r6]\n"
    "    ldr r3, [r5]\n"
    "    str r1, [sp, #0x8c]\n"
    "    cmp r0, r3\n"
    "    beq .LDrawChickenFestivalArenaSprites_852\n"
    "    adds r0, r1, #0\n"
    "    add r0, sb\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord8\n"
    "    adds r0, r0, r4\n"
    "    ldr r4, [r0]\n"
    "    mov r0, sb\n"
    "    movs r1, #1\n"
    "    bl GetSpriteAnimationIndex__C27ChickenFestivalMinigameCoreiUiUi\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r0, [r5]\n"
    "    str r0, [r6]\n"
    ".LDrawChickenFestivalArenaSprites_852:\n"
    "    ldr r0, [sp, #0x8c]\n"
    "    add r0, sb\n"
    "    ldr r5, .LDrawChickenFestivalArenaSpritesWord8\n"
    "    adds r0, r0, r5\n"
    "    ldr r0, [r0]\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    ldr r7, [sp, #0x84]\n"
    "    lsls r7, r7, #5\n"
    "    str r7, [sp, #0x90]\n"
    "    ldr r1, [sp, #0x84]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x88]\n"
    "    ldr r1, [sp, #0x8c]\n"
    "    add r1, sb\n"
    "    cmp r0, #0\n"
    "    blt .LDrawChickenFestivalArenaSprites_892\n"
    "    bl .LDrawChickenFestivalArenaSpritesBranch3198\n"
    ".LDrawChickenFestivalArenaSprites_892:\n"
    "    adds r5, r7, #0\n"
    "    add r5, sb\n"
    "    ldr r2, .LDrawChickenFestivalArenaSpritesWord9\n"
    "    adds r4, r5, r2\n"
    "    ldr r3, .LDrawChickenFestivalArenaSpritesWord8\n"
    "    adds r0, r1, r3\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sp\n"
    "    mov r1, sp\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r1, r2, r7}\n"
    "    stm r4!, {r1, r2, r7}\n"
    "    ldm r0!, {r1, r3, r7}\n"
    "    stm r4!, {r1, r3, r7}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r4!, {r2, r3}\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord10\n"
    "    adds r5, r5, r4\n"
    "    ldr r1, [r5]\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_972\n"
    "    ldrh r3, [r5, #4]\n"
    ".LDrawChickenFestivalArenaSprites_972:\n"
    "    adds r6, r0, #0\n"
    "    ldr r5, [sp, #0x84]\n"
    "    lsls r0, r5, #4\n"
    "    subs r0, r0, r5\n"
    "    ldr r7, [sp, #0x80]\n"
    "    adds r2, r0, r7\n"
    "    lsls r0, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord11\n"
    "    adds r2, r0, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1056\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1022\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldm r1!, {r2, r5, r7}\n"
    "    stm r0!, {r2, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1022:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LDrawChickenFestivalArenaSprites_1260\n"
    "    movs r0, r0\n"
    ".LDrawChickenFestivalArenaSpritesWord6:\n"
    "    .word 0x7dc\n"
    ".LDrawChickenFestivalArenaSpritesWord7:\n"
    "    .word 0xb48\n"
    ".LDrawChickenFestivalArenaSpritesWord8:\n"
    "    .word 0x87c\n"
    ".LDrawChickenFestivalArenaSpritesWord9:\n"
    "    .word 0x88c\n"
    ".LDrawChickenFestivalArenaSpritesWord10:\n"
    "    .word 0x894\n"
    ".LDrawChickenFestivalArenaSpritesWord11:\n"
    "    .word 0x6010960\n"
    ".LDrawChickenFestivalArenaSprites_1056:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x34]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x30]\n"
    "    add r1, sp, #0x34\n"
    "    add r0, sp, #0x30\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_1082\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_1082:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1112\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1116\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_1116\n"
    ".LDrawChickenFestivalArenaSprites_1112:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_1116:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0x84]\n"
    "    adds r4, #1\n"
    "    str r4, [sp, #0x88]\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    beq .LDrawChickenFestivalArenaSprites_1162\n"
    ".LDrawChickenFestivalArenaSprites_1136:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1152\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1152:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r7, [sp, #0xa8]\n"
    "    cmp r2, r7\n"
    "    bne .LDrawChickenFestivalArenaSprites_1136\n"
    ".LDrawChickenFestivalArenaSprites_1162:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x34]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_1190\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1186\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1186:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_1224\n"
    ".LDrawChickenFestivalArenaSprites_1190:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1222\n"
    ".LDrawChickenFestivalArenaSprites_1198:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1214\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1214:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1198\n"
    ".LDrawChickenFestivalArenaSprites_1222:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_1224:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawChickenFestivalArenaSprites_1240\n"
    ".LDrawChickenFestivalArenaSprites_1234:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_1234\n"
    ".LDrawChickenFestivalArenaSprites_1240:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1248\n"
    "    bl free\n"
    ".LDrawChickenFestivalArenaSprites_1248:\n"
    "    ldr r0, [sp, #0xac]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0xac]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawChickenFestivalArenaSprites_1260:\n"
    "    ldr r0, [sp, #0x84]\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1268\n"
    "    b .LDrawChickenFestivalArenaSprites_2886\n"
    ".LDrawChickenFestivalArenaSprites_1268:\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord12\n"
    "    add r0, sb\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #5\n"
    "    bls .LDrawChickenFestivalArenaSprites_1280\n"
    "    b .LDrawChickenFestivalArenaSpritesBranch3198\n"
    ".LDrawChickenFestivalArenaSprites_1280:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord13\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LDrawChickenFestivalArenaSpritesWord12:\n"
    "    .word 0xb2e\n"
    ".LDrawChickenFestivalArenaSpritesWord13:\n"
    "    .word .LDrawChickenFestivalArenaSpritesTable1300\n"
    ".LDrawChickenFestivalArenaSpritesTable1300:\n"
    "    .word .LDrawChickenFestivalArenaSprites_1324\n"
    ".LDrawChickenFestivalArenaSpritesCase1304:\n"
    "    .word .LDrawChickenFestivalArenaSprites_1586\n"
    ".LDrawChickenFestivalArenaSpritesCase1308:\n"
    "    .word .LDrawChickenFestivalArenaSprites_1846\n"
    ".LDrawChickenFestivalArenaSpritesCase1312:\n"
    "    .word .LDrawChickenFestivalArenaSprites_2106\n"
    ".LDrawChickenFestivalArenaSpritesCase1316:\n"
    "    .word .LDrawChickenFestivalArenaSprites_2366\n"
    ".LDrawChickenFestivalArenaSpritesCase1320:\n"
    "    .word .LDrawChickenFestivalArenaSprites_2626\n"
    ".LDrawChickenFestivalArenaSprites_1324:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord14\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord15\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1358\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_1358:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord16\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord17\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1386\n"
    "    b .LDrawChickenFestivalArenaSprites_2964\n"
    ".LDrawChickenFestivalArenaSprites_1386:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x3c]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x38]\n"
    "    add r1, sp, #0x3c\n"
    "    add r0, sp, #0x38\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_1412\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_1412:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1460\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1464\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_1464\n"
    "    movs r0, r0\n"
    ".LDrawChickenFestivalArenaSpritesWord14:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord15:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord16:\n"
    "    .word gPlayerOutfitBluePalette\n"
    ".LDrawChickenFestivalArenaSpritesWord17:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_1460:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_1464:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_1504\n"
    ".LDrawChickenFestivalArenaSprites_1478:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1494\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1494:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_1478\n"
    ".LDrawChickenFestivalArenaSprites_1504:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x3c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_1532\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1528\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1528:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_1566\n"
    ".LDrawChickenFestivalArenaSprites_1532:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1564\n"
    ".LDrawChickenFestivalArenaSprites_1540:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1556\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1556:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1540\n"
    ".LDrawChickenFestivalArenaSprites_1564:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_1566:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_1578\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_1578:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_1578\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_1586:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord18\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord19\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1620\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_1620:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord20\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord21\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1648\n"
    "    b .LDrawChickenFestivalArenaSprites_2964\n"
    ".LDrawChickenFestivalArenaSprites_1648:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x44]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x40]\n"
    "    add r1, sp, #0x44\n"
    "    add r0, sp, #0x40\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_1674\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_1674:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1720\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1724\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_1724\n"
    ".LDrawChickenFestivalArenaSpritesWord18:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord19:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord20:\n"
    "    .word gPlayerOutfitPinkPalette\n"
    ".LDrawChickenFestivalArenaSpritesWord21:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_1720:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_1724:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_1764\n"
    ".LDrawChickenFestivalArenaSprites_1738:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1754\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1754:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_1738\n"
    ".LDrawChickenFestivalArenaSprites_1764:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x44]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_1792\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1788\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1788:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_1826\n"
    ".LDrawChickenFestivalArenaSprites_1792:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1824\n"
    ".LDrawChickenFestivalArenaSprites_1800:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1816\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_1816:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1800\n"
    ".LDrawChickenFestivalArenaSprites_1824:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_1826:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_1838\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_1838:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_1838\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_1846:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord22\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord23\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1880\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_1880:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord24\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord25\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1908\n"
    "    b .LDrawChickenFestivalArenaSprites_2964\n"
    ".LDrawChickenFestivalArenaSprites_1908:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x4c]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x48]\n"
    "    add r1, sp, #0x4c\n"
    "    add r0, sp, #0x48\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_1934\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_1934:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_1980\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_1984\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_1984\n"
    ".LDrawChickenFestivalArenaSpritesWord22:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord23:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord24:\n"
    "    .word gPlayerOutfitGreenPalette\n"
    ".LDrawChickenFestivalArenaSpritesWord25:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_1980:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_1984:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_2024\n"
    ".LDrawChickenFestivalArenaSprites_1998:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2014\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2014:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_1998\n"
    ".LDrawChickenFestivalArenaSprites_2024:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_2052\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2048\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2048:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_2086\n"
    ".LDrawChickenFestivalArenaSprites_2052:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2084\n"
    ".LDrawChickenFestivalArenaSprites_2060:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2076\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2076:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2060\n"
    ".LDrawChickenFestivalArenaSprites_2084:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_2086:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2098\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2098:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2098\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2106:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord26\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord27\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2140\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_2140:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord28\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord29\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2168\n"
    "    b .LDrawChickenFestivalArenaSprites_2964\n"
    ".LDrawChickenFestivalArenaSprites_2168:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x54]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x50]\n"
    "    add r1, sp, #0x54\n"
    "    add r0, sp, #0x50\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_2194\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_2194:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2240\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2244\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_2244\n"
    ".LDrawChickenFestivalArenaSpritesWord26:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord27:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord28:\n"
    "    .word gPlayerOutfitOrangePalette\n"
    ".LDrawChickenFestivalArenaSpritesWord29:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_2240:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_2244:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_2284\n"
    ".LDrawChickenFestivalArenaSprites_2258:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2274\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2274:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_2258\n"
    ".LDrawChickenFestivalArenaSprites_2284:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x54]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_2312\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2308\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2308:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_2346\n"
    ".LDrawChickenFestivalArenaSprites_2312:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2344\n"
    ".LDrawChickenFestivalArenaSprites_2320:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2336\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2336:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2320\n"
    ".LDrawChickenFestivalArenaSprites_2344:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_2346:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2358\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2358:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2358\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2366:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord30\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord31\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2400\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_2400:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord32\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord33\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2428\n"
    "    b .LDrawChickenFestivalArenaSprites_2964\n"
    ".LDrawChickenFestivalArenaSprites_2428:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x5c]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x58]\n"
    "    add r1, sp, #0x5c\n"
    "    add r0, sp, #0x58\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_2454\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_2454:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2500\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2504\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_2504\n"
    ".LDrawChickenFestivalArenaSpritesWord30:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord31:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord32:\n"
    "    .word gPlayerOutfitWhitePalette\n"
    ".LDrawChickenFestivalArenaSpritesWord33:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_2500:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_2504:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_2544\n"
    ".LDrawChickenFestivalArenaSprites_2518:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2534\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2534:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_2518\n"
    ".LDrawChickenFestivalArenaSprites_2544:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x5c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_2572\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2568\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2568:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_2606\n"
    ".LDrawChickenFestivalArenaSprites_2572:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2604\n"
    ".LDrawChickenFestivalArenaSprites_2580:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2596\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2596:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2580\n"
    ".LDrawChickenFestivalArenaSprites_2604:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_2606:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2618\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2618:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2618\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2626:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord34\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord35\n"
    "    add r1, sb\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2660\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_2660:\n"
    "    adds r6, r4, #0\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord36\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord37\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2688\n"
    "    b .LDrawChickenFestivalArenaSprites_2964\n"
    ".LDrawChickenFestivalArenaSprites_2688:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x64]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x60]\n"
    "    add r1, sp, #0x64\n"
    "    add r0, sp, #0x60\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_2714\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_2714:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2760\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2764\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_2764\n"
    ".LDrawChickenFestivalArenaSpritesWord34:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord35:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord36:\n"
    "    .word gPlayerOutfitRedPalette\n"
    ".LDrawChickenFestivalArenaSpritesWord37:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_2760:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_2764:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_2804\n"
    ".LDrawChickenFestivalArenaSprites_2778:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2794\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2794:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_2778\n"
    ".LDrawChickenFestivalArenaSprites_2804:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x64]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_2832\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2828\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2828:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_2866\n"
    ".LDrawChickenFestivalArenaSprites_2832:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2864\n"
    ".LDrawChickenFestivalArenaSprites_2840:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2856\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2856:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_2840\n"
    ".LDrawChickenFestivalArenaSprites_2864:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_2866:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2878\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2878:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_2878\n"
    "    b .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_2886:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r0, [sp, #0x90]\n"
    "    add r0, sb\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord38\n"
    "    adds r0, r0, r4\n"
    "    ldr r7, [r0]\n"
    "    ldr r2, [sp, #0x84]\n"
    "    lsls r0, r2, #3\n"
    "    add r0, sb\n"
    "    ldr r3, .LDrawChickenFestivalArenaSpritesWord39\n"
    "    adds r0, r0, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r1, [sp, #0x90]\n"
    "    add r1, sb\n"
    "    adds r1, r1, r4\n"
    "    ldr r0, [r1]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2938\n"
    "    ldrh r3, [r1, #4]\n"
    ".LDrawChickenFestivalArenaSprites_2938:\n"
    "    adds r6, r5, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord40\n"
    "    adds r2, r2, r4\n"
    "    mov r0, sp\n"
    "    adds r1, r7, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3000\n"
    ".LDrawChickenFestivalArenaSprites_2964:\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_2980\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldm r1!, {r2, r5, r7}\n"
    "    stm r0!, {r2, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_2980:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LDrawChickenFestivalArenaSpritesBranch3198\n"
    ".LDrawChickenFestivalArenaSpritesWord38:\n"
    "    .word 0x89c\n"
    ".LDrawChickenFestivalArenaSpritesWord39:\n"
    "    .word 0x764\n"
    ".LDrawChickenFestivalArenaSpritesWord40:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_3000:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x6c]\n"
    "    ldr r0, [r6]\n"
    "    adds r3, r1, #0\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x68]\n"
    "    add r1, sp, #0x6c\n"
    "    add r0, sp, #0x68\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_3026\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_3026:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3056\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3060\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_3060\n"
    ".LDrawChickenFestivalArenaSprites_3056:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_3060:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r4, [sp, #0xa8]\n"
    "    cmp r2, r4\n"
    "    beq .LDrawChickenFestivalArenaSprites_3100\n"
    ".LDrawChickenFestivalArenaSprites_3074:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3090\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3090:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    bne .LDrawChickenFestivalArenaSprites_3074\n"
    ".LDrawChickenFestivalArenaSprites_3100:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x6c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_3128\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3124\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3124:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_3162\n"
    ".LDrawChickenFestivalArenaSprites_3128:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3160\n"
    ".LDrawChickenFestivalArenaSprites_3136:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3152\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3152:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3136\n"
    ".LDrawChickenFestivalArenaSprites_3160:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_3162:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawChickenFestivalArenaSprites_3178\n"
    ".LDrawChickenFestivalArenaSprites_3172:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_3172\n"
    ".LDrawChickenFestivalArenaSprites_3178:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3186\n"
    "    bl free\n"
    ".LDrawChickenFestivalArenaSprites_3186:\n"
    "    ldr r0, [sp, #0xac]\n"
    "    add r0, r8\n"
    "    ldr r1, [sp, #0xac]\n"
    "    str r1, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawChickenFestivalArenaSpritesBranch3198:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [sp, #0x90]\n"
    "    add r0, sb\n"
    "    ldr r1, .LDrawChickenFestivalArenaSpritesWord41\n"
    "    adds r0, r0, r1\n"
    "    ldr r4, [r0]\n"
    "    ldr r5, [sp, #0x90]\n"
    "    add r5, sb\n"
    "    adds r5, r5, r1\n"
    "    ldr r0, [r5]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3232\n"
    "    ldrh r2, [r5, #4]\n"
    ".LDrawChickenFestivalArenaSprites_3232:\n"
    "    ldr r0, [sp, #0x8c]\n"
    "    add r0, sb\n"
    "    ldr r3, .LDrawChickenFestivalArenaSpritesWord42\n"
    "    adds r0, r0, r3\n"
    "    ldr r3, [r0]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    "    ldr r4, [sp, #0x88]\n"
    "    str r4, [sp, #0x84]\n"
    "    cmp r4, #1\n"
    "    bgt .LDrawChickenFestivalArenaSprites_3262\n"
    "    bl .LDrawChickenFestivalArenaSpritesBranch790\n"
    ".LDrawChickenFestivalArenaSprites_3262:\n"
    "    ldr r6, .LDrawChickenFestivalArenaSpritesWord43\n"
    "    add r6, sb\n"
    "    movs r5, #0xb5\n"
    "    lsls r5, r5, #4\n"
    "    add r5, sb\n"
    "    ldr r0, [r6]\n"
    "    ldr r3, [r5]\n"
    "    cmp r0, r3\n"
    "    beq .LDrawChickenFestivalArenaSprites_3312\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord44\n"
    "    add r0, sb\n"
    "    ldr r4, [r0]\n"
    "    mov r0, sb\n"
    "    movs r1, #2\n"
    "    movs r2, #0\n"
    "    bl GetSpriteAnimationIndex__C27ChickenFestivalMinigameCoreiUiUi\n"
    "    adds r1, r0, #0\n"
    "    lsls r1, r1, #0x10\n"
    "    lsrs r1, r1, #0x10\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r0, [r5]\n"
    "    str r0, [r6]\n"
    ".LDrawChickenFestivalArenaSprites_3312:\n"
    "    ldr r5, .LDrawChickenFestivalArenaSpritesWord44\n"
    "    add r5, sb\n"
    "    ldr r0, [r5]\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawChickenFestivalArenaSprites_3330\n"
    "    b .LDrawChickenFestivalArenaSprites_3974\n"
    ".LDrawChickenFestivalArenaSprites_3330:\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord45\n"
    "    add r4, sb\n"
    "    ldr r0, [r5]\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0, #4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sp\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sp\n"
    "    mov r1, sp\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r0, sp\n"
    "    ldm r0!, {r1, r5, r7}\n"
    "    stm r4!, {r1, r5, r7}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r4!, {r2, r3, r5}\n"
    "    ldm r0!, {r1, r7}\n"
    "    stm r4!, {r1, r7}\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    ldr r2, .LDrawChickenFestivalArenaSpritesWord46\n"
    "    add r2, sb\n"
    "    ldr r1, [r2]\n"
    "    movs r3, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3402\n"
    "    ldrh r3, [r2, #4]\n"
    ".LDrawChickenFestivalArenaSprites_3402:\n"
    "    adds r6, r0, #0\n"
    "    ldr r4, [sp, #0x80]\n"
    "    lsls r2, r4, #5\n"
    "    ldr r5, .LDrawChickenFestivalArenaSpritesWord47\n"
    "    adds r2, r2, r5\n"
    "    mov r0, sp\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3480\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3444\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3444:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LDrawChickenFestivalArenaSprites_3678\n"
    ".LDrawChickenFestivalArenaSpritesWord41:\n"
    "    .word 0x88c\n"
    ".LDrawChickenFestivalArenaSpritesWord42:\n"
    "    .word 0x884\n"
    ".LDrawChickenFestivalArenaSpritesWord43:\n"
    "    .word 0xb54\n"
    ".LDrawChickenFestivalArenaSpritesWord44:\n"
    "    .word 0x8cc\n"
    ".LDrawChickenFestivalArenaSpritesWord45:\n"
    "    .word 0x8d4\n"
    ".LDrawChickenFestivalArenaSpritesWord46:\n"
    "    .word 0x8dc\n"
    ".LDrawChickenFestivalArenaSpritesWord47:\n"
    "    .word 0x6010d20\n"
    ".LDrawChickenFestivalArenaSprites_3480:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x74]\n"
    "    ldr r0, [r6]\n"
    "    adds r4, r1, #0\n"
    "    subs r0, r4, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x70]\n"
    "    add r1, sp, #0x74\n"
    "    add r0, sp, #0x70\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_3506\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_3506:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3536\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3540\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_3540\n"
    ".LDrawChickenFestivalArenaSprites_3536:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_3540:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r5, [sp, #0xa8]\n"
    "    cmp r2, r5\n"
    "    beq .LDrawChickenFestivalArenaSprites_3580\n"
    ".LDrawChickenFestivalArenaSprites_3554:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3570\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3570:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r7, [sp, #0xa8]\n"
    "    cmp r2, r7\n"
    "    bne .LDrawChickenFestivalArenaSprites_3554\n"
    ".LDrawChickenFestivalArenaSprites_3580:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x74]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_3608\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3604\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3604:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_3642\n"
    ".LDrawChickenFestivalArenaSprites_3608:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3640\n"
    ".LDrawChickenFestivalArenaSprites_3616:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3632\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3632:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3616\n"
    ".LDrawChickenFestivalArenaSprites_3640:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_3642:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawChickenFestivalArenaSprites_3658\n"
    ".LDrawChickenFestivalArenaSprites_3652:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_3652\n"
    ".LDrawChickenFestivalArenaSprites_3658:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3666\n"
    "    bl free\n"
    ".LDrawChickenFestivalArenaSprites_3666:\n"
    "    ldr r0, [sp, #0xac]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0xac]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawChickenFestivalArenaSprites_3678:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r4, .LDrawChickenFestivalArenaSpritesWord48\n"
    "    add r4, sb\n"
    "    ldr r7, [r4]\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord49\n"
    "    add r0, sb\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [r4]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3714\n"
    "    ldrh r3, [r4, #4]\n"
    ".LDrawChickenFestivalArenaSprites_3714:\n"
    "    adds r6, r5, #0\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LDrawChickenFestivalArenaSpritesWord50\n"
    "    adds r2, r2, r0\n"
    "    mov r0, sp\n"
    "    adds r1, r7, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov sl, sp\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3776\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3756\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sp\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3756:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .LDrawChickenFestivalArenaSprites_3974\n"
    ".LDrawChickenFestivalArenaSpritesWord48:\n"
    "    .word 0x8e4\n"
    ".LDrawChickenFestivalArenaSpritesWord49:\n"
    "    .word 0x774\n"
    ".LDrawChickenFestivalArenaSpritesWord50:\n"
    "    .word 0x5000200\n"
    ".LDrawChickenFestivalArenaSprites_3776:\n"
    "    str r1, [sp, #0xa8]\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x7c]\n"
    "    ldr r0, [r6]\n"
    "    adds r5, r1, #0\n"
    "    subs r0, r5, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x78]\n"
    "    add r1, sp, #0x7c\n"
    "    add r0, sp, #0x78\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawChickenFestivalArenaSprites_3802\n"
    "    adds r0, r1, #0\n"
    ".LDrawChickenFestivalArenaSprites_3802:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3832\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov r8, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3836\n"
    "    mov r0, r8\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawChickenFestivalArenaSprites_3836\n"
    ".LDrawChickenFestivalArenaSprites_3832:\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    ".LDrawChickenFestivalArenaSprites_3836:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0xac]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    ldr r7, [sp, #0xa8]\n"
    "    cmp r2, r7\n"
    "    beq .LDrawChickenFestivalArenaSprites_3876\n"
    ".LDrawChickenFestivalArenaSprites_3850:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3866\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3866:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0xa8]\n"
    "    cmp r2, r0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3850\n"
    ".LDrawChickenFestivalArenaSprites_3876:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawChickenFestivalArenaSprites_3904\n"
    "    cmp r5, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3900\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3900:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawChickenFestivalArenaSprites_3938\n"
    ".LDrawChickenFestivalArenaSprites_3904:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3936\n"
    ".LDrawChickenFestivalArenaSprites_3912:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3928\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawChickenFestivalArenaSprites_3928:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .LDrawChickenFestivalArenaSprites_3912\n"
    ".LDrawChickenFestivalArenaSprites_3936:\n"
    "    adds r5, r2, #0\n"
    ".LDrawChickenFestivalArenaSprites_3938:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawChickenFestivalArenaSprites_3954\n"
    ".LDrawChickenFestivalArenaSprites_3948:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawChickenFestivalArenaSprites_3948\n"
    ".LDrawChickenFestivalArenaSprites_3954:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3962\n"
    "    bl free\n"
    ".LDrawChickenFestivalArenaSprites_3962:\n"
    "    ldr r0, [sp, #0xac]\n"
    "    add r0, r8\n"
    "    ldr r7, [sp, #0xac]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawChickenFestivalArenaSprites_3974:\n"
    "    mov r0, sb\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r4, r0, #0\n"
    "    ldr r3, .LDrawChickenFestivalArenaSpritesWord51\n"
    "    add r3, sb\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawChickenFestivalArenaSprites_3998\n"
    "    ldrh r2, [r3, #4]\n"
    ".LDrawChickenFestivalArenaSprites_3998:\n"
    "    movs r0, #0x8d\n"
    "    lsls r0, r0, #4\n"
    "    add r0, sb\n"
    "    ldr r3, [r0]\n"
    "    adds r0, r4, #0\n"
    "    bl DrawIndexedResourceSprites\n"
    "    add sp, #0xb0\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    ".LDrawChickenFestivalArenaSpritesWord51:\n"
    "    .word 0x8d4\n"
    "    .size DrawChickenFestivalArenaSprites, . - DrawChickenFestivalArenaSprites\n"
);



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

    ChickenFestivalDecorationPosition positions[8];
    memcpy(positions, gChickenFestivalResultDecorationPositions, sizeof(positions));

    core->handle_AA4 = new IndexedResourceHandle(core->archive_77C.Get(), 0, 256);
    core->handle_AC8 = new IndexedResourceHandle(core->archive_77C.Get(), 0, 256);
    ResolveIndexedResourceHandle(core->handle_AA4.Get(), 0x962);
    ResolveIndexedResourceHandle(core->handle_AC8.Get(), 0x963);

    core->group_AA8 = core->handle_AA4->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * data = core->group_AA8.tiles.data;
        u32 index = participant_tiles.GetTileIndex();
        u32 bytes = core->group_AA8.tiles.GetByteCount();

        DmaTransferDescriptor transfer;
        TransferChickenGraphics(queue, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * data = core->group_AA8.palettes.data;
        u32 index = palette.GetIndex();
        u32 bytes = core->group_AA8.palettes.GetByteCount();

        // Retain the queue through descriptor setup in the last two transfers.
        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_PLTT_BANKS, bytes);
    }

    core->group_ACC = core->handle_AC8->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * data = core->group_ACC.tiles.data;
        u32 index = decoration_tiles.GetTileIndex();
        u32 bytes = core->group_ACC.tiles.GetByteCount();

        HardwareDmaQueue * pending = queue;
        DmaTransferDescriptor transfer;
        TransferChickenGraphics(pending, transfer, data, index, OBJ_VRAM_TILES, bytes);
    }

    // The first eight entries are fixed. Keep the participant cursor as an integer
    // until the last two entries reach the actual slots.
    u32 i = 0;
    SmartPtr<IndexedResourceSpriteParameters> * current = core->parameters_AEC;
    uptr position_address = reinterpret_cast<uptr>(&core->slots[0].position) - 8 * sizeof(ChickenFestivalSlot);
    u32 offset = 0;
    for (; i < 10; ++i) {
        IndexedResourceSpriteParameters * parameters = new IndexedResourceSpriteParameters;
        *current = parameters;
        if (i < 8) {
            parameters->x = positions[i].x;
            parameters->y = positions[i].y;
            parameters->tile_offset = decoration_tiles.GetTileIndex();
            current->Get()->palette_offset = palette.GetIndex();
            current->Get()->priority = 2;
            HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
            HardwareSpriteOamRecord const * sprites = core->group_ACC.sprites.Data();
            u32 count = 0;
            // Compute the owner stride before the member offset, independently of the write cursor.
            uptr base = offset + reinterpret_cast<uptr>(core);
            if (sprites != nullptr)
                count = core->group_ACC.sprites.Count();
            SmartPtr<IndexedResourceSpriteParameters> * owner =
                reinterpret_cast<SmartPtr<IndexedResourceSpriteParameters> *>(
                    base + offsetof(ChickenFestivalMinigameCore, parameters_AEC));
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
            HardwareSpriteOamRecord const * sprites = core->group_AA8.sprites.Data();
            u32 count = 0;
            uptr base = offset + reinterpret_cast<uptr>(core);
            if (sprites != nullptr)
                count = core->group_AA8.sprites.Count();
            SmartPtr<IndexedResourceSpriteParameters> * owner =
                reinterpret_cast<SmartPtr<IndexedResourceSpriteParameters> *>(
                    base + offsetof(ChickenFestivalMinigameCore, parameters_AEC));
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
u16 const gUnk_HarvestSpriteMiniGameChickenFestivalValues[4][6] ALIGN(2) = {
    { 0x074C, 0x0750, 0x0754, 0x0758, 0x075C, 0x0760 },
    { 0x071A, 0x071E, 0x0722, 0x0726, 0x072A, 0x072E },
    { 0x0733, 0x0737, 0x073B, 0x073F, 0x0743, 0x0747 },
    { 0x0701, 0x0705, 0x0709, 0x070D, 0x0711, 0x0715 },
};

u8 const gUnk_HarvestSpriteMiniGameChickenFestivalOffsets[4] = {
    1, 3, 0, 2,
};

#include FOMT_TEXT_INCLUDE(scene_chicken_festival_2.cc)

// These tables are read by the native Chicken Festival routines in this module.
// Their dimensions follow the actual indexed loads; gameplay meanings that
// remain unproven keep their gUnk names.
ChickenFestivalDecorationPosition const gChickenFestivalArenaDecorationPositions[8] = {
    {  75,  40 },
    { 200, 114 },
    { 205,  48 },
    {  90, 146 },
    {  36, 125 },
    { 120,  22 },
    { 120, 142 },
    {  58,  80 },
};

u16 const gUnk_080BB890FirstValues[5] ALIGN(2) = {
    0x09F5, 0x07E4, 0x08FE, 0x023C, 0x0A46,
};
u16 const gUnk_080BB890TableValues[4][4] ALIGN(2) = {
    { 0x0192, 0x01CA, 0x019A, 0x01C2 },
    { 0x0665, 0x0661, 0x065D, 0x0665 },
    { 0x0671, 0x066D, 0x0669, 0x0671 },
    { 0x0659, 0x0655, 0x0651, 0x0659 },
};
u16 const gUnk_080BB890LastValues[3] ALIGN(2) = {
    0x0216, 0x0222, 0,
};

ChickenFestivalDecorationPosition const gChickenFestivalResultDecorationPositions[8] = {
    {  75,  40 },
    { 200, 114 },
    { 205,  48 },
    {  90, 146 },
    {  36, 125 },
    { 120,  22 },
    { 120, 142 },
    {  58,  80 },
};
