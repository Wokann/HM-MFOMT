#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define INTRO_TITLE_SCREEN_TILE_FILES \
    "graphics/archives/intro_title_screen/title_tiles.8bpp", \
    "graphics/archives/intro_title_screen/title_frame_tiles.4bpp", \
    "graphics/archives/intro_title_screen/title_copyright.4bpp"
#define INTRO_TITLE_SCREEN_PALETTE_FILES \
    "graphics/archives/intro_title_screen/title_logo_palette.gbapal", \
    "graphics/archives/intro_title_screen/title_frame_palettes.gbapal", \
    "graphics/archives/intro_title_screen/title_copyright.gbapal"

const struct IntroTitleScreenArchive
{
    u32 selection_count;
#if defined(REGION_JP)
    struct IndexedResourceArchiveEntry selections[9];
#elif defined(REGION_US)
    struct IndexedResourceArchiveEntry selections[8];
#endif
    u32 group_count;
#if defined(REGION_JP)
    struct IndexedResourceArchiveGroupDescriptor groups[11];
#elif defined(REGION_US)
    struct IndexedResourceArchiveGroupDescriptor groups[10];
#endif
    u32 sprite_count;
#if defined(REGION_JP)
    struct HardwareSpriteOamRecord sprites[48];
#elif defined(REGION_US)
    struct HardwareSpriteOamRecord sprites[46];
#endif
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(INTRO_TITLE_SCREEN_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(INTRO_TITLE_SCREEN_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
#if defined(REGION_JP)
    struct IndexedResourceEntry frames[17];
#elif defined(REGION_US)
    struct IndexedResourceEntry frames[16];
#endif
} gIntroTitleScreenArchive = {
    .selection_count = ARRAY_COUNT(gIntroTitleScreenArchive.selections),
    .selections = {
#if defined(REGION_JP)
        {  1,  0 },
        {  1,  1 },
        {  1,  2 },
        {  4,  3 },
        {  2,  7 },
        {  1,  9 },
        {  4, 10 },
        {  2, 14 },
        {  1, 16 },
#elif defined(REGION_US)
        {  1,  0 },
        {  1,  1 },
        {  4,  2 },
        {  2,  6 },
        {  1,  8 },
        {  4,  9 },
        {  2, 13 },
        {  1, 15 },
#endif
    },
    .group_count = ARRAY_COUNT(gIntroTitleScreenArchive.groups),
    .groups = {
        // Sprite count and offset, tile count and offset, palette count and offset, auxiliary data.
#if defined(REGION_JP)
        { 13,  0, 270,   0, 16,  0,  0,  0 },
        { 20, 13, 458, 270, 16,  0,  0,  0 },
        {  3, 33,  20, 728,  1, 16,  0,  0 },
        {  3, 36,  20, 728,  1, 16,  0,  0 },
        {  3, 39,  20, 728,  1, 16,  0,  0 },
        {  0,  0,   0,   0,  0,  0,  0,  0 },
        {  3, 33,  20, 748,  1, 16,  0,  0 },
        {  3, 36,  20, 748,  1, 16,  0,  0 },
        {  3, 39,  20, 748,  1, 16,  0,  0 },
        {  0,  0,   0,   0,  0,  0,  0,  0 },
        {  6, 42,  42, 768,  1, 17,  0,  0 },
#elif defined(REGION_US)
        { 17,  0, 474,   0, 16,  0,  0,  0 },
        {  3, 17,  14, 474,  1, 16,  0,  0 },
        {  3, 20,  14, 474,  1, 16,  0,  0 },
        {  3, 23,  14, 474,  1, 16,  0,  0 },
        {  0,  0,   0,   0,  0,  0,  0,  0 },
        {  4, 26,  21, 488,  1, 17,  0,  0 },
        {  4, 30,  21, 488,  1, 17,  0,  0 },
        {  4, 34,  21, 488,  1, 17,  0,  0 },
        {  0,  0,   0,   0,  0,  0,  0,  0 },
        {  8, 38,  60, 509,  1, 18,  0,  0 },
#endif
    },
    .sprite_count = ARRAY_COUNT(gIntroTitleScreenArchive.sprites),
    .sprites = {
#if defined(REGION_JP)
        { .x = -84, .y = 8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3, .color_mode = 1 },
        { .x = -20, .y = 8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 64 },
        { .x = -84, .y = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 128 },
        { .x = -52, .y = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 144 },
        { .x = -20, .y = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 160 },
        { .x = 12, .y = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 176 },
        { .x = 44, .y = 8, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 192 },
        { .x = 76, .y = 8, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 224 },
        { .x = 44, .y = 40, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 232 },
        { .x = 76, .y = 40, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 248 },
        { .x = -36, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 252 },
        { .x = -4, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 260 },
        { .x = 28, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 268 },
        { .x = -120, .y = -26, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1 },
        { .x = -104, .y = -26, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 16 },
        { .x = -120, .y = 6, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 24 },
        { .x = -104, .y = 6, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 32 },
        { .x = -120, .y = 22, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 36 },
        { .x = -104, .y = 22, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .color_mode = 1 },
        { .x = -104, .y = -34, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 40 },
        { .x = -96, .y = -33, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 42 },
        { .x = -96, .y = -1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 106 },
        { .x = -64, .y = -1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 122 },
        { .x = -96, .y = 15, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 138 },
        { .x = -64, .y = 15, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 146 },
        { .x = -32, .y = -33, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 154 },
        { .x = 32, .y = -33, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_3, .color_mode = 1, .tile_index = 282 },
        { .x = 96, .y = -25, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 410 },
        { .x = 112, .y = -25, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 426 },
        { .x = 96, .y = 7, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 434 },
        { .x = 112, .y = 7, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 36 },
        { .x = 64, .y = 31, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 442 },
        { .x = -8, .y = 31, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 450 },
        { .x = 0, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 0, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 1, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 0, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 2, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = -83, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = -51, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = -19, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 13, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 45, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 77, .y = 0, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .tile_index = 40 },
#elif defined(REGION_US)
        { .x = -39, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1 },
        { .x = -7, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 32 },
        { .x = -79, .y = 32, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 64 },
        { .x = -47, .y = 32, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 96 },
        { .x = -15, .y = 32, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 128 },
        { .x = 17, .y = 32, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 160 },
        { .x = 25, .y = 0, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 192 },
        { .x = 41, .y = 0, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .color_mode = 1, .tile_index = 208 },
        { .x = 48, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 216 },
        { .x = 49, .y = 32, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 248 },
        { .x = -71, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 280 },
        { .x = -79, .y = 24, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .color_mode = 1, .tile_index = 312 },
        { .x = -79, .y = 64, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 314 },
        { .x = -47, .y = 64, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 346 },
        { .x = -15, .y = 64, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 378 },
        { .x = 17, .y = 64, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 410 },
        { .x = 49, .y = 64, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_2, .color_mode = 1, .tile_index = 442 },
        { .x = 0, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 0, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .tile_index = 12 },
        { .x = 0, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 1, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .tile_index = 12 },
        { .x = 0, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .x = 48, .y = 2, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_0, .tile_index = 12 },
        { .x = 0, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 41, .y = -8, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .tile_index = 20 },
        { .x = 0, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 1, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 41, .y = -7, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .tile_index = 20 },
        { .x = 0, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = 2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .y = 2, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 41, .y = -6, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_0, .tile_index = 20 },
        { .x = -104, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = -72, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = -40, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = -8, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 24, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 56, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 40 },
        { .x = 88, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 48 },
        { .x = 104, .y = 0, .shape = ST_OAM_SQUARE, .size = ST_OAM_SIZE_1, .tile_index = 56 },
#endif
    },
    .tile_count = sizeof(gIntroTitleScreenArchive.tiles) / 32,
    .tiles = INCBIN_U32(INTRO_TITLE_SCREEN_TILE_FILES),
    .palette_count = sizeof(gIntroTitleScreenArchive.palettes) / 32,
    .palettes = INCBIN_U32(INTRO_TITLE_SCREEN_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gIntroTitleScreenArchive.frames),
    .frames = {
#if defined(REGION_JP)
        {  0,  4 },
        {  1,  4 },
        {  2,  4 },
        {  2, 10 },
        {  3, 10 },
        {  4, 10 },
        {  3, 10 },
        {  2,  4 },
        {  5,  4 },
        {  6,  0 },
        {  6, 10 },
        {  7, 10 },
        {  8, 10 },
        {  7, 10 },
        {  6,  4 },
        {  9,  4 },
        { 10,  1 },
#elif defined(REGION_US)
        {  0,  4 },
        {  1,  4 },
        {  1, 10 },
        {  2, 10 },
        {  3, 10 },
        {  2, 10 },
        {  1,  4 },
        {  4,  4 },
        {  5,  4 },
        {  5, 10 },
        {  6, 10 },
        {  7, 10 },
        {  6, 10 },
        {  5,  4 },
        {  8,  4 },
        {  9,  0 },
#endif
    },
};

#undef INTRO_TITLE_SCREEN_TILE_FILES
#undef INTRO_TITLE_SCREEN_PALETTE_FILES
