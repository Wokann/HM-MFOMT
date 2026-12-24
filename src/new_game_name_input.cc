#include "config.h"
#include "new_game_name_input.hh"
#include "new.hh"
#include "obj_palette_collection.hh"

#include "hardware_context.hh"
#include "new_game_data.hh"
#include "ui_graphics_sizes.hh"
#include "hardware_dma_queue_storage.hh"
#include "hardware_blend.hh"
#include "hardware_dma.hh"
#include "hardware_input.hh"
#include "hardware_sound.hh"
#include "gbaio.h"
#include "constants/songs.h"
#include "ui_text_window_border.hh"
#include <string.h>

#include <new>
#include FOMT_TEXT_INCLUDE(name_keyboard.h)
#include FOMT_TEXT_INCLUDE(new_game_name_input.cc)

NewGameNameInputCore::NewGameNameInputCore(char const * prompt,
    char const * initial_name)
    : HardwareContext(), music_player_1(1), music_player_2(2)
{
    NewGameNameInputCore * core = this;

    // Publish the constructed UI before these temporary resource owners leave
    // scope, preserving the native allocation, construction and cleanup order.
    void * ui_storage = ::operator new(sizeof(UiStateOwner));
    {
        ObjTileCollection shared;
        ObjPaletteCollection resources;
        UiStateOwner * ui = new (InPlace, ui_storage) UiStateOwner(0, 15, 4, 0, shared, resources);
        core->ui_state = ui;
    }
    core->prompt = prompt;
    memcpy(core->name, gText_NewGameNameEntry_Placeholder, sizeof(core->name));
    if (initial_name != nullptr) {
        for (int index = 0; index < static_cast<int>(sizeof(core->name)) && initial_name[index]; ++index)
            core->name[index] = initial_name[index];
    }
}

NewGameNameInputCore::~NewGameNameInputCore()
{
    if (ui_state != nullptr)
        delete ui_state;
}

SceneTransitionOwner RunNameInputCore(NewGameNameInputCore * core)
{
    EnableHardwareForcedBlank(core);
    ObjTileCollectionEntry tiles;
    tiles.Reset(3);
    u32 tile_index = tiles.GetTileIndex();
    InitializeNameInputScreen(core);
    InitializeNameInputCursorSprites(core, tile_index);
    ResetNameInputCore(core);
    RenderNameInputName(core);

    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);
    HardwareBlendObject fade(GetHardwareDisplayState(&core->state));
    fade.blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(&fade);
    while (bool queued = (fade.previous_slot != nullptr))
        UpdateHardwareFrame(core);

    while (core->finished == 0)
    {
        UpdateHardwareInput(&core->state);
        ProcessNameInputKeys(core);
        UpdateNameInputCursorSprites(core);
        RenderNameInputName(core);
        RenderNameInputKeyboard(core);
        SubmitNameInputCursorSprites(core);
        UpdateNameInputConfirmation(core);
        UpdateHardwareFrame(core);
    }
    fade.blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    // Re-enqueue the same stack command for the exit blend.
    GetHardwareCommandList(&core->state)->Append(&fade);
    while (bool queued = (fade.previous_slot != nullptr))
        UpdateHardwareFrame(core);
    return SceneTransitionOwner();
}

static u16 (* const sNameInputTilemap)[32] = BG_VRAM_DATA->screen_rows[24];

static inline void SetNameInputMapTile(u32 x, u32 y, u16 tile)
{
    sNameInputTilemap[y][x] = tile;
}

static inline void QueueNameInputTiles(HardwareDmaQueue * queue, void const * source,
    void * destination, u32 bytes)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, bytes);
    queue->Append<true>(transfer);
}

void InitializeNameInputScreen(NewGameNameInputCore * core)
{
    unsigned const width = NEW_GAME_NAME_INPUT_TILE_WIDTH;
    unsigned const row_tiles = width * NEW_GAME_NAME_INPUT_TILE_HEIGHT;
    unsigned const count = ARRAY_COUNT(core->keyboard_buffers);
    unsigned const frame = NEW_GAME_NAME_INPUT_FRAME_TILE;
    CopyHardwareDma3(gUiSharedTiles, BG_VRAM_TILES[frame], gUiSharedTileByteCount);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1, BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(24));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2, BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(31));
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[31], 0, 0, 30, 20, frame, 0);
    u32 x, y;
    FillHardwareDma3(~u32(0), sNameInputTilemap, BG_SCREEN_SIZE);
