#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FIREPLACE_TILE_FILES "graphics/archives/fireplace/fireplace_tiles.4bpp"
#define FIREPLACE_PALETTE_FILES "graphics/archives/fireplace/fireplace_palettes.gbapal"

const struct FireplaceArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[3];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[9];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FIREPLACE_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FIREPLACE_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[9];
} gWorldFireplaceSpriteArchive = {
    .selection_count = ARRAY_COUNT(gWorldFireplaceSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 4, 1 },
        { 4, 5 },
    },
    .group_count = ARRAY_COUNT(gWorldFireplaceSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 0, 4,  4, 1, 0, 0, 0 },
        { 1, 0, 4,  8, 1, 0, 0, 0 },
        { 1, 0, 4, 12, 1, 0, 0, 0 },
        { 1, 0, 4, 16, 1, 0, 0, 0 },
        { 1, 0, 4, 20, 1, 0, 0, 0 },
        { 1, 0, 4, 24, 1, 0, 0, 0 },
        { 1, 0, 4, 28, 1, 0, 0, 0 },
        { 1, 0, 4, 32, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWorldFireplaceSpriteArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1, .priority = 3 },
    },
    .tile_count = sizeof(gWorldFireplaceSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(FIREPLACE_TILE_FILES),
    .palette_count = sizeof(gWorldFireplaceSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(FIREPLACE_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWorldFireplaceSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 4 },
        { 1, 8 },
        { 2, 8 },
        { 3, 8 },
        { 4, 8 },
        { 5, 8 },
        { 6, 8 },
        { 7, 8 },
        { 8, 8 },
    },
};

#undef FIREPLACE_TILE_FILES
#undef FIREPLACE_PALETTE_FILES
