#include "game_menu_panels.hh"

extern char const gGameMenuPanelsBadAlloc[] = "bad_alloc";

// Pixel coordinates: header, then cells 1..8 in selection order.
MenuGridPosition const gMenuGridPositions[9] = {
    { 16, 16 },
    { 16, 48 }, { 40, 48 }, { 64, 48 }, { 88, 48 },
    { 16, 80 }, { 40, 80 }, { 64, 80 }, { 88, 80 },
};

// Native text drawers copy one word, then read x/y as separate bytes to
// address a tilemap at y * 64 + x * 2. The aligned type supplies tail padding.
// Tile coordinates use the same header/cell selection order.
MenuGridPosition const gMenuGridTilePositions[9] = {
    { 2, 1 },
    { 2, 5 }, { 5, 5 }, { 8, 5 }, { 11, 5 },
    { 2, 9 }, { 5, 9 }, { 8, 9 }, { 11, 9 },
};