#ifdef I18N
    u16 const blank = frame - 1;
    FillHardwareDma3(0, BG_VRAM_TILES[blank], TILE_SIZE_4BPP);
#else
    u16 const blank = (count - 2) * row_tiles + width + 28;
#endif
    for (y = 0; y < 20; ++y)
        for (x = 0; x < width; ++x)
            sNameInputTilemap[y][x] = blank;
    for (x = 10; x < 16; ++x) {
        sNameInputTilemap[1][x] = x;
        sNameInputTilemap[2][x] = x + width;
    }
    // The German keyboard has one more character row and places the buttons
    // one tile row lower than the other versions.
    unsigned const button_y = NEW_GAME_NAME_INPUT_BUTTON_ROW;
    for (x = 3; x < 27; ++x) {
        SetNameInputMapTile(x, button_y, (count - 1) * row_tiles + x);
        SetNameInputMapTile(x, button_y + 1, (count - 1) * row_tiles + x + width);
    }
    for (y = 4; y < 4 + NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE * 2; ++y)
        for (x = 0; x < width; ++x)
            sNameInputTilemap[y][x] = (y - 2) * width + x;
    for (x = 18; x < width; ++x) {
        SetNameInputMapTile(x, 1, count * row_tiles + x);
        SetNameInputMapTile(x, 2, count * row_tiles + x + width);
    }
    unsigned const prompt_x = NEW_GAME_NAME_INPUT_PROMPT_TILE_X;
    if (core->prompt) {
        for (x = prompt_x; x < prompt_x + NEW_GAME_NAME_INPUT_PROMPT_WIDTH; ++x) {
            SetNameInputMapTile(x, 1, (count + 1) * row_tiles + x - prompt_x);
            SetNameInputMapTile(x, 2, (count + 1) * row_tiles + NEW_GAME_NAME_INPUT_PROMPT_WIDTH + x - prompt_x);
        }
    }
    FillHardwareDma3(0, reinterpret_cast<void *>(BG_VRAM + 0xFFC000), TILE_SIZE_4BPP);
    core->keyboard_buffers[0].Clear();
    core->keyboard_buffers[0].DrawString(NEW_GAME_NAME_INPUT_LABEL_X, 0, gText_NewGameNameEntry_NameLabel);
    QueueNameInputTiles(GetHardwareDmaQueue(&core->state),
        core->keyboard_buffers[0].TileData(), BG_CHAR_BLOCKS[0], core->keyboard_buffers[0].TileBytes());
    core->keyboard_page = NAME_INPUT_PAGE_1;
    core->keyboard_redraw_pending = true;
    RenderNameInputKeyboard(core);
    u32 stride = sizeof(core->keyboard_buffers[0].tiles);
    core->prompt_buffer.Clear();
    if (core->prompt)
        core->prompt_buffer.DrawString(0, 0, core->prompt);
    QueueNameInputTiles(GetHardwareDmaQueue(&core->state),
        core->prompt_buffer.TileData(), BG_VRAM_DATA->bytes + (count + 1) * stride,
        core->prompt_buffer.TileBytes());
    UiStateOwner * ui = core->ui_state;
    HardwareCoreState * hw = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * disp = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * links = GetHardwareCommandList(&core->state);
    HardwareInterruptList * irq = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot *player = &core->music_player_1;
    ui->Update(&hw->input, sprites, disp, links, irq, player);
}

