#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_CHICKEN_RIGHT_PORTRAITS_TILE_FILES "graphics/archives/festival_chicken_right_portraits/festival_chicken_right_portraits_tiles.4bpp"
#define FESTIVAL_CHICKEN_RIGHT_PORTRAITS_PALETTE_FILES "graphics/archives/festival_chicken_right_portraits/festival_chicken_right_portraits_palettes.gbapal"

const struct FestivalChickenRightPortraitsArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[9];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_CHICKEN_RIGHT_PORTRAITS_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_CHICKEN_RIGHT_PORTRAITS_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gChickenFestivalRightFacingPortraitArchive = {
    .selection_count = ARRAY_COUNT(gChickenFestivalRightFacingPortraitArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gChickenFestivalRightFacingPortraitArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 9, 0, 110, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gChickenFestivalRightFacingPortraitArchive.sprites),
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
    .tile_count = sizeof(gChickenFestivalRightFacingPortraitArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_CHICKEN_RIGHT_PORTRAITS_TILE_FILES),
    .palette_count = sizeof(gChickenFestivalRightFacingPortraitArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_CHICKEN_RIGHT_PORTRAITS_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gChickenFestivalRightFacingPortraitArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef FESTIVAL_CHICKEN_RIGHT_PORTRAITS_TILE_FILES
#undef FESTIVAL_CHICKEN_RIGHT_PORTRAITS_PALETTE_FILES
