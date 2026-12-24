#include "decimal_text.hh"
#include "config.h"
#include "allocation_failure.hh"
#include "utility/container_algorithms.hh"
#include "hardware_blend_owner.hh"
#include "calendar.hh"
#include "prelude.h"
#include "new_game_identity.hh"

#include "hardware_context.hh"
#include "ui_text_window_border.hh"
#include "new_game_data.hh"
#include "hardware_blend.hh"
#include "hardware_sound.hh"
#include "constants/songs.h"
#include "gbaio.h"
#include "font.hh"
#include "time_of_day_types.hh"
#include <memory>
#include <string.h>

#include <new>
#include FOMT_TEXT_INCLUDE(new_game_identity.cc)

NewGameIdentityCore::NewGameIdentityCore(char const * player_name,
    GameDate birthday, char const * farm_name, char const * dog_name)
    : identity_initial_word(2),
      ui_state(new UiStateOwner(0, 28, 4, 0, ObjTileCollection(), ObjPaletteCollection())),
      music(GetHardwareSongPlayerSlot(AUDIO_SFX_KAPPA_SURPRISE)), confirmed(0)
{
    fields[NEW_GAME_IDENTITY_PLAYER_NAME] = player_name;
    char day[16];
    FormatMenuDecimal(birthday.GetDay() + 1, day, 2);
    CalendarSeasonLabel season_name = GetCalendarSeasonLabel(birthday.GetSeason());
    FixedStr<15> & birthday_text = fields[NEW_GAME_IDENTITY_BIRTHDAY];
    birthday_text += season_name;
    birthday_text += gText_NewGameIdentity_BirthMonthSuffix;
    birthday_text += day;
#if defined(I18N) || defined(LANGUAGE_JP)
    birthday_text += gText_NewGameIdentity_BirthDaySuffix;
#endif
    fields[NEW_GAME_IDENTITY_FARM_NAME] = farm_name;
    fields[NEW_GAME_IDENTITY_DOG_NAME] = dog_name;
}

NewGameIdentityCore::~NewGameIdentityCore()
{
}