void InitializeNameInputCursorSprites(NewGameNameInputCore * core, u32 tile_index)
{
    FillHardwareDma3(0, &core->sprites[0].attributes,
        sizeof(core->sprites[0].attributes));
    FillHardwareDma3(0, &core->sprites[1].attributes,
        sizeof(core->sprites[1].attributes));
#if NAME_INPUT_CHARACTER_BYTES == 2
    core->sprites[0].attributes.bits.size = ST_OAM_SIZE_1;
    core->sprites[1].attributes.bits.size = ST_OAM_SIZE_1;
#elif NAME_INPUT_CHARACTER_BYTES == 1
    core->sprites[0].attributes.bits.size = ST_OAM_SIZE_0;
    core->sprites[1].attributes.bits.size = ST_OAM_SIZE_0;
    core->sprites[1].attributes.bits.shape = ST_OAM_V_RECTANGLE;
#endif
    core->sprites[0].attributes.bits.object_mode = ST_OAM_OBJ_BLEND;
    core->sprites[1].attributes.bits.object_mode = ST_OAM_OBJ_BLEND;
    core->sprites[1].attributes.bits.tile_index =
        core->sprites[0].attributes.bits.tile_index = tile_index;
    core->sprites[0].attributes.bits.palette_bank = 4;
    core->sprites[1].attributes.bits.palette_bank = 4;

    u8 row = 0;
    for (; row <= 7; ++row) {
        OBJ_VRAM_TILES[tile_index][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 1][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 2][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 3][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 4][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 5][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 6][row] = 0x88888888;
        OBJ_VRAM_TILES[tile_index + 7][row] = 0x88888888;
    }
    OBJ_PLTT_BANKS[4][8] = RGB(31, 19, 0);
    core->sprites[1].attributes.bits.x = 144;
    core->sprites[1].attributes.bits.y = 8;
    core->sprites[0].attributes.bits.x = 0;
    core->sprites[0].attributes.bits.y = 32;
    core->sprites[1].attributes.bits.priority = 2;
    core->sprites[0].attributes.bits.priority = 2;
}

void ResetNameInputCore(NewGameNameInputCore * core)
{
    core->accept_name_pending = 0;
    core->resume_editing_pending = 0;
    core->finished = 0;
    core->keyboard_redraw_pending = 0;
    core->sprites[0].row = 0;
    core->sprites[0].column = 0;
    core->keyboard_page = NAME_INPUT_PAGE_1;
    core->sprites[1].column = 0;
    core->confirmation_active = 0;
}

// Refresh the editable name and queue its full two-tile-high buffer.
void RenderNameInputName(NewGameNameInputCore * core)
{
    NewGameNameInputKeyboardBuffer & buffer = core->name_buffer;
    u32 const bytes = buffer.TileBytes();
#ifdef I18N
    buffer.Clear();
#else
    buffer.ClearRect(0, 0, 96, 16, 0);
#endif
    buffer.DrawString(144, 0, core->name);
    QueueNameInputTiles(GetHardwareDmaQueue(&core->state), buffer.TileData(),
        BG_VRAM_DATA->bytes + bytes * ARRAY_COUNT(core->keyboard_buffers), bytes);
}

