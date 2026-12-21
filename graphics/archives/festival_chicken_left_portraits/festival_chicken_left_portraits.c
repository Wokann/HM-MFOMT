#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_CHICKEN_LEFT_PORTRAITS_TILE_FILES "graphics/archives/festival_chicken_left_portraits/festival_chicken_left_portraits_tiles.4bpp"
#define FESTIVAL_CHICKEN_LEFT_PORTRAITS_PALETTE_FILES "graphics/archives/festival_chicken_left_portraits/festival_chicken_left_portraits_palettes.gbapal"

const struct FestivalChickenLeftPortraitsArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[20];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[20];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[13];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_CHICKEN_LEFT_PORTRAITS_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_CHICKEN_LEFT_PORTRAITS_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[20];
} gChickenFestivalLeftFacingPortraitsArchive = {
    .selection_count = ARRAY_COUNT(gChickenFestivalLeftFacingPortraitsArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1,  0 },
        { 1,  1 },
        { 1,  2 },
        { 1,  3 },
        { 1,  4 },
        { 1,  5 },
        { 1,  6 },
        { 1,  7 },
        { 1,  8 },
        { 1,  9 },
        { 1, 10 },
        { 1, 11 },
        { 1, 12 },
        { 1, 13 },
        { 1, 14 },
        { 1, 15 },
        { 1, 16 },
        { 1, 17 },
        { 1, 18 },
        { 1, 19 },
    },
    .group_count = ARRAY_COUNT(gChickenFestivalLeftFacingPortraitsArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 9, 0, 110,   0, 1, 0, 0, 0 },
        { 4, 9,  36, 110, 1, 0, 0, 0 },
        { 4, 9,  36, 146, 1, 0, 0, 0 },
        { 4, 9,  36, 182, 1, 0, 0, 0 },
        { 4, 9,  36, 218, 1, 0, 0, 0 },
        { 4, 9,  36, 254, 1, 0, 0, 0 },
        { 4, 9,  36, 290, 1, 1, 0, 0 },
        { 4, 9,  36, 326, 1, 1, 0, 0 },
        { 4, 9,  36, 362, 1, 1, 0, 0 },
        { 4, 9,  36, 398, 1, 1, 0, 0 },
        { 4, 9,  36, 434, 1, 1, 0, 0 },
        { 4, 9,  36, 470, 1, 1, 0, 0 },
        { 4, 9,  36, 506, 1, 1, 0, 0 },
        { 4, 9,  36, 542, 1, 2, 0, 0 },
        { 4, 9,  36, 578, 1, 2, 0, 0 },
        { 4, 9,  36, 614, 1, 2, 0, 0 },
        { 4, 9,  36, 650, 1, 2, 0, 0 },
        { 4, 9,  36, 686, 1, 2, 0, 0 },
        { 4, 9,  36, 722, 1, 2, 0, 0 },
        { 4, 9,  36, 758, 1, 2, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gChickenFestivalLeftFacingPortraitsArchive.sprites),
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
        { .x = 8, .y = 24, .size = ST_OAM_SIZE_2 },
        { .x = 40, .y = 24, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 8, .y = 56, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .x = 40, .y = 56, .size = ST_OAM_SIZE_1, .tile_index = 32 },
    },
    .tile_count = sizeof(gChickenFestivalLeftFacingPortraitsArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_CHICKEN_LEFT_PORTRAITS_TILE_FILES),
    .palette_count = sizeof(gChickenFestivalLeftFacingPortraitsArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_CHICKEN_LEFT_PORTRAITS_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gChickenFestivalLeftFacingPortraitsArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 0 },
        {  1, 0 },
        {  2, 0 },
        {  3, 0 },
        {  4, 0 },
        {  5, 0 },
        {  6, 0 },
        {  7, 0 },
        {  8, 0 },
        {  9, 0 },
        { 10, 0 },
        { 11, 0 },
        { 12, 0 },
        { 13, 0 },
        { 14, 0 },
        { 15, 0 },
        { 16, 0 },
        { 17, 1 },
        { 18, 0 },
        { 19, 0 },
    },
};

#undef FESTIVAL_CHICKEN_LEFT_PORTRAITS_TILE_FILES
#undef FESTIVAL_CHICKEN_LEFT_PORTRAITS_PALETTE_FILES
