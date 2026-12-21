#ifndef UI_TEXT_ROWS_HH
#define UI_TEXT_ROWS_HH

#include "prelude.h"
#include "smart_ptr.hh"
#include "font_draw.hh"
#include "gbaio.h"
#include "gbasvc.h"
#include "hardware_dma.hh"
#include "hardware_sprite_buffer.hh"
#include "hardware_linked_list.hh"
#include "obj_palette_pool.hh"
#include "obj_tile_collection.hh"
#include "utility/container_algorithms.hh"
#include <string.h>

struct UiDmaTransferQueue;

struct ALIGN(4) UiTextTileDimensions
{
    u16 width;
    u16 height;

    UiTextTileDimensions() {}
    UiTextTileDimensions(u16 first, u16 second) : width(first), height(second) {}

    // The tile routines take the GBA halfword pair as one word.
    u32 Pack() const
    {
        u32 packed;
        memcpy(&packed, this, sizeof(packed));
        return packed;
    }
};

// Text drawing leaves the first word untouched. The tile data starts
// immediately after it and is initialized by the caller.
template <u32 Width, u32 Height = 2>
struct UiTextTileBuffer {
    enum { TileWidth = Width, TileCount = Width * Height };

    UiTextTileBuffer() {}

    u32 TileBytes() const { return sizeof(tiles); }
    u32 const * TileData() const { return tiles; }

    void Clear()
    {
        UiTextTileDimensions size(Width, Height);
        Clear2DGfxBuffer(reinterpret_cast<u32 const &>(size), tiles, 0);
    }

    void ClearRect(u32 x, u32 y, u32 width, u32 height, u32 color)
    {
        UiTextTileDimensions size(Width, Height);
        Clear2DGfxBufferRect(size.Pack(), tiles,
            x, y, width, height, color);
    }

    void DrawString(i32 x, i32 y, char const * text)
    {
        UiTextTileDimensions size(Width, Height);
        DrawStringTo2DGfxBuffer(reinterpret_cast<u32 const &>(size), tiles,
            x, y, text);
    }

    void DrawLabel(char const * text)
    {
        DrawString(0, 0, text);
    }

    void DrawStringExt(i32 x, i32 y, char const * text, i32 background, i32 foreground)
    {
        UiTextTileDimensions size(Width, Height);
        DrawStringTo2DGfxBufferExt(reinterpret_cast<u32 const &>(size), tiles,
            x, y, text, background, foreground);
    }

    i32 DrawCharacter(i32 x, i32 y, i32 character)
    {
        UiTextTileDimensions size(Width, Height);
        return DrawCharacterGlyphTo2DGfxBuffer(size.Pack(), tiles,
            x, y, character);
    }

    void DrawCharacterExt(i32 x, i32 y, i32 character, i32 background, i32 foreground)
    {
        UiTextTileDimensions size(Width, Height);
        DrawCharacterGlyphTo2DGfxBufferExt(reinterpret_cast<u32 const &>(size), tiles,
            x, y, character, background, foreground);
    }

    u32 unk_00;
    u32 tiles[TileCount * (TILE_SIZE_4BPP / sizeof(u32))];
};

#if defined(REGION_JP)
typedef UiTextTileBuffer<2> UiMenuGlyphCell;
#elif defined(REGION_US)
typedef UiTextTileBuffer<1> UiMenuGlyphCell;
#endif

#if defined(REGION_JP)
typedef UiTextTileBuffer<2> UiSpriteGlyphBuffer;
#elif defined(REGION_US)
typedef UiTextTileBuffer<1> UiSpriteGlyphBuffer;
#endif

// Menu headings use 16x16 sprites for full-width or mixed text, 8x16 otherwise.
#if defined(REGION_JP)
enum { MENU_TEXT_SHAPE = ST_OAM_SQUARE, MENU_TEXT_SIZE = ST_OAM_SIZE_1, MENU_TEXT_TILE_WIDTH = 2 };
#elif defined(REGION_US)
enum { MENU_TEXT_SHAPE = ST_OAM_V_RECTANGLE, MENU_TEXT_SIZE = ST_OAM_SIZE_0, MENU_TEXT_TILE_WIDTH = 1 };
#endif


// Dialogue output owns three rows of seven glyph buffers.
struct UiTextRowEntry
{
    SmartPtr<UiTextTileBuffer<4> > pixels;
    ObjTileCollectionEntry state;
    bool changed;
    UiTextRowEntry() : pixels(new UiTextTileBuffer<4>), changed(false) {}
};

struct UiTextRow
{
    UiTextRowEntry entries[7];
    UiTextRowEntry & Entry(unsigned index) { return entries[index]; }
};

// Only the counted descriptors have been initialized.
struct UiDmaTransferQueue
{
    u32 count;
    DmaTransferDescriptor storage[8];