void RenderNameInputKeyboard(NewGameNameInputCore * core)
{
    if (!core->keyboard_redraw_pending)
        return;
    u32 bytes = sizeof(core->keyboard_buffers[0].tiles);
    u32 i;
    for (i = 1; i <= NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE; ++i) {
        core->keyboard_buffers[i].Clear();
        core->keyboard_buffers[i].DrawString(0, 0, gNewGameNameEntryCharacterRows.page_bytes[core->keyboard_page]
            + (i * NEW_GAME_NAME_ENTRY_ROW_WIDTH - NEW_GAME_NAME_ENTRY_ROW_WIDTH));
        QueueNameInputTiles(GetHardwareDmaQueue(&core->state),
            core->keyboard_buffers[i].TileData(), BG_CHAR_BLOCKS[0] + i * bytes, bytes);
    }
    core->keyboard_buffers[NEW_GAME_NAME_INPUT_BUTTON_BUFFER].Clear();
#if defined(I18N) || NAME_INPUT_CHARACTER_BYTES == 2
    char const * const page2_buttons = gText_NewGameNameEntry_Page2Buttons;
    char const * const page3_buttons = gText_NewGameNameEntry_Page3Buttons;
#elif NAME_INPUT_CHARACTER_BYTES == 1
    char const * const page2_buttons = gText_NewGameNameEntry_Page2Buttons;
    char const * const page3_buttons = gText_NewGameNameEntry_Page2Buttons;
#endif
    switch (static_cast<i32>(core->keyboard_page)) {
    case NAME_INPUT_PAGE_1:
        core->keyboard_buffers[NEW_GAME_NAME_INPUT_BUTTON_BUFFER].DrawString(24, 0,
            gText_NewGameNameEntry_Page1Buttons);
        break;
    case NAME_INPUT_PAGE_2:
        core->keyboard_buffers[NEW_GAME_NAME_INPUT_BUTTON_BUFFER].DrawString(24, 0, page2_buttons);
        break;
    case NAME_INPUT_PAGE_3:
        core->keyboard_buffers[NEW_GAME_NAME_INPUT_BUTTON_BUFFER].DrawString(24, 0, page3_buttons);
        break;
    }
    QueueNameInputTiles(GetHardwareDmaQueue(&core->state),
        core->keyboard_buffers[NEW_GAME_NAME_INPUT_BUTTON_BUFFER].TileData(),
        BG_CHAR_BLOCKS[0] + NEW_GAME_NAME_INPUT_BUTTON_BUFFER * bytes, bytes);
    core->keyboard_redraw_pending = 0;
}

void SubmitNameInputCursorSprites(NewGameNameInputCore * core)
{
    // Submit only the six OAM attribute bytes. The destination's affine
    // coefficient is owned by the sprite buffer and must remain untouched.
    if (core->confirmation_active == 0) {
        HardwareSpriteBufferState * buffer =
            GetHardwareSpriteBuffer(&core->state);
        u32 const & position_and_mode =
            core->sprites[0].attributes.words.position_and_mode;
        u32 count = buffer->sprite_count;
        if (count < ARRAY_COUNT(buffer->sprites)) {
            HardwareSpriteOamSlot & destination = buffer->sprites[count];
            destination.words.position_and_mode = position_and_mode;
            destination.words.tile_palette =
                core->sprites[0].attributes.words.tile_palette;
            buffer->sprite_count = count + 1;
        }
    }
    {
        HardwareSpriteBufferState * buffer =
            GetHardwareSpriteBuffer(&core->state);
        u32 const & position_and_mode =
            core->sprites[1].attributes.words.position_and_mode;
        u32 count = buffer->sprite_count;
        if (count < ARRAY_COUNT(buffer->sprites)) {
            HardwareSpriteOamSlot & destination = buffer->sprites[count];
            destination.words.position_and_mode = position_and_mode;
            destination.words.tile_palette =
                core->sprites[1].attributes.words.tile_palette;
            buffer->sprite_count = count + 1;
        }
    }
}

void UpdateNameInputCursorSprites(NewGameNameInputCore * core)
{
    core->sprites[1].attributes.bits.x = core->sprites[1].column * (8 * NAME_INPUT_CHARACTER_BYTES) + 0x90;
    core->sprites[1].attributes.bits.y = 8;

    if (static_cast<i8>(core->sprites[0].row) < NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE) {
        core->sprites[0].attributes.bits.x = static_cast<i8>(core->sprites[0].column) * 16;
        core->sprites[0].attributes.bits.y = static_cast<i8>(core->sprites[0].row) * 16 + 0x20;
#if NAME_INPUT_CHARACTER_BYTES == 2
        core->sprites[0].attributes.bits.size = ST_OAM_SIZE_1;
        core->sprites[0].attributes.bits.shape = ST_OAM_SQUARE;
#elif NAME_INPUT_CHARACTER_BYTES == 1
        core->sprites[0].attributes.bits.size = ST_OAM_SIZE_0;
        core->sprites[0].attributes.bits.shape = ST_OAM_V_RECTANGLE;
#endif
    } else {
        u8 group = 0;
        u8 column = core->sprites[0].column;
        while (column > 4) {
            column -= 5;
            group++;
        }
        core->sprites[0].attributes.bits.x = group * 80 + 0x18;
        core->sprites[0].attributes.bits.y = NEW_GAME_NAME_INPUT_BUTTON_ROW * 8;
        core->sprites[0].attributes.bits.size = ST_OAM_SIZE_2;
        core->sprites[0].attributes.bits.shape = ST_OAM_H_RECTANGLE;
    }
}

