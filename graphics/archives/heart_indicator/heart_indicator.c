#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define HEART_INDICATOR_TILE_FILES "graphics/archives/heart_indicator/heart_indicator_tiles.4bpp"
#define HEART_INDICATOR_PALETTE_FILES "graphics/archives/heart_indicator/heart_indicator_palettes.gbapal"

const struct HeartIndicatorArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[7];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[21];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[32];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(HEART_INDICATOR_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(HEART_INDICATOR_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[21];
} gUiHeartIndicatorArchive = {
    .selection_count = ARRAY_COUNT(gUiHeartIndicatorArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 3,  0 },
        { 3,  3 },
        { 3,  6 },
        { 3,  9 },
        { 3, 12 },
        { 3, 15 },
        { 3, 18 },
    },
    .group_count = ARRAY_COUNT(gUiHeartIndicatorArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1,  0, 1,  0, 1, 0, 0, 0 },
        { 1,  1, 4,  1, 1, 0, 0, 0 },
        { 1,  1, 4,  5, 1, 0, 0, 0 },
        { 1,  1, 4,  9, 1, 0, 0, 0 },
        { 1,  1, 4, 13, 1, 0, 0, 0 },
        { 1,  1, 4, 17, 1, 0, 0, 0 },
        { 1,  1, 4, 21, 1, 0, 0, 0 },
        { 1,  1, 4, 25, 1, 0, 0, 0 },
        { 1,  1, 4, 29, 1, 0, 0, 0 },
        { 1,  1, 4, 33, 1, 0, 0, 0 },
        { 1,  1, 4, 37, 1, 0, 0, 0 },
        { 3,  2, 6, 41, 1, 0, 0, 0 },
        { 1,  1, 4, 47, 1, 0, 0, 0 },
        { 3,  5, 7, 51, 1, 0, 0, 0 },
        { 3,  8, 7, 58, 1, 0, 0, 0 },
        { 2, 11, 5, 65, 1, 0, 0, 0 },
        { 3, 13, 7, 70, 1, 0, 0, 0 },
        { 3, 16, 8, 77, 1, 0, 0, 0 },
        { 3, 19, 7, 85, 1, 0, 0, 0 },
        { 5, 22, 7, 92, 1, 0, 0, 0 },
        { 5, 27, 8, 99, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gUiHeartIndicatorArchive.sprites),
    .sprites = {
        { .x = -4, .y = -4 },
        { .x = -8, .y = -8, .size = ST_OAM_SIZE_1 },
        { .x = -9, .y = -8, .size = ST_OAM_SIZE_1 },
        { .x = 7, .y = -7, .tile_index = 4 },
        { .x = -4, .y = 8, .tile_index = 5 },
        { .x = -12, .y = -11, .size = ST_OAM_SIZE_1 },
        { .x = 4, .y = -11, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = -4, .y = 5, .tile_index = 6 },
        { .x = -12, .y = -10, .size = ST_OAM_SIZE_1 },
        { .x = 4, .y = -10, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = -4, .y = 6, .tile_index = 6 },
        { .x = -9, .y = -8, .size = ST_OAM_SIZE_1 },
        { .x = 7, .y = -8, .tile_index = 4 },
        { .x = -10, .y = -9, .size = ST_OAM_SIZE_1 },
        { .x = 6, .y = -9, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = -3, .y = 7, .tile_index = 6 },
        { .x = -12, .y = -11, .size = ST_OAM_SIZE_1 },
        { .x = 4, .y = -11, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = -11, .y = 5, .shape = ST_OAM_H_RECTANGLE, .tile_index = 6 },
        { .x = -10, .y = -9, .size = ST_OAM_SIZE_1 },
        { .x = 6, .y = -9, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = -2, .y = 7, .tile_index = 6 },
        { .x = -11, .y = -10, .shape = ST_OAM_H_RECTANGLE },
        { .x = 5, .y = -10, .tile_index = 2 },
        { .x = -11, .y = -2, .shape = ST_OAM_H_RECTANGLE, .tile_index = 3 },
        { .x = 5, .y = -2, .tile_index = 5 },
        { .x = -4, .y = 6, .tile_index = 6 },
        { .x = -11, .y = 5, .shape = ST_OAM_H_RECTANGLE },
        { .x = -12, .y = -11, .shape = ST_OAM_H_RECTANGLE, .tile_index = 2 },
        { .x = 4, .y = -11, .tile_index = 4 },
        { .x = -12, .y = -3, .shape = ST_OAM_H_RECTANGLE, .tile_index = 5 },
        { .x = 4, .y = -3, .tile_index = 7 },
    },
    .tile_count = sizeof(gUiHeartIndicatorArchive.tiles) / 32,
    .tiles = INCBIN_U32(HEART_INDICATOR_TILE_FILES),
    .palette_count = sizeof(gUiHeartIndicatorArchive.palettes) / 32,
    .palettes = INCBIN_U32(HEART_INDICATOR_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gUiHeartIndicatorArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 8 },
        {  1, 8 },
        {  2, 8 },
        {  3, 8 },
        {  4, 8 },
        {  5, 8 },
        {  6, 8 },
        {  7, 8 },
        {  8, 8 },
        {  9, 8 },
        { 10, 8 },
        { 11, 8 },
        { 12, 8 },
        { 13, 8 },
        { 14, 8 },
        { 15, 8 },
        { 16, 8 },
        { 17, 8 },
        { 18, 8 },
        { 19, 8 },
        { 20, 8 },
    },
};

#undef HEART_INDICATOR_TILE_FILES
#undef HEART_INDICATOR_PALETTE_FILES
