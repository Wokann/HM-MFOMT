#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_NEW_YEAR_SUNRISE_TILE_FILES "graphics/archives/festival_new_year_sunrise/festival_new_year_sunrise_tiles.4bpp"
#define FESTIVAL_NEW_YEAR_SUNRISE_PALETTE_FILES "graphics/archives/festival_new_year_sunrise/festival_new_year_sunrise_palettes.gbapal"

const struct FestivalNewYearSunriseArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[36];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_NEW_YEAR_SUNRISE_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_NEW_YEAR_SUNRISE_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gNewYearSunriseSpriteArchive = {
    .selection_count = ARRAY_COUNT(gNewYearSunriseSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gNewYearSunriseSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 36, 0, 49, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gNewYearSunriseSpriteArchive.sprites),
    .sprites = {
        { .x = -56, .y = -56, .size = ST_OAM_SIZE_2, .priority = 2 },
        { .x = -24, .y = -56, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16, .priority = 2 },
        { .x = -8, .y = -56, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 24, .priority = 2 },
        { .x = -56, .y = -24, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 28, .priority = 2 },
        { .x = -24, .y = -24, .size = ST_OAM_SIZE_1, .tile_index = 36, .priority = 2 },
        { .x = -8, .y = -24, .shape = ST_OAM_V_RECTANGLE, .tile_index = 40, .priority = 2 },
        { .x = -56, .y = -8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 42, .priority = 2 },
        { .x = -24, .y = -8, .shape = ST_OAM_H_RECTANGLE, .tile_index = 46, .priority = 2 },
        { .x = -8, .y = -8, .tile_index = 48, .priority = 2 },
        { .x = 24, .y = -56, .size = ST_OAM_SIZE_2, .horizontal_flip = 1, .priority = 2 },
        { .x = 8, .y = -56, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .horizontal_flip = 1, .tile_index = 16, .priority = 2 },
        { .y = -56, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .horizontal_flip = 1, .tile_index = 24, .priority = 2 },
        { .x = 24, .y = -24, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .horizontal_flip = 1, .tile_index = 28, .priority = 2 },
        { .x = 8, .y = -24, .size = ST_OAM_SIZE_1, .horizontal_flip = 1, .tile_index = 36, .priority = 2 },
        { .y = -24, .shape = ST_OAM_V_RECTANGLE, .horizontal_flip = 1, .tile_index = 40, .priority = 2 },
        { .x = 24, .y = -8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .horizontal_flip = 1, .tile_index = 42, .priority = 2 },
        { .x = 8, .y = -8, .shape = ST_OAM_H_RECTANGLE, .horizontal_flip = 1, .tile_index = 46, .priority = 2 },
        { .y = -8, .horizontal_flip = 1, .tile_index = 48, .priority = 2 },
        { .x = -56, .y = 24, .size = ST_OAM_SIZE_2, .vertical_flip = 1, .priority = 2 },
        { .x = -24, .y = 24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .vertical_flip = 1, .tile_index = 16, .priority = 2 },
        { .x = -8, .y = 24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .vertical_flip = 1, .tile_index = 24, .priority = 2 },
        { .x = -56, .y = 8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .vertical_flip = 1, .tile_index = 28, .priority = 2 },
        { .x = -24, .y = 8, .size = ST_OAM_SIZE_1, .vertical_flip = 1, .tile_index = 36, .priority = 2 },
        { .x = -8, .y = 8, .shape = ST_OAM_V_RECTANGLE, .vertical_flip = 1, .tile_index = 40, .priority = 2 },
        { .x = -56, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .vertical_flip = 1, .tile_index = 42, .priority = 2 },
        { .x = -24, .shape = ST_OAM_H_RECTANGLE, .vertical_flip = 1, .tile_index = 46, .priority = 2 },
        { .x = -8, .vertical_flip = 1, .tile_index = 48, .priority = 2 },
        { .x = 24, .y = 24, .size = ST_OAM_SIZE_2, .horizontal_flip = 1, .vertical_flip = 1, .priority = 2 },
        { .x = 8, .y = 24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 16, .priority = 2 },
        { .y = 24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 24, .priority = 2 },
        { .x = 24, .y = 8, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 28, .priority = 2 },
        { .x = 8, .y = 8, .size = ST_OAM_SIZE_1, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 36, .priority = 2 },
        { .y = 8, .shape = ST_OAM_V_RECTANGLE, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 40, .priority = 2 },
        { .x = 24, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 42, .priority = 2 },
        { .x = 8, .shape = ST_OAM_H_RECTANGLE, .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 46, .priority = 2 },
        { .horizontal_flip = 1, .vertical_flip = 1, .tile_index = 48, .priority = 2 },
    },
    .tile_count = sizeof(gNewYearSunriseSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_NEW_YEAR_SUNRISE_TILE_FILES),
    .palette_count = sizeof(gNewYearSunriseSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_NEW_YEAR_SUNRISE_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gNewYearSunriseSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 200 },
    },
};

#undef FESTIVAL_NEW_YEAR_SUNRISE_TILE_FILES
#undef FESTIVAL_NEW_YEAR_SUNRISE_PALETTE_FILES
