#ifndef HARDWARE_SPRITE_BUFFER_HH
#define HARDWARE_SPRITE_BUFFER_HH

#include "types.h"

// OAM field values, using the hardware names shared with pokeemerald.
#define ST_OAM_OBJ_NORMAL 0
#define ST_OAM_OBJ_BLEND 1
#define ST_OAM_OBJ_WINDOW 2
#define ST_OAM_SQUARE 0
#define ST_OAM_H_RECTANGLE 1
#define ST_OAM_V_RECTANGLE 2
#define ST_OAM_SIZE_0 0
#define ST_OAM_SIZE_1 1
#define ST_OAM_SIZE_2 2
#define ST_OAM_SIZE_3 3

// The indexed sprite archive and the hardware buffer use the same native
// eight-byte OAM record. Coordinates are signed offsets in archive records;
// hardware writes retain their wrapped eight-/nine-bit representation.
// The top two matrix-index bits are the flip bits in non-affine mode.
struct HardwareSpriteOamRecord {
    i32 y : 8;
    u32 affine_mode : 2;
    u32 object_mode : 2;
    u32 mosaic : 1;
    u32 color_mode : 1;
    u32 shape : 2;
    i32 x : 9;
    u32 affine_index_low : 3;
    u32 horizontal_flip : 1;
    u32 vertical_flip : 1;
    u32 size : 2;
    u16 tile_index : 10;
    u16 priority : 2;
    u16 palette_bank : 4;
    u16 affine_coefficient;
};

#endif