void MoveNameInputKeyboardCursor(NewGameNameInputCore * core)
{
    int const last_character_row = NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE - 1;
    int const bottom_row = NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE;
#if NAME_INPUT_CHARACTER_BYTES == 1
    int const last_column = 10;
#endif
    u32 input = GetHardwareRepeatedKeys(&core->state);
    u32 up = input & DPAD_UP;
    if (static_cast<u8>(up)) {
        core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
        core->sprites[0].row--;
        if (static_cast<i8>(core->sprites[0].row) < 0) {
            core->sprites[0].row = bottom_row;
#if NAME_INPUT_CHARACTER_BYTES == 1
            core->sprites[0].column = last_column;
#endif
        }
        if (static_cast<i8>(core->sprites[0].row) == last_character_row) {
#if NAME_INPUT_CHARACTER_BYTES == 2
            int last_column = core->keyboard_page == NAME_INPUT_PAGE_3 ? 12 : 9;
#endif
            if (static_cast<i8>(core->sprites[0].column) > last_column)
                core->sprites[0].row--;
        }
    } else {
        u32 down = input & DPAD_DOWN;
        if (static_cast<u8>(down)) {
            core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            core->sprites[0].row++;
            if (static_cast<i8>(core->sprites[0].row) > bottom_row)
                core->sprites[0].row = 0;
            if (static_cast<i8>(core->sprites[0].row) == last_character_row) {
#if NAME_INPUT_CHARACTER_BYTES == 2
                int last_column = core->keyboard_page == NAME_INPUT_PAGE_3 ? 12 : 9;
#endif
                if (static_cast<i8>(core->sprites[0].column) > last_column)
                    core->sprites[0].row++;
            }
#if NAME_INPUT_CHARACTER_BYTES == 1
            if (static_cast<i8>(core->sprites[0].row) == bottom_row)
                core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
#endif
        } else if (input & DPAD_RIGHT) {
            core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            if (static_cast<i8>(core->sprites[0].row) == bottom_row) {
#if NAME_INPUT_CHARACTER_BYTES == 2
                if (static_cast<i8>(core->sprites[0].column) <= 4)
                    core->sprites[0].column = NAME_INPUT_PREVIOUS_PAGE_COLUMN;
                else if (static_cast<i8>(core->sprites[0].column) > 9)
                    core->sprites[0].column = NAME_INPUT_NEXT_PAGE_COLUMN;
                else
                    core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
#elif NAME_INPUT_CHARACTER_BYTES == 1
                core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
#endif
            } else {
                core->sprites[0].column++;
                if (static_cast<i8>(core->sprites[0].row) == last_character_row) {
#if NAME_INPUT_CHARACTER_BYTES == 2
                    int last_column = core->keyboard_page == NAME_INPUT_PAGE_3 ? 12 : 9;
#endif
#if NAME_INPUT_CHARACTER_BYTES == 1
                    i8 column = core->sprites[0].column;
                    if (column > last_column)
#else
                    if (static_cast<i8>(core->sprites[0].column) > last_column)
#endif
                        core->sprites[0].column = 0;
                } else if (static_cast<i8>(core->sprites[0].column) > 14)
                    core->sprites[0].column = 0;
            }
        } else if (input & DPAD_LEFT) {
            core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            if (static_cast<i8>(core->sprites[0].row) == bottom_row) {
#if NAME_INPUT_CHARACTER_BYTES == 2
                if (static_cast<i8>(core->sprites[0].column) <= 4)
                    core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
                else if (static_cast<i8>(core->sprites[0].column) > 9)
                    core->sprites[0].column = NAME_INPUT_PREVIOUS_PAGE_COLUMN;
                else
                    core->sprites[0].column = NAME_INPUT_NEXT_PAGE_COLUMN;
#elif NAME_INPUT_CHARACTER_BYTES == 1
                core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
#endif
            } else {
                core->sprites[0].column--;
                if (static_cast<i8>(core->sprites[0].row) == last_character_row) {
#if NAME_INPUT_CHARACTER_BYTES == 2
                    int last_column = core->keyboard_page == NAME_INPUT_PAGE_3 ? 12 : 9;
#endif
                    if (static_cast<i8>(core->sprites[0].column) < 0)
                        core->sprites[0].column = last_column;
                } else if (static_cast<i8>(core->sprites[0].column) < 0)
                    core->sprites[0].column = 14;
            }
        }
    }
}

