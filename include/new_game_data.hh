#ifndef NEW_GAME_DATA_HH
#define NEW_GAME_DATA_HH

// Each keyboard row holds up to fifteen two-byte cells followed by NUL.
// A cell contains a JP glyph or an overseas character and its spacing byte.
// Rows and pages are two views of the same serialized character table.
#define NEW_GAME_NAME_ENTRY_PAGE_COUNT 3
#define NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE 6
#define NEW_GAME_NAME_ENTRY_ROW_COUNT (NEW_GAME_NAME_ENTRY_PAGE_COUNT * NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE)
#define NEW_GAME_NAME_ENTRY_ROW_WIDTH 31

#include "prelude.h"

enum NewGameMenuRow {
    NEW_GAME_ROW_DIARY,
    NEW_GAME_ROW_SAVE_SLOT,
    NEW_GAME_ROW_CONTROLS,
    NEW_GAME_ROW_CLOCK,
    NEW_GAME_ROW_PORTRAIT,
    NEW_GAME_ROW_NAMEPLATE,
    NEW_GAME_ROW_COUNT,
};

// The renderer advances by one three-pointer row and draws its labels at
// X=16, 128 and 192. Keep the original regional text-pointer reuse.
struct NewGameMenuLabelRow
{
    char const * label;
    char const * left_choice;
    char const * right_choice;
};

// Rendering reads complete rows. Character insertion indexes the same table
// by page, row and byte column.
union NewGameNameEntryCharacterTable {
    char rows[NEW_GAME_NAME_ENTRY_ROW_COUNT][NEW_GAME_NAME_ENTRY_ROW_WIDTH];
    char page_bytes[NEW_GAME_NAME_ENTRY_PAGE_COUNT][NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE * NEW_GAME_NAME_ENTRY_ROW_WIDTH];
    char bytes[NEW_GAME_NAME_ENTRY_ROW_COUNT * NEW_GAME_NAME_ENTRY_ROW_WIDTH];
} __attribute__((packed));

#endif // NEW_GAME_DATA_HH
