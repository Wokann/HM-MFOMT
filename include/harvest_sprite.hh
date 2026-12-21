#ifndef HARVEST_SPRITE_HH
#define HARVEST_SPRITE_HH

#include "prelude.h"

// The hut initializer reads three bytes from each four-byte record.
// The last byte is natural record alignment, not a separate runtime field.
struct ALIGN(4) HarvestSpriteHutPosition
{
    u8 x;
    u8 y;
    u8 facing;
};


extern "C" HarvestSpriteHutPosition const gHarvestSpriteHutPositions[7];

#endif // HARVEST_SPRITE_HH
