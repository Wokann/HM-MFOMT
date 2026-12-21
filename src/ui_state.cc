#include "ui_state.hh"
#include "ui_graphics_sizes.hh"

enum
{
    UI_TEXT_LAYOUT_VARIANT_COUNT = 8,
    UI_TEXT_LAYOUT_SLOT_COUNT = 6,
};

// The layout table stores one packed byte per choice. Coordinates address
// three text rows and 28 glyph columns; bit seven has no verified meaning.
struct UiTextLayoutPosition
{
    u8 row : 2;
    u8 column : 5;
    u8 unknown : 1;
} PACKED;

// The empty-string fallback precedes the packed choice positions in ROM.
// The 4-byte type alignment supplies the three trailing ROM padding bytes.
struct UiTextLayoutPositionTable
{
    char empty_string;
    UiTextLayoutPosition positions[UI_TEXT_LAYOUT_VARIANT_COUNT][UI_TEXT_LAYOUT_SLOT_COUNT];
} ALIGN(4);

extern UiTextLayoutPositionTable const gUiTextLayoutPositionTable;

UiTextLayoutPositionTable const gUiTextLayoutPositionTable = {
    '\0',
    {
        { {0,  2, 0}, {1,  2, 0}, {0,  0, 0}, {0,  0, 0}, {0,  0, 0}, {0,  0, 0} },
        { {0,  2, 0}, {1,  2, 0}, {2,  2, 0}, {0,  0, 0}, {0,  0, 0}, {0,  0, 0} },
        { {0,  2, 0}, {1,  2, 0}, {0, 16, 0}, {1, 16, 0}, {0,  0, 0}, {0,  0, 0} },
        { {0,  2, 0}, {1,  2, 0}, {2,  2, 0}, {0, 16, 0}, {1, 16, 0}, {0,  0, 0} },
        { {0,  2, 0}, {1,  2, 0}, {2,  2, 0}, {0, 16, 0}, {1, 16, 0}, {2, 16, 0} },
        { {1,  2, 0}, {2,  2, 0}, {0,  0, 0}, {0,  0, 0}, {0,  0, 0}, {0,  0, 0} },
        { {1,  2, 0}, {2,  2, 0}, {1, 16, 0}, {0,  0, 0}, {0,  0, 0}, {0,  0, 0} },
        { {1,  2, 0}, {2,  2, 0}, {1, 16, 0}, {2, 16, 0}, {0,  0, 0}, {0,  0, 0} },
    },
};

u32 const * const gUiSharedTiles = gUiSharedTileData;
u32 const gUiSharedTileByteCount = UI_SHARED_TILE_BYTES;
u16 const * const gUiSharedPalette = gUiSharedPaletteData;
u32 const gUiSharedPaletteByteCount = UI_SHARED_PALETTE_BYTES;
