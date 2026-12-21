#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_CHICKEN_MATCH_BACKDROP_TILE_FILES "graphics/archives/festival_chicken_match_backdrop/festival_chicken_match_backdrop_tiles.4bpp"
#define FESTIVAL_CHICKEN_MATCH_BACKDROP_PALETTE_FILES "graphics/archives/festival_chicken_match_backdrop/festival_chicken_match_backdrop_palettes.gbapal"

const struct FestivalChickenMatchBackdropArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[9];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_CHICKEN_MATCH_BACKDROP_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_CHICKEN_MATCH_BACKDROP_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[3];
} gChickenFestivalMatchBackdropArchive = {
    .selection_count = ARRAY_COUNT(gChickenFestivalMatchBackdropArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 3, 0 },
    },
    .group_count = ARRAY_COUNT(gChickenFestivalMatchBackdropArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 9, 0, 110,   0, 1, 0, 0, 0 },
        { 9, 0, 110, 110, 1, 0, 0, 0 },
        { 9, 0, 110, 220, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gChickenFestivalMatchBackdropArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_3 },
        { .x = 64, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 64 },
        { .x = 64, .y = 32, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 72 },
        { .y = 64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 80 },
        { .x = 32, .y = 64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 88 },
        { .x = 64, .y = 64, .size = ST_OAM_SIZE_1, .tile_index = 96 },
        { .y = 80, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 100 },
        { .x = 32, .y = 80, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 104 },
        { .x = 64, .y = 80, .shape = ST_OAM_H_RECTANGLE, .tile_index = 108 },
    },
    .tile_count = sizeof(gChickenFestivalMatchBackdropArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_CHICKEN_MATCH_BACKDROP_TILE_FILES),
    .palette_count = sizeof(gChickenFestivalMatchBackdropArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_CHICKEN_MATCH_BACKDROP_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gChickenFestivalMatchBackdropArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 4 },
        { 1, 4 },
        { 2, 4 },
    },
};

#undef FESTIVAL_CHICKEN_MATCH_BACKDROP_TILE_FILES
#undef FESTIVAL_CHICKEN_MATCH_BACKDROP_PALETTE_FILES