void InsertNameInputCharacter(NewGameNameInputCore * core)
{
    char character[2];
    character[0] = gNewGameNameEntryCharacterRows.bytes[
        static_cast<i8>(core->sprites[0].column) * 2
        + static_cast<i8>(core->sprites[0].row) * NEW_GAME_NAME_ENTRY_ROW_WIDTH
        + core->keyboard_page * (NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE * NEW_GAME_NAME_ENTRY_ROW_WIDTH)];
#if NAME_INPUT_CHARACTER_BYTES == 2
    character[1] = gNewGameNameEntryCharacterRows.bytes[
        (static_cast<i8>(core->sprites[0].column) * 2 + 1)
        + static_cast<i8>(core->sprites[0].row) * NEW_GAME_NAME_ENTRY_ROW_WIDTH
        + core->keyboard_page * (NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE * NEW_GAME_NAME_ENTRY_ROW_WIDTH)];
    if (core->name[core->sprites[1].column * 2] == character[0]
            && core->name[core->sprites[1].column * 2 + 1] == character[1])
        core->sprites[1].column++;
    else {
        core->name[core->sprites[1].column * 2] = character[0];
        core->name[core->sprites[1].column * 2 + 1] = character[1];
        core->sprites[1].column++;
    }
#elif NAME_INPUT_CHARACTER_BYTES == 1
    if (core->name[core->sprites[1].column] == character[0])
        core->sprites[1].column++;
    else {
        core->name[core->sprites[1].column] = character[0];
        core->sprites[1].column++;
    }
#endif
    if (core->sprites[1].column > NAME_INPUT_LAST_CHARACTER) {
        core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
        core->sprites[0].row = NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE;
        core->sprites[1].column = NAME_INPUT_LAST_CHARACTER;
    }
}

void EraseNameInputCharacter(NewGameNameInputCore * core, u8 index)
{
#if NAME_INPUT_CHARACTER_BYTES == 2
    u8 byte_index = index * 2;
    for (; byte_index < NAME_INPUT_BYTES - 2; byte_index += 2) {
        core->name[byte_index] = core->name[byte_index + 2];
        core->name[byte_index + 1] = core->name[byte_index + 3];
    }
    core->name[NAME_INPUT_BYTES - 2] = 0x81;
    core->name[NAME_INPUT_BYTES - 1] = 0x51;
#elif NAME_INPUT_CHARACTER_BYTES == 1
    for (; index < NAME_INPUT_BYTES - 1; index++)
        core->name[index] = core->name[index + 1];
    core->name[NAME_INPUT_BYTES - 1] = '_';
#endif
}