SceneTransitionOwner RunNewGameIdentityCore(NewGameIdentityCore * core)
{
    BlankNewGameIdentityDisplay(core);
    ResetNewGameIdentityControl(core);
    InitializeNewGameIdentityScreen(core);

    HardwareDisplayState * display =
        GetHardwareDisplayState(&core->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);

    HardwareBlendOwner owner(new HardwareBlendObject(
        GetHardwareDisplayState(&core->state)));
    BeginHardwareBlend(&owner.object->blend, BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(owner.object);

    i16 phase = IDENTITY_INPUT_WAIT_OPENING;
    bool finished = false;
    do
    {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        GetHardwareRepeatedKeys(&core->state);
        switch (phase)
        {
        case IDENTITY_INPUT_WAIT_OPENING:
            if (!owner.IsQueued())
                phase = IDENTITY_INPUT_CONFIRM;
            break;
        case IDENTITY_INPUT_CONFIRM:
            UpdateNewGameIdentityDialog(core);
            if (core->confirmation_closed != 0)
                phase = IDENTITY_INPUT_START_CLOSING;
            break;
        case IDENTITY_INPUT_START_CLOSING:
            EndHardwareBlend(&owner.object->blend, BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&core->state)->Append(owner.object);
            phase = IDENTITY_INPUT_WAIT_CLOSING;
            break;
        case IDENTITY_INPUT_WAIT_CLOSING:
            if (!owner.IsQueued())
                finished = true;
            break;
        }
    } while (!finished);
    return SceneTransitionOwner();
}

void BlankNewGameIdentityDisplay(NewGameIdentityCore * core)
{
    EnableHardwareForcedBlank(core);
}

void ResetNewGameIdentityControl(NewGameIdentityCore * core)
{
    core->choice_made = 0;
    core->confirmation_closed = 0;
}

// Reload the old range after allocation. Holding it across the allocator
// changes the copy loop emitted by agbcp.
static inline void GrowIdentityTransfers(HardwareDmaQueue * queue, DmaTransferDescriptor * position,
    u32 count, DmaTransferDescriptor const & transfer)
{
    u32 const old_size = queue->Size();
    u32 const capacity = old_size + std::max(old_size, count);
    DmaTransferDescriptor * storage = AllocateArrayStorage<DmaTransferDescriptor>(capacity);
    DmaTransferDescriptor * end = storage;
    DmaTransferDescriptor * source = static_cast<HardwareDmaQueue volatile *>(queue)->first;
    end = uninitialized_copy_ptrs(source, position, end);
    if (count == 1) {
        std::construct(end, transfer);
        ++end;
    } else {
        // The overseas uploads need the STL range overloads to retain their stack layout.
#if defined(ROM_REGION_JP)
        end = uninitialized_fill_n_ptrs(end, count, transfer);
#elif defined(ROM_REGION_US)
        end = std::uninitialized_fill_n(end, count, transfer);
#endif
    }

#if defined(ROM_REGION_JP)
    DmaTransferDescriptor * old_end = queue->last;
    for (DmaTransferDescriptor * old = queue->first; old != old_end; ++old)
        std::destroy(old);
#elif defined(ROM_REGION_US)
    std::destroy(queue->first, queue->last);
#endif

    if (queue->first != nullptr)
        free(queue->first);

    SetArrayStorage(*queue, storage, end, storage + capacity);
}

static inline void UploadIdentityTiles(HardwareDmaQueue * queue, DmaTransferDescriptor & transfer,
    u32 const * tiles, u32 offset, u32 size)
{
    transfer.SetCopy(tiles, BG_VRAM_DATA->bytes + offset, size);

    // Retain the descriptor address across the queue capacity check.
    DmaTransferDescriptor const & entry = transfer;
    if (queue->last != queue->allocation.end) {
        std::construct(queue->last, entry);
        ++queue->last;
    } else {
        GrowIdentityTransfers(queue, queue->last, 1, entry);
    }
}

void InitializeNewGameIdentityScreen(NewGameIdentityCore * core)
{
    CopyHardwareDma3(gUiSharedTiles, BG_VRAM_TILES[IDENTITY_FRAME_TILE_BASE], gUiSharedTileByteCount);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(IDENTITY_TEXT_BLOCK));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(1) | BGCNT_SCREENBASE(IDENTITY_FRAME_BLOCK));

    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[IDENTITY_FRAME_BLOCK], 0, 0,
        IDENTITY_VISIBLE_COLUMNS, IDENTITY_VISIBLE_ROWS, IDENTITY_FRAME_TILE_BASE, 0);

    // The original DMA clear uses a VRAM mirror.
    FillHardwareDma3(0, reinterpret_cast<void *>(VRAM + 0xFFC000), TILE_SIZE_4BPP);

    u32 index;
#if defined(LANGUAGE_JP)
    for (index = 0; index < 2 * NEW_GAME_IDENTITY_FIELD_COUNT; ++index)
        core->buffers[index].Clear();

    for (index = 0; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index)
        core->buffers[index].DrawString(0, 0, core->fields[index]);

    core->buffers[NEW_GAME_IDENTITY_FIELD_COUNT + NEW_GAME_IDENTITY_PLAYER_NAME].DrawString(0, 0,
        gText_NewGameIdentity_PlayerName);
    core->buffers[NEW_GAME_IDENTITY_FIELD_COUNT + NEW_GAME_IDENTITY_BIRTHDAY].DrawString(0, 0,
        gText_NewGameIdentity_PlayerBirthday);
    core->buffers[NEW_GAME_IDENTITY_FIELD_COUNT + NEW_GAME_IDENTITY_FARM_NAME].DrawString(0, 0,
        gText_NewGameIdentity_FarmName);
    core->buffers[NEW_GAME_IDENTITY_FIELD_COUNT + NEW_GAME_IDENTITY_DOG_NAME].DrawString(0, 0,
        gText_NewGameIdentity_DogName);

    {
        DmaTransferDescriptor transfer;
        for (index = 0; index < 2 * NEW_GAME_IDENTITY_FIELD_COUNT; ++index) {
            u32 const bytes = core->buffers[index].TileBytes();
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            UploadIdentityTiles(queue, transfer, core->buffers[index].tiles,
                index * IDENTITY_VALUE_TILES * TILE_SIZE_4BPP, bytes);
        }
    }
