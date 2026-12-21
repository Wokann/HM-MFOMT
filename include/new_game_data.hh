#ifndef NEW_GAME_DATA_HH
#define NEW_GAME_DATA_HH

#include "prelude.h"

// The renderer advances by one three-pointer row and draws its labels at
// X=16, 128 and 192. Keep the original regional text-pointer reuse.
struct NewGameMenuLabelRow
{
    char const * label;
    char const * left_choice;
    char const * right_choice;
};

#endif // NEW_GAME_DATA_HH
