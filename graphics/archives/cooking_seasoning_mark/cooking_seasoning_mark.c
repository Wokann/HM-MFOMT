#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define COOKING_SEASONING_MARK_TILE_FILES "graphics/archives/cooking_seasoning_mark/cooking_seasoning_mark_tiles.4bpp"
#define COOKING_SEASONING_MARK_PALETTE_FILES "graphics/archives/cooking_seasoning_mark/cooking_seasoning_mark_palettes.gbapal"

const struct CookingSeasoningMarkArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[3];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(COOKING_SEASONING_MARK_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(COOKING_SEASONING_MARK_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gCookingSeasoningMarkArchive = {
    .selection_count = ARRAY_COUNT(gCookingSeasoningMarkArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4, 0 },
    },
    .group_count = ARRAY_COUNT(gCookingSeasoningMarkArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 3, 0, 20,  0, 1, 0, 0, 0 },
        { 3, 0, 20, 20, 1, 0, 0, 0 },
        { 0, 0,  0,  0, 0, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gCookingSeasoningMarkArchive.sprites),
    .sprites = {
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .size = ST_OAM_SIZE_1, .tile_index = 16 },
    },
    .tile_count = sizeof(gCookingSeasoningMarkArchive.tiles) / 32,
    .tiles = INCBIN_U32(COOKING_SEASONING_MARK_TILE_FILES),
    .palette_count = sizeof(gCookingSeasoningMarkArchive.palettes) / 32,
    .palettes = INCBIN_U32(COOKING_SEASONING_MARK_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gCookingSeasoningMarkArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 20 },
        { 1, 10 },
        { 2, 12 },
        { 1, 10 },
    },
};

#undef COOKING_SEASONING_MARK_TILE_FILES
#undef COOKING_SEASONING_MARK_PALETTE_FILES
