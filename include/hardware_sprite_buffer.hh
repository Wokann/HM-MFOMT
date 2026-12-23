#ifndef HARDWARE_SPRITE_BUFFER_HH
#define HARDWARE_SPRITE_BUFFER_HH

#include "prelude.h"
#include <string.h>

// OAM field values, using the hardware names shared with pokeemerald.
#define ST_OAM_AFFINE_NONE 0
#define ST_OAM_AFFINE_NORMAL 1
#define ST_OAM_AFFINE_HIDE 2
#define ST_OAM_AFFINE_DOUBLE 3
#define ST_OAM_OBJ_NORMAL 0
#define ST_OAM_OBJ_BLEND 1
#define ST_OAM_OBJ_WINDOW 2
#define ST_OAM_4BPP 0
#define ST_OAM_8BPP 1
#define ST_OAM_SQUARE 0
#define ST_OAM_H_RECTANGLE 1
#define ST_OAM_V_RECTANGLE 2
#define ST_OAM_SIZE_0 0
#define ST_OAM_SIZE_1 1
#define ST_OAM_SIZE_2 2
#define ST_OAM_SIZE_3 3

enum {
    OAM_SPRITE_INDEX_BITS = 7,
    OAM_SPRITE_COUNT = 1 << OAM_SPRITE_INDEX_BITS,
    OAM_SPRITE_INDEX_MASK = OAM_SPRITE_COUNT - 1,
    OAM_MATRIX_COUNT = 32,
    OAM_MATRIX_INDEX_MASK = OAM_MATRIX_COUNT - 1,
    OAM_PRIORITY_COUNT = 4,
    OAM_SHAPE_COUNT = 3,
    OAM_SIZE_COUNT = 4,
};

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

struct HardwareSpriteOamWords {
    u32 position_and_mode;
    u16 tile_palette;
    u16 affine_coefficient;
};

// The UI emitter updates attr1 as a halfword, not as the complete attr0/1
// word. Bits 9..13 select an affine matrix; their upper two bits are the
// non-affine horizontal/vertical flip flags. This view preserves both forms.
struct HardwareSpriteHorizontalAttribute {
    i16 x : 9;
    u16 affine_index : 5;
    u16 size : 2;
} __attribute__((packed, aligned(2)));

struct HardwareSpriteOamAttributes {
    u16 vertical;
    struct HardwareSpriteHorizontalAttribute horizontal;
    u16 tile_palette;
    u16 affine_coefficient;
};

// Buffered hardware slots can also be written a word or halfword at a time.
union HardwareSpriteOamSlot {
    struct HardwareSpriteOamRecord bits;
    struct HardwareSpriteOamWords words;
    struct HardwareSpriteOamAttributes halfwords;
};


struct HardwareSpriteBufferState {
    u8 sprite_count;
    u8 reset_sprite_count;
    u8 matrix_count;
    u8 reset_matrix_count;
    union HardwareSpriteOamSlot sprites[OAM_SPRITE_COUNT];
#ifdef __cplusplus
    HardwareSpriteBufferState(u8 initial_sprite_count, u8 initial_matrix_count);

    template<class Sprite>
    void AppendSprite(Sprite const & sprite)
    {
        u32 index = sprite_count;
        if (index < ARRAY_COUNT(sprites)) {
            // Copy attributes 0-2 without overwriting the shared affine matrix.
            HardwareSpriteOamSlot & slot = sprites[index];
            memcpy(&slot, &sprite, offsetof(Sprite, affine_coefficient));
            sprite_count = index + 1;
        }
    }
#endif
};


struct HardwareSpriteBufferParameters {
    u8 initial_sprite_count;
    u8 initial_matrix_count;
#ifdef __cplusplus
    HardwareSpriteBufferParameters(u8 sprites, u8 matrices)
        : initial_sprite_count(sprites), initial_matrix_count(matrices) {}
#endif
};
// The IWRAM renderer loads each width/height pair as one little-endian
// halfword. Keep the real two-byte layout in both C and old agbcp.
struct HardwareSpriteDimensions {
    u8 width;
    u8 height;
} PACKED ALIGN(2);


EXTERN_C

// Shape rows: square, horizontal, vertical. Columns are OAM size 0..3.
extern struct HardwareSpriteDimensions const gHardwareSpriteDimensions[OAM_SHAPE_COUNT][OAM_SIZE_COUNT];

void ResetHardwareSpriteBuffer(struct HardwareSpriteBufferState * object);
void WriteAndResetHardwareSpriteBuffer(struct HardwareSpriteBufferState * object);
void WriteAndResetHardwareSpriteBufferWithBios(struct HardwareSpriteBufferState * object);
void WriteAndResetPrioritizedHardwareSpriteBuffer(struct HardwareSpriteBufferState * object);


void WriteHardwareSpriteBuffer(struct HardwareSpriteBufferState * buffer);
void WriteHardwareSpriteBufferWithBios(struct HardwareSpriteBufferState * buffer);
void WritePrioritizedHardwareSpriteBuffer(struct HardwareSpriteBufferState * buffer);

EXTERN_C_END

#endif // HARDWARE_SPRITE_BUFFER_HH