#elif defined(LANGUAGE_US)
    for (index = 0; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index)
        core->value_buffers[index].Clear();
    for (index = 0; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index)
        core->label_buffers[index].Clear();

    for (index = 0; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index)
        core->value_buffers[index].DrawString(0, 0, core->fields[index]);

    core->label_buffers[NEW_GAME_IDENTITY_PLAYER_NAME].DrawString(0, 0,
        gText_NewGameIdentity_PlayerName);
    core->label_buffers[NEW_GAME_IDENTITY_BIRTHDAY].DrawString(0, 0,
        gText_NewGameIdentity_PlayerBirthday);
    core->label_buffers[NEW_GAME_IDENTITY_FARM_NAME].DrawString(0, 0,
        gText_NewGameIdentity_FarmName);
    core->label_buffers[NEW_GAME_IDENTITY_DOG_NAME].DrawString(0, 0,
        gText_NewGameIdentity_DogName);

    u32 value_span;
    {
        DmaTransferDescriptor transfer;
        for (index = 0; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index) {
            u32 const bytes = core->value_buffers[index].TileBytes();
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            UploadIdentityTiles(queue, transfer, core->value_buffers[index].tiles,
                index * IDENTITY_VALUE_TILES * TILE_SIZE_4BPP, bytes);
            value_span = bytes * NEW_GAME_IDENTITY_FIELD_COUNT;
        }
    }

    {
        DmaTransferDescriptor transfer;
        for (index = 0; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index) {
            u32 const bytes = core->label_buffers[index].TileBytes();
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            UploadIdentityTiles(queue, transfer, core->label_buffers[index].tiles,
                value_span + index * IDENTITY_LABEL_TILES * TILE_SIZE_4BPP, bytes);
        }
    }
#endif

#if defined(LANGUAGE_JP)
    u16 const blank = IDENTITY_FIRST_LABEL_TILE + NEW_GAME_IDENTITY_DOG_NAME * IDENTITY_LABEL_TILES + 2;
#elif defined(LANGUAGE_US)
    u16 const blank = IDENTITY_FIRST_LABEL_TILE + 4;
#endif

    u16 * const tilemap = BG_SCREEN_BLOCKS[IDENTITY_TEXT_BLOCK];
    u32 column;
    FillHardwareDma3(~0u, tilemap, BG_SCREEN_SIZE);
    for (index = 0; index < IDENTITY_VISIBLE_ROWS; ++index) {
        u16 * entry;
        for (column = 0, entry = tilemap + index * IDENTITY_SCREEN_COLUMNS;
            column < IDENTITY_VISIBLE_COLUMNS; ++column)
            *entry++ = blank;
    }

    for (column = IDENTITY_FIRST_LABEL_COLUMN;
        column < IDENTITY_FIRST_LABEL_COLUMN + NEW_GAME_IDENTITY_LABEL_WIDTH; ++column) {
        index = 0;
        u32 offset = column * sizeof(u16);
        u32 bottom = column + IDENTITY_FIRST_LABEL_TILE + NEW_GAME_IDENTITY_LABEL_WIDTH
            - IDENTITY_FIRST_LABEL_COLUMN;
        u32 top = column + IDENTITY_FIRST_LABEL_TILE - IDENTITY_FIRST_LABEL_COLUMN;
        u16 * entry = tilemap + IDENTITY_FIRST_FIELD_ROW * IDENTITY_SCREEN_COLUMNS + column;
        for (; index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index) {
            *entry = top;
            *reinterpret_cast<u16 *>(BG_SCREEN_ADDR(IDENTITY_TEXT_BLOCK) + 2 * IDENTITY_ROW_BYTES + offset) = bottom;
            bottom += IDENTITY_LABEL_TILES;
            top += IDENTITY_LABEL_TILES;
            entry += IDENTITY_FIELD_ROW_STRIDE * IDENTITY_SCREEN_COLUMNS;
            offset += IDENTITY_FIELD_STRIDE_BYTES;
        }

        // Both shifts yield zero. Keeping both cursors live here stops agbcp
        // from moving the top row address outside the column loop.
        column += (static_cast<u16>(offset) >> 16) + (static_cast<u16>(bottom) >> 16);
    }

    for (column = IDENTITY_FIRST_VALUE_COLUMN;
        column < IDENTITY_FIRST_VALUE_COLUMN + NEW_GAME_IDENTITY_VALUE_WIDTH; ++column) {
        u32 offset;
        for (index = 0, offset = column * sizeof(u16); index < NEW_GAME_IDENTITY_FIELD_COUNT; ++index) {
            u32 lower = column + NEW_GAME_IDENTITY_VALUE_WIDTH;
            *reinterpret_cast<u16 *>(BG_SCREEN_ADDR(IDENTITY_TEXT_BLOCK)
                + IDENTITY_FIRST_FIELD_ROW * IDENTITY_ROW_BYTES
                + offset + index * IDENTITY_FIELD_STRIDE_BYTES) =
                (column - IDENTITY_FIRST_VALUE_COLUMN) + index * IDENTITY_VALUE_TILES;
            *reinterpret_cast<u16 *>(BG_SCREEN_ADDR(IDENTITY_TEXT_BLOCK) + 2 * IDENTITY_ROW_BYTES
                + offset + index * IDENTITY_FIELD_STRIDE_BYTES) =
                (lower - IDENTITY_FIRST_VALUE_COLUMN) + index * IDENTITY_VALUE_TILES;
        }
    }

    UiStateOwner * window = core->ui_state.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music;
    window->Update(&hardware->input, sprites, display, commands, interrupts, music);
}

