#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_CHICKEN_VERSUS_BADGE_TILE_FILES "graphics/archives/festival_chicken_versus_badge/festival_chicken_versus_badge_tiles.4bpp"
#define FESTIVAL_CHICKEN_VERSUS_BADGE_PALETTE_FILES "graphics/archives/festival_chicken_versus_badge/festival_chicken_versus_badge_palettes.gbapal"

const struct FestivalChickenVersusBadgeArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[18];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_CHICKEN_VERSUS_BADGE_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_CHICKEN_VERSUS_BADGE_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gChickenFestivalVersusBadgeArchive = {
    .selection_count = ARRAY_COUNT(gChickenFestivalVersusBadgeArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4, 0 },
    },
    .group_count = ARRAY_COUNT(gChickenFestivalVersusBadgeArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 9, 0, 36,  0, 1, 0, 0, 0 },
        { 9, 9, 42, 36, 1, 0, 0, 0 },
        { 9, 9, 42, 78, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gChickenFestivalVersusBadgeArchive.sprites),
    .sprites = {
        { .x = -4, .y = -4, .size = ST_OAM_SIZE_2 },
        { .x = 28, .y = -4, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 44, .y = -4, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1 },
        { .x = -4, .y = 28, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 28, .y = 28, .size = ST_OAM_SIZE_1, .tile_index = 32 },
        { .x = 44, .y = 28, .shape = ST_OAM_V_RECTANGLE },
        { .x = -4, .y = 44, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1 },
        { .x = 28, .y = 44, .shape = ST_OAM_H_RECTANGLE },
        { .x = 44, .y = 44 },
        { .x = -4, .y = -4, .size = ST_OAM_SIZE_2 },
        { .x = 28, .y = -4, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 44, .y = -4, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_1 },
        { .x = -4, .y = 28, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 28, .y = 28, .size = ST_OAM_SIZE_1, .tile_index = 32 },
        { .x = 44, .y = 28, .shape = ST_OAM_V_RECTANGLE },
        { .x = -4, .y = 44, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 36 },
        { .x = 28, .y = 44, .shape = ST_OAM_H_RECTANGLE, .tile_index = 40 },
        { .x = 44, .y = 44 },
    },
    .tile_count = sizeof(gChickenFestivalVersusBadgeArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_CHICKEN_VERSUS_BADGE_TILE_FILES),
    .palette_count = sizeof(gChickenFestivalVersusBadgeArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_CHICKEN_VERSUS_BADGE_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gChickenFestivalVersusBadgeArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 8 },
        { 1, 8 },
        { 2, 8 },
        { 1, 8 },
    },
};

#undef FESTIVAL_CHICKEN_VERSUS_BADGE_TILE_FILES
#undef FESTIVAL_CHICKEN_VERSUS_BADGE_PALETTE_FILES
