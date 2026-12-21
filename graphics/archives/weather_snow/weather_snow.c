#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define WEATHER_SNOW_TILE_FILES \
    "graphics/archives/weather_snow/weather_snow_000.4bpp", \
    "graphics/archives/weather_snow/weather_snow_001.4bpp", \
    "graphics/archives/weather_snow/weather_snow_002.4bpp", \
    "graphics/archives/weather_snow/weather_snow_003.4bpp"
#define WEATHER_SNOW_PALETTE_FILES "graphics/archives/weather_snow/weather_snow_000.gbapal"

const struct WeatherSnowArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[5];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(WEATHER_SNOW_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(WEATHER_SNOW_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[5];
} gWorldSnowSpriteArchive = {
    .selection_count = ARRAY_COUNT(gWorldSnowSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 5, 0 },
    },
    .group_count = ARRAY_COUNT(gWorldSnowSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 1, 0, 1, 0, 0, 0 },
        { 1, 0, 1, 1, 1, 0, 0, 0 },
        { 1, 0, 1, 2, 1, 0, 0, 0 },
        { 1, 0, 1, 3, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWorldSnowSpriteArchive.sprites),
    .sprites = {
        { .x = -4, .y = -4 },
    },
    .tile_count = sizeof(gWorldSnowSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(WEATHER_SNOW_TILE_FILES),
    .palette_count = sizeof(gWorldSnowSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(WEATHER_SNOW_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWorldSnowSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 16 },
        { 1, 10 },
        { 2, 12 },
        { 3, 14 },
        { 4, 24 },
    },
};

#undef WEATHER_SNOW_TILE_FILES
#undef WEATHER_SNOW_PALETTE_FILES