bool NormalizeNameInput(NewGameNameInputCore * core)
{
    int length = 0;
    int blank_count = 0;
    strcpy(core->normalized_name, core->name);

    // Scan all fixed slots, not strlen(name). Spaces count as blank characters
    // but remain significant at the end of a nonblank name; placeholders do not.
    for (int index = 0, next = 0; index < NAME_INPUT_BYTES; index = next) {
#if NAME_INPUT_CHARACTER_BYTES == 2
        u32 high = static_cast<u8>(core->normalized_name[index]) << 8;
        u32 character = static_cast<u8>(core->normalized_name[index + 1]) | high;
        if (character == 0x8151) {
            blank_count++;
            next = index + 2;
        } else {
            if (character == 0x8140)
                blank_count++;
            length = index + 2;
            next = length;
        }
#elif NAME_INPUT_CHARACTER_BYTES == 1
        u32 character = static_cast<u8>(core->normalized_name[index]);
        if (character == '_') {
            blank_count++;
            next = index + 1;
        } else {
            if (character == ' ')
                blank_count++;
            length = index + 1;
            next = length;
        }
#endif
    }
    if (blank_count == NAME_INPUT_CHARACTERS)
        length = 0;
    else {
#if NAME_INPUT_CHARACTER_BYTES == 2
        for (int index = 0; index < length; index += 2) {
            u32 high = static_cast<u8>(core->normalized_name[index]) << 8;
            u32 character = static_cast<u8>(core->normalized_name[index + 1]) | high;
            if (character == 0x8151) {
                core->normalized_name[index] = static_cast<char>(0x81);
                core->normalized_name[index + 1] = 0x40;
            }
        }
#elif NAME_INPUT_CHARACTER_BYTES == 1
        for (int index = 0; index < length; index++)
            if (core->normalized_name[index] == '_')
                core->normalized_name[index] = ' ';
#endif
    }
    core->normalized_name[length] = 0;
    return length != 0;
}

void ProcessNameInputKeys(NewGameNameInputCore * core)
{
    if (core->confirmation_active != 0)
        return;
    MoveNameInputKeyboardCursor(core);
    HardwareKeySnapshot const input = { GetHardwareRepeatedKeys(&core->state) };
    u8 const & buttons = input.bytes[0];
    u8 const & shoulders = input.bytes[1];
    if (buttons & A_BUTTON) {
        if (static_cast<i8>(core->sprites[0].row) < NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE) {
            core->music_player_2.Start(AUDIO_SFX_PICK_UP_ITEM);
            InsertNameInputCharacter(core);
        } else {
            if (static_cast<i8>(core->sprites[0].column) <= 4) {
                if (core->keyboard_page == NEW_GAME_NAME_ENTRY_PAGE_COUNT - 1)
                    core->keyboard_page = NAME_INPUT_PAGE_1;
                else
                    core->keyboard_page++;
                core->keyboard_redraw_pending = 1;
                core->music_player_2.Start(AUDIO_SFX_PAGE_ADVANCE);
            } else if (static_cast<u8>(core->sprites[0].column - 5) <= 4) {
                if (core->keyboard_page == NAME_INPUT_PAGE_1)
                    core->keyboard_page = NEW_GAME_NAME_ENTRY_PAGE_COUNT - 1;
                else
                    core->keyboard_page--;
                core->keyboard_redraw_pending = 1;
                core->music_player_2.Start(AUDIO_SFX_PAGE_ADVANCE);
            } else {
                if (NormalizeNameInput(core)) {
                    core->confirmation_active = 1;
                    core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                } else
                    core->music_player_2.Start(AUDIO_SFX_ERROR);
            }
        }
    } else if (buttons & B_BUTTON) {
        if (core->sprites[1].column != 0) {
#if NAME_INPUT_CHARACTER_BYTES == 2
            core->sprites[1].column--;
            EraseNameInputCharacter(core, core->sprites[1].column);
#elif NAME_INPUT_CHARACTER_BYTES == 1
            EraseNameInputCharacter(core, core->sprites[1].column);
            core->sprites[1].column--;
#endif
            core->music_player_2.Start(AUDIO_SFX_THROW_ITEM);
        } else {
            u8 placeholder_count = 0;
#if NAME_INPUT_CHARACTER_BYTES == 2
            for (int index = 0; index < NAME_INPUT_BYTES; index += 2) {
                u16 character = (static_cast<u8>(core->name[index]) << 8)
                    | static_cast<u8>(core->name[index + 1]);
                if (character == 0x8151)
                    placeholder_count++;
            }
#elif NAME_INPUT_CHARACTER_BYTES == 1
            for (int index = 0; index < NAME_INPUT_BYTES; index++)
                if (core->name[index] == '_')
                    placeholder_count++;
#endif
            if (placeholder_count == NAME_INPUT_CHARACTERS)
                core->music_player_2.Start(AUDIO_SFX_ERROR);
            else {
                EraseNameInputCharacter(core, 0);
                core->music_player_2.Start(AUDIO_SFX_THROW_ITEM);
            }
        }
#if NAME_INPUT_CHARACTER_BYTES == 2
    } else if (buttons & SELECT_BUTTON) {
        if (core->keyboard_page == NEW_GAME_NAME_ENTRY_PAGE_COUNT - 1)
            core->keyboard_page = NAME_INPUT_PAGE_1;
        else
            core->keyboard_page++;
        core->keyboard_redraw_pending = 1;
        core->music_player_2.Start(AUDIO_SFX_PAGE_ADVANCE);
#endif
    } else if (buttons & START_BUTTON) {
        if (static_cast<i8>(core->sprites[0].row) == NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE
                && static_cast<i8>(core->sprites[0].column) > 9
                && static_cast<i8>(core->sprites[0].column) <= 14) {
#if NAME_INPUT_CHARACTER_BYTES == 2
            if (NormalizeNameInput(core))
                core->confirmation_active = 1;
            core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
#elif NAME_INPUT_CHARACTER_BYTES == 1
            if (NormalizeNameInput(core)) {
                core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                core->confirmation_active = 1;
            } else
                core->music_player_2.Start(AUDIO_SFX_ERROR);
#endif
        } else {
            core->sprites[0].column = NAME_INPUT_CONFIRM_COLUMN;
            core->sprites[0].row = NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE;
            core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
        }
    } else if (shoulders & (L_BUTTON >> 8)) {
        if (core->sprites[1].column != 0)
            core->sprites[1].column--;
        core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
    } else if (shoulders & (R_BUTTON >> 8)) {
        if (core->sprites[1].column != NAME_INPUT_LAST_CHARACTER)
            core->sprites[1].column++;
        core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
    }
}

