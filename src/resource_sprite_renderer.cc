#include "resource_sprite_renderer.hh"

extern char const gResourceSpriteRendererBadAlloc[] = "bad_alloc";

// Each cell stores the width and height as shifts from eight pixels.
#define PACK_SPRITE_CELL_PAIR(width0, height0, width1, height1) \
    ((width0) | ((height0) << 2) | ((width1) << 4) | ((height1) << 6))

u8 const gResourceSpritePackedCellSizes[] = {
    // Square
    PACK_SPRITE_CELL_PAIR(0, 0, 1, 1), PACK_SPRITE_CELL_PAIR(2, 2, 3, 3),
    // Horizontal
    PACK_SPRITE_CELL_PAIR(1, 0, 2, 0), PACK_SPRITE_CELL_PAIR(2, 1, 3, 2),
    // Vertical
    PACK_SPRITE_CELL_PAIR(0, 1, 0, 2), PACK_SPRITE_CELL_PAIR(1, 2, 2, 3),
};

#undef PACK_SPRITE_CELL_PAIR
