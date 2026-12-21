#ifndef GAME_MENU_PANELS_HH
#define GAME_MENU_PANELS_HH

#include "prelude.h"

// Each consumer selects pixel coordinates or tilemap coordinates.
struct ALIGN(4) MenuGridPosition {
    u8 const & GetX() const { return x; }
    u8 const & GetY() const { return y; }

    u8 x;
    u8 y;
};
extern MenuGridPosition const gMenuGridPositions[9];
extern MenuGridPosition const gMenuGridTilePositions[9];

#endif // GAME_MENU_PANELS_HH