void UpdateNameInputConfirmation(NewGameNameInputCore * core)
{
    if (core->confirmation_active != 0) {
        i32 previous_state = core->ui_state->GetState();
        UiStateOwner * ui = core->ui_state;
        HardwareCoreState * state = static_cast<HardwareCoreState *>(
            GetHardwareCoreState(&core->state));
        HardwareSpriteBufferState * sprites =
            GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display =
            GetHardwareDisplayState(&core->state);
        HardwareLinkedList * links = GetHardwareCommandList(&core->state);
        HardwareInterruptList * manager = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        switch (ui->Update(&state->input, sprites, display, links, manager, music)) {
        case UI_WINDOW_HIDDEN:
            if (core->resume_editing_pending) {
                core->confirmation_active = 0;
                core->resume_editing_pending = 0;
            }
            if (core->accept_name_pending) {
                core->accept_name_pending = 0;
                core->finished = 1;
                strcpy(core->name, core->normalized_name);
            }
            OpenUiWindow(core->ui_state);
            break;
        case UI_WINDOW_READY:
            switch (previous_state) {
            default:
                CloseUiWindow(core->ui_state);
                break;
            case UI_WINDOW_OPENING:
                if (core->confirmation_active == 1) {
                    SetUiWindowPromptChoices(core->ui_state,
                        gText_NewGameNameEntry_Confirm, gText_NewGameNameEntry_Yes,
                        gText_NewGameNameEntry_No, nullptr, nullptr, nullptr);
                }
                break;
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
                break;
            case UI_WINDOW_CHOICES:
                {
                    u32 selection = core->ui_state->GetChoiceResult();
                    switch (selection) {
                    case CHOICE_OPTION_1:
                        core->accept_name_pending = selection;
                        break;
                    case CHOICE_OPTION_2:
                        core->resume_editing_pending = 1;
                        break;
                    }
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
}

NewGameNameInputScene::NewGameNameInputScene(char const * prompt,
    char const * initial_name)
{
    core = new NewGameNameInputCore(prompt, initial_name);
}

NewGameNameInputScene::~NewGameNameInputScene()
{
    delete core;
}

SceneTransitionOwner NewGameNameInputScene::Run()
{
    return RunNameInputCore(core);
}

char const * NewGameNameInputScene::GetName() const
{
    return core->name;
}

char const * GetNameInputCoreName(NewGameNameInputCore const * core)
{
    return core->name;
}
