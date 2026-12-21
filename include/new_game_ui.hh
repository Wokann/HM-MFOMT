#ifndef NEW_GAME_UI_HH
#define NEW_GAME_UI_HH

#include "sprite_oam.h"

// Menu positions wrap to the hardware coordinate widths. Archive records
// hold signed offsets until they are copied to a menu sprite.
struct NewGameMenuSpriteAttributes {
    union {
        HardwareSpriteOamEntry bits;
        HardwareSpriteOamWords words;
        // Preserve a sprite archive record when copying it into menu OAM.
        HardwareSpriteOamRecord archive_record;
    };
};

#endif // NEW_GAME_UI_HH
