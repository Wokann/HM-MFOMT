#include "config.h"
#include <new>
#include "ui_text_rows.hh"
#include "ui_state.hh"
#include "font.hh"
#include "resource_handle.hh"
#include "ui_text_window.hh"

bool UiTextTileCopyCommand::Run()
{
    UiTextTileCopyCommand * command = this;
    u32 const * source = command->source;
    u32 * destination = command->destination;
    if (command->alternate_nibbles) {
        u32 * end = destination + command->tile_count * (TILE_SIZE_4BPP / sizeof(u32));
        u32 phase = command->nibble_phase ^ 1;
        command->nibble_phase = phase;
        u32 mask = 0x0F0F0F0Fu << (phase * 4);
        u32 alternate = ~mask;
        do {
            *destination++ = *source++ & mask;
            *destination++ = *source++ & alternate;
            *destination++ = *source++ & mask;
            *destination++ = *source++ & alternate;
            *destination++ = *source++ & mask;
            *destination++ = *source++ & alternate;
            *destination++ = *source++ & mask;
            *destination++ = *source++ & alternate;
        } while (destination != end);
        return true;
    }
    CpuFastSet(source, destination, command->tile_count * (TILE_SIZE_4BPP / sizeof(u32)));
    return false;
}

#ifdef UNIFY_REGIONS
static u32 DrawSpriteGlyph(u32 first_tile, u32 columns, u32 column, u32 code)
{
    UiTextTileBuffer<2> glyph;
    UiTextTileDimensions size(2, 2);
    u32 width = DrawCharacterGlyphTo2DGfxBufferExt(size.Pack(), glyph.tiles, 0, 0, code, 0, 1);
    if (column + width > columns)
        return columns;

    // Each OBJ stores its top row followed by its bottom row.
    for (u32 half = 0; half < width; ++half, ++column) {
        u32 tile = first_tile + (column / MENU_TEXT_TILE_WIDTH) * (2 * MENU_TEXT_TILE_WIDTH) + column % MENU_TEXT_TILE_WIDTH;
        CpuFastSet(glyph.tiles + half * FONT_TILE_ROWS, OBJ_VRAM_TILES[tile], FONT_TILE_ROWS);
        CpuFastSet(glyph.tiles + (half + 2) * FONT_TILE_ROWS, OBJ_VRAM_TILES[tile + MENU_TEXT_TILE_WIDTH], FONT_TILE_ROWS);
    }
    return column;
}

void DrawUiSpriteText(u32 first_tile, u32 columns, char const * text)
{
    FillHardwareDma3(0, OBJ_VRAM_TILES[first_tile], columns * 2 * TILE_SIZE_4BPP);
    u32 column = 0;
    u32 code = 0;
    while (*text && column < columns) {
        code = (code << 8) | static_cast<u8>(*text++);
        u32 next = DrawSpriteGlyph(first_tile, columns, column, code);
        if (next != column) {
            column = next;
            code = 0;
        }
    }
}

#else
// Keep the four-column tile check local so the glyph result stays live for the dirty flag.
static inline u32 DrawUiTextEntry(UiTextRowEntry & entry, u32 code, u32 column)
{
    if (column <= 3) {
        UiTextTileBuffer<4> * buffer = entry.pixels.Get();
        u32 x = (column & 3) * 8;
        u32 result = buffer->DrawCharacter(x, 0, code);
        if (result == 1 || result == 2)
            entry.changed = entry.state.HasHandle();
        return result;
    }
    return 0;
}
#endif

bool UiTextRowOutput::Emit(u32 code)
{
    u32 column = cursor_column;
    UiTextRow * row = rows[GetUiTextPhysicalRow(this, cursor_row)].Get();
#ifdef UNIFY_REGIONS
    FontGlyphTiles glyph;
    u32 advanced = DrawCharacterGlyph(&glyph, code);
    if (!advanced)
        return false;

    // A wide glyph can straddle two four-column sprites.
    for (u32 half = 0; half < advanced; ++half) {
        u32 x = column + half;
        if (x == 28)
            x = 0;
        UiTextRowEntry & entry = row->Entry(x / 4);
        u32 * pixels = entry.pixels->tiles + (x % 4) * FONT_TILE_ROWS;
        CpuFastSet(glyph + half * FONT_TILE_ROWS, pixels, FONT_TILE_ROWS);
        CpuFastSet(glyph + (half + 2) * FONT_TILE_ROWS, pixels + 4 * FONT_TILE_ROWS, FONT_TILE_ROWS);
        entry.changed = entry.state.HasHandle();
    }
#else
    UiTextRowEntry & entry = row->Entry(column >> 2);
    u32 advanced = DrawUiTextEntry(entry, code, column & 3);
    if (advanced == 0)
        return false;
    if (advanced > 2)
        return false;
#endif
    u32 next = column + advanced;
    if (next > 27)
        next %= 28;
    cursor_column = next;
    if (code != 0x20 && code != 0x8140)
        page_has_text = 1;
    upload_pending = 1;
    return true;
}

void UiTextRowOutput::CarriageReturn()
{
    cursor_column = 0;
}

void UiTextRowOutput::LineFeed()
{
    if (cursor_row <= 1)
        ++cursor_row;
    else {
        if (++top_row > 2)
            top_row = 0;
        int row = GetUiTextPhysicalRow(this, 2);
        UiTextRow * row_buffer = rows[row].Get();
        for (int column = 0; column < 7; ++column) {
            UiTextRowEntry & entry = row_buffer->Entry(column);
            entry.pixels->Clear();
            entry.changed = entry.state.HasHandle();
        }
        pause_for_upload = 1;
        upload_pending = 1;
    }
}

void UiTextRowOutput::NextPage()
{
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 7; ++column) {
            UiTextRowEntry & entry = rows[row]->Entry(column);
            entry.pixels->Clear();
            entry.changed = entry.state.HasHandle();
        }
    }
    cursor_row = 0;
    cursor_column = 0;
    pause_for_upload = 1;
    upload_pending = 1;
    page_has_text = 0;
}

u8 UiTextRowOutput::ShouldStop()
{
    return pause_for_upload;
}

bool UiTextInputAdapter::Fast()
{
    return HasUiTextAdvanceKeys(static_cast<u8>(pressed));
}

bool UiTextInputAdapter::WaitForInput()
{
    return true;
}

bool UiTextInputAdapter::Resume()
{
    return allow_resume && HasUiTextAdvanceKeys(static_cast<u8>(pressed));
}

bool UiTextWindowSetupCommand::Run()
{
    UiTextWindowSetupCommand * command = this;
    u16 tile = ((command->first_tile + 3) & 0x3FF) | (command->background_palette << 12);
    u32 fill = tile | (static_cast<u32>(tile) << 16);
    FillUiTextWindowTilemap(BG_SCREEN_BLOCKS[command->screen_block], fill);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[command->screen_block],
        16, 0, 14, 3, command->first_tile, command->background_palette);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[command->screen_block],
        0, 3, 30, 7, command->first_tile, command->background_palette);
    u32 palette = command->background_palette;
    CpuFastSet(gUiSharedPalette, BG_PLTT_BANKS[palette], PLTT_SIZE_4BPP / sizeof(u32));
    CpuFastSet(IndexedResourceArchive(&gUiHandCursorArchive).GetGroupData(0).palettes.data,
        OBJ_PLTT_BANKS[command->cursor_palette], PLTT_SIZE_4BPP / sizeof(u32));
    return false;
}
