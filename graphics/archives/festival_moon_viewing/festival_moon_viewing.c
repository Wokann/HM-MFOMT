#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_MOON_VIEWING_TILE_FILES "graphics/archives/festival_moon_viewing/festival_moon_viewing_tiles.4bpp"
#define FESTIVAL_MOON_VIEWING_PALETTE_FILES "graphics/archives/festival_moon_viewing/festival_moon_viewing_palettes.gbapal"

const struct FestivalMoonViewingArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[9];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_MOON_VIEWING_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_MOON_VIEWING_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gMoonViewingSpriteArchive = {
    .selection_count = ARRAY_COUNT(gMoonViewingSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gMoonViewingSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 9, 0, 48, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMoonViewingSpriteArchive.sprites),
    .sprites = {
        { .x = -28, .y = -28, .size = ST_OAM_SIZE_2 },
        { .x = 4, .y = -28, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 20, .y = -28, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 24 },
        { .x = -28, .y = 4, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 28 },
        { .x = 4, .y = 4, .size = ST_OAM_SIZE_1, .tile_index = 36 },
        { .x = 20, .y = 4, .shape = ST_OAM_V_RECTANGLE, .tile_index = 40 },
        { .x = -28, .y = 20, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 42 },
        { .x = 4, .y = 20, .shape = ST_OAM_H_RECTANGLE, .tile_index = 46 },
        { .x = 20, .y = 20 },
    },
    .tile_count = sizeof(gMoonViewingSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_MOON_VIEWING_TILE_FILES),
    .palette_count = sizeof(gMoonViewingSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_MOON_VIEWING_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMoonViewingSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef FESTIVAL_MOON_VIEWING_TILE_FILES
#undef FESTIVAL_MOON_VIEWING_PALETTE_FILES