void UpdateNewGameIdentityDialog(NewGameIdentityCore * core)
{
    int previous_state = core->ui_state->GetState();
    UiStateOwner * owner = core->ui_state.Get();
    HardwareCoreState * hardware = static_cast<HardwareCoreState *>(
        GetHardwareCoreState(&core->state));
    HardwareSpriteBufferState * sprites =
        GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display =
        GetHardwareDisplayState(&core->state);
    HardwareLinkedList * links = GetHardwareCommandList(&core->state);
    HardwareInterruptList * manager = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music;
    int window_state = owner->Update(&hardware->input, sprites, display, links, manager, music);

    switch (window_state)
    {
    case UI_WINDOW_HIDDEN:
        if (core->choice_made != 0)
            core->confirmation_closed = 1;
        OpenUiWindow(core->ui_state.Get());
        break;
    case UI_WINDOW_READY:
        switch (previous_state)
        {
        case UI_WINDOW_PRINTING:
        case UI_WINDOW_WAITING:
            break;
        default:
            CloseUiWindow(core->ui_state.Get());
            break;
        case UI_WINDOW_OPENING:
            SetUiWindowPromptChoices(core->ui_state.Get(),
                gText_NewGameIdentity_Confirm, gText_NewGameIdentity_Yes,
                gText_NewGameIdentity_No, nullptr, nullptr, nullptr);
            break;
        case UI_WINDOW_CHOICES:
            switch (core->ui_state->GetChoiceResult())
            {
            case CHOICE_OPTION_1:
                core->choice_made = 1;
                core->confirmed = 1;
                break;
            case CHOICE_OPTION_2:
                core->choice_made = 1;
                core->confirmed = 0;
                break;
            case UI_CHOICE_PENDING:
            case CHOICE_OPTION_3:
            case CHOICE_OPTION_4:
            case CHOICE_OPTION_5:
            case CHOICE_OPTION_6:
                break;
            }
            break;
        }
        break;
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
        break;
    }
}

NewGameIdentityScene::NewGameIdentityScene(char const * player_name,
    GameDate birthday, char const * farm_name, char const * dog_name)
{
    core = new NewGameIdentityCore(player_name, birthday, farm_name, dog_name);
}

NewGameIdentityScene::~NewGameIdentityScene()
{
    delete core;
}

SceneTransitionOwner NewGameIdentityScene::Run()
{
    return RunNewGameIdentityCore(core);
}

u8 NewGameIdentityScene::GetConfirmed() const
{
    return core->confirmed;
}

u8 GetNewGameIdentityCoreConfirmed(NewGameIdentityCore const * core)
{
    return core->confirmed;
}
