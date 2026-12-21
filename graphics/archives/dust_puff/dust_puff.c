#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define DUST_PUFF_TILE_FILES "graphics/archives/dust_puff/dust_puff_tiles.4bpp"
#define DUST_PUFF_PALETTE_FILES "graphics/archives/dust_puff/dust_puff_palettes.gbapal"

const struct DustPuffArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[3];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[10];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[11];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(DUST_PUFF_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(DUST_PUFF_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[11];
} gMinigameDustPuffArchive = {
    .selection_count = ARRAY_COUNT(gMinigameDustPuffArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4, 0 },
        { 4, 4 },
        { 3, 8 },
    },
    .group_count = ARRAY_COUNT(gMinigameDustPuffArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1,  0, 4,  0, 1, 0, 0, 0 },
        { 2,  1, 6,  4, 1, 0, 0, 0 },
        { 1,  3, 4, 10, 1, 0, 0, 0 },
        { 1,  4, 1, 14, 1, 0, 0, 0 },
        { 1,  5, 4, 15, 1, 1, 0, 0 },
        { 1,  6, 4, 19, 1, 1, 0, 0 },
        { 1,  7, 4, 23, 1, 1, 0, 0 },
        { 2,  8, 6, 27, 1, 1, 0, 0 },
        { 1, 10, 4, 33, 1, 1, 0, 0 },
        { 1, 10, 4, 37, 1, 1, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMinigameDustPuffArchive.sprites),
    .sprites = {
        { .x = 7, .y = -13, .size = ST_OAM_SIZE_1 },
        { .x = 13, .y = -16, .size = ST_OAM_SIZE_1 },
        { .x = 29, .y = -16, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = 26, .y = -13, .size = ST_OAM_SIZE_1 },
        { .y = -8 },
        { .x = -19, .y = -12, .size = ST_OAM_SIZE_1 },
        { .x = -22, .y = -11, .size = ST_OAM_SIZE_1 },
        { .x = -24, .y = -13, .size = ST_OAM_SIZE_1 },
        { .x = -9, .y = -8, .size = ST_OAM_SIZE_1 },
        { .x = 7, .y = -8, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = -10, .y = -14, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gMinigameDustPuffArchive.tiles) / 32,
    .tiles = INCBIN_U32(DUST_PUFF_TILE_FILES),
    .palette_count = sizeof(gMinigameDustPuffArchive.palettes) / 32,
    .palettes = INCBIN_U32(DUST_PUFF_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMinigameDustPuffArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 6 },
        { 1, 6 },
        { 2, 6 },
        { 3, 6 },
        { 5, 9 },
        { 6, 9 },
        { 3, 9 },
        { 4, 9 },
        { 7, 8 },
        { 8, 8 },
        { 9, 8 },
    },
};

#undef DUST_PUFF_TILE_FILES
#undef DUST_PUFF_PALETTE_FILES