    UiDmaTransferQueue() : count(0) {}
    bool Empty() const { return count == 0; }
    ~UiDmaTransferQueue()
    {
        typedef __type_traits<DmaTransferDescriptor>::has_trivial_destructor Trait;
        DmaTransferDescriptor * last = storage + count;
        destroy_range_inl(storage, last, Trait());
    }
};

// The output base supplies native no-op cursor/page defaults and a byte-valued
// stop query. Concrete output storage below owns its three glyph rows.
// The input adapter below stores a copied key snapshot and a byte-valued gate;
// variable-store implementations still have additional native storage.
#pragma interface "ui_text_commands.hh"
struct UiTextOutput
{
    virtual ~UiTextOutput() {}
    virtual bool Emit(u32 code) = 0;
    virtual void CarriageReturn() {}
    virtual void LineFeed() {}
    virtual void NextPage() {}
    virtual u8 ShouldStop() { return false; }
};

#pragma interface "ui_text_commands.hh"
struct UiTextInput
{
    virtual ~UiTextInput() {}
    virtual bool Fast() { return false; }
    virtual bool WaitForInput() { return false; }
    virtual bool Resume() { return true; }
};

// A repeating BG tile upload. Alternating mode toggles its nibble mask each
// run; it is not compression. That mode requires at least one 32-byte tile.
#pragma interface "ui_text_commands.hh"
struct UiTextTileCopyCommand : HardwareLinkBase
{
    UiTextTileCopyCommand(u32 const *, u32 *, u32, bool);
    virtual bool Run();
    u32 const * source;
    u32 * destination;
    u16 tile_count : 14;
    u16 nibble_phase : 1;
    u16 alternate_nibbles : 1;
};

#pragma interface "ui_text_commands.hh"
struct UiTextRowOutput : UiTextOutput
{
    UiTextRowOutput(ObjPaletteCollectionEntry *, ObjTileCollection const &);
    virtual bool Emit(u32);
    virtual void CarriageReturn();
    virtual void LineFeed();
    virtual void NextPage();
    // Return the stored byte unchanged; do not normalize it to a C++ bool.
    virtual u8 ShouldStop();
    ObjPaletteCollectionEntry * palette;
    SmartPtr<UiTextRow> rows[3];
    u16 cursor_column;
    u16 cursor_row;
    u8 top_row;
    u8 pause_for_upload;
    u8 upload_pending;
    u8 page_has_text;
};

// The native UI update copies input.pressed into this word-sized snapshot.
// Only its low eight key bits are queried; allow_resume gates resumption.
#pragma interface "ui_text_commands.hh"
struct UiTextInputAdapter : UiTextInput
{
    virtual ~UiTextInputAdapter() {}
    UiTextInputAdapter(u32 const &, u8);
    virtual bool Fast();
    virtual bool WaitForInput();
    virtual bool Resume();
    u32 pressed;
    u8 allow_resume;
};

#pragma interface "ui_text_commands.hh"
struct UiDmaTransferCommand : HardwareLinkBase
{
    inline UiDmaTransferCommand(UiDmaTransferQueue & value);
    UiDmaTransferQueue * queue;
    virtual bool Run();
};

// Upload changed glyph buffers from the three physical rows and clear the pending flags.
static inline void UploadUiTextOutput(UiTextRowOutput * object)
{
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 7; ++column) {
            UiTextRowEntry & entry = object->rows[row]->Entry(column);
            if (entry.changed) {
                if (entry.state.HasHandle()) {
                    u32 const * pixels = entry.pixels->tiles;
                    u32 const index = entry.state.GetTileIndex();
                    CpuFastSet(pixels, OBJ_VRAM_TILES[index], 64);
                }
                entry.changed = false;
            }
        }
    }
    if (object->pause_for_upload)
        object->pause_for_upload = 0;
    if (object->upload_pending)
        object->upload_pending = 0;
}

#pragma interface "ui_text_commands.hh"
struct UiTextOutputUploadCommand : HardwareLinkBase
{
    inline UiTextOutputUploadCommand(UiTextRowOutput * const & value);
    virtual bool Run();
    UiTextRowOutput * output;
};

// One-shot window setup: a background screen block, border tile index,
// background palette bank and hand-cursor OBJ palette bank. The upper nine
// bits retain their previous value and still have no established meaning.
#pragma interface "ui_text_commands.hh"
struct UiTextWindowSetupCommand : HardwareLinkBase
{
    UiTextWindowSetupCommand(u32, u32, u32, u32);
    virtual bool Run();
    unsigned screen_block : 5;
    unsigned first_tile : 10;
    unsigned background_palette : 4;
    unsigned cursor_palette : 4;
    unsigned unk_0c_23 : 9;
};

static inline int GetUiTextPhysicalRow(UiTextRowOutput const * object, int row)
{
    int result = row + object->top_row;
    if (result > 2)
        result -= 3;
    return result;
}

static inline bool HasUiTextAdvanceKeys(u8 value)
{
    return value;
}

#endif // UI_TEXT_ROWS_HH
