#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FARM_STATUS_RESOURCE_ARCHIVE_TILE_FILES \
    "graphics/archives/farm_status_resource_archive/resource_archive_tiles_0.4bpp", \
    "graphics/archives/farm_status_resource_archive/farm_status_resource_archive_tiles_1.4bpp"
#define FARM_STATUS_RESOURCE_ARCHIVE_PALETTE_FILES "graphics/archives/farm_status_resource_archive/farm_status_resource_archive_palettes.gbapal"

const struct FarmStatusResourceArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[20];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[40];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[11];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FARM_STATUS_RESOURCE_ARCHIVE_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FARM_STATUS_RESOURCE_ARCHIVE_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[40];
} gFarmStatusMapIndexedResourceArchive = {
    .selection_count = ARRAY_COUNT(gFarmStatusMapIndexedResourceArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 2,  0 },
        { 2,  2 },
        { 2,  4 },
        { 2,  6 },
        { 2,  8 },
        { 2, 10 },
        { 2, 12 },
        { 2, 14 },
        { 2, 16 },
        { 2, 18 },
        { 2, 20 },
        { 2, 22 },
        { 2, 24 },
        { 2, 26 },
        { 2, 28 },
        { 2, 30 },
        { 2, 32 },
        { 2, 34 },
        { 2, 36 },
        { 2, 38 },
    },
    .group_count = ARRAY_COUNT(gFarmStatusMapIndexedResourceArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1,  0, 4,  0, 1,  0, 0, 0 },
        { 1,  1, 4,  0, 1,  0, 0, 0 },
        { 1,  0, 4,  4, 1,  1, 0, 0 },
        { 1,  1, 4,  4, 1,  1, 0, 0 },
        { 1,  2, 1,  8, 1,  1, 0, 0 },
        { 1,  3, 1,  8, 1,  1, 0, 0 },
        { 1,  4, 4,  9, 1,  1, 0, 0 },
        { 1,  5, 4,  9, 1,  1, 0, 0 },
        { 1,  0, 4, 13, 1,  2, 0, 0 },
        { 1,  1, 4, 13, 1,  2, 0, 0 },
        { 1,  0, 4, 17, 1,  3, 0, 0 },
        { 1,  1, 4, 17, 1,  3, 0, 0 },
        { 1,  6, 4, 21, 1,  4, 0, 0 },
        { 1,  7, 4, 21, 1,  4, 0, 0 },
        { 1,  0, 4, 25, 1,  5, 0, 0 },
        { 1,  1, 4, 25, 1,  5, 0, 0 },
        { 1,  0, 4, 29, 1,  4, 0, 0 },
        { 1,  1, 4, 29, 1,  4, 0, 0 },
        { 1,  6, 4, 33, 1,  4, 0, 0 },
        { 1,  7, 4, 33, 1,  4, 0, 0 },
        { 1,  0, 4, 37, 1,  6, 0, 0 },
        { 1,  1, 4, 37, 1,  6, 0, 0 },
        { 1,  0, 4, 41, 1,  7, 0, 0 },
        { 1,  1, 4, 41, 1,  7, 0, 0 },
        { 1,  0, 4, 37, 1,  7, 0, 0 },
        { 1,  1, 4, 37, 1,  7, 0, 0 },
        { 1,  0, 4, 45, 1,  8, 0, 0 },
        { 1,  1, 4, 45, 1,  8, 0, 0 },
        { 1,  0, 4, 49, 1,  6, 0, 0 },
        { 1,  1, 4, 49, 1,  6, 0, 0 },
        { 1,  0, 4, 53, 1,  6, 0, 0 },
        { 1,  1, 4, 53, 1,  6, 0, 0 },
        { 1,  0, 4, 57, 1,  9, 0, 0 },
        { 1,  1, 4, 57, 1,  9, 0, 0 },
        { 1,  4, 4, 61, 1, 10, 0, 0 },
        { 1,  5, 4, 61, 1, 10, 0, 0 },
        { 1,  8, 4, 65, 1, 11, 0, 0 },
        { 1,  9, 4, 65, 1, 11, 0, 0 },
        { 1, 10, 4, 69, 1, 12, 0, 0 },
        { 1,  4, 4, 69, 1, 12, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gFarmStatusMapIndexedResourceArchive.sprites),
    .sprites = {
        { .x = -7, .y = -7, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -7, .y = -6, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -3, .y = -3, .mosaic = 1 },
        { .x = -3, .y = -2, .mosaic = 1 },
        { .x = -6, .y = -6, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -6, .y = -5, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -5, .y = -5, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -5, .y = -4, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -5, .y = -7, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -5, .y = -6, .size = ST_OAM_SIZE_1, .mosaic = 1 },
        { .x = -6, .y = -7, .size = ST_OAM_SIZE_1, .mosaic = 1 },
    },
    .tile_count = sizeof(gFarmStatusMapIndexedResourceArchive.tiles) / 32,
    .tiles = INCBIN_U32(FARM_STATUS_RESOURCE_ARCHIVE_TILE_FILES),
    .palette_count = sizeof(gFarmStatusMapIndexedResourceArchive.palettes) / 32,
    .palettes = INCBIN_U32(FARM_STATUS_RESOURCE_ARCHIVE_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gFarmStatusMapIndexedResourceArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 16 },
        {  1, 16 },
        {  2, 16 },
        {  3, 16 },
        {  4, 16 },
        {  5, 16 },
        {  6, 16 },
        {  7, 16 },
        {  8, 16 },
        {  9, 16 },
        { 10, 16 },
        { 11, 16 },
        { 12, 16 },
        { 13, 16 },
        { 14, 16 },
        { 15, 16 },
        { 16, 16 },
        { 17, 16 },
        { 18, 16 },
        { 19, 16 },
        { 20, 16 },
        { 21, 16 },
        { 22, 16 },
        { 23, 16 },
        { 24, 16 },
        { 25, 16 },
        { 26, 16 },
        { 27, 16 },
        { 28, 16 },
        { 29, 16 },
        { 30, 16 },
        { 31, 16 },
        { 32, 16 },
        { 33, 16 },
        { 34, 16 },
        { 35, 16 },
        { 36, 16 },
        { 37, 16 },
        { 38, 16 },
        { 39, 16 },
    },
};

#undef FARM_STATUS_RESOURCE_ARCHIVE_TILE_FILES
#undef FARM_STATUS_RESOURCE_ARCHIVE_PALETTE_FILES
