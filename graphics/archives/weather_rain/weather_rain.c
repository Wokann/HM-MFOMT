#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define WEATHER_RAIN_TILE_FILES \
    "graphics/archives/weather_rain/weather_rain_000.4bpp", \
    "graphics/archives/weather_rain/weather_rain_001.4bpp", \
    "graphics/archives/weather_rain/weather_rain_002.4bpp", \
    "graphics/archives/weather_rain/weather_rain_003.4bpp"
#define WEATHER_RAIN_PALETTE_FILES "graphics/archives/weather_rain/weather_rain_000.gbapal"

const struct WeatherRainArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[5];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(WEATHER_RAIN_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(WEATHER_RAIN_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gWorldRainSpriteArchive = {
    .selection_count = ARRAY_COUNT(gWorldRainSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4, 0 },
    },
    .group_count = ARRAY_COUNT(gWorldRainSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 1, 0, 1, 0, 0, 0 },
        { 1, 0, 1, 1, 1, 0, 0, 0 },
        { 1, 0, 1, 2, 1, 0, 0, 0 },
        { 1, 0, 1, 3, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWorldRainSpriteArchive.sprites),
    .sprites = {
        { .x = -4, .y = -4 },
    },
    .tile_count = sizeof(gWorldRainSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(WEATHER_RAIN_TILE_FILES),
    .palette_count = sizeof(gWorldRainSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(WEATHER_RAIN_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWorldRainSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 6 },
        { 1, 6 },
        { 2, 6 },
        { 3, 8 },
    },
};

#undef WEATHER_RAIN_TILE_FILES
#undef WEATHER_RAIN_PALETTE_FILES
