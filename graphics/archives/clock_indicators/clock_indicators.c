#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define CLOCK_INDICATORS_TILE_FILES \
    "graphics/archives/clock_indicators/clock_indicators_000.4bpp", \
    "graphics/archives/clock_indicators/clock_indicators_001.4bpp", \
    "graphics/archives/clock_indicators/clock_indicators_002.4bpp", \
    "graphics/archives/clock_indicators/clock_indicators_003.4bpp", \
    "graphics/archives/clock_indicators/clock_indicators_004.4bpp", \
    "graphics/archives/clock_indicators/clock_indicators_005.4bpp"
#define CLOCK_INDICATORS_PALETTE_FILES "graphics/archives/clock_indicators/clock_indicators_000.gbapal"

const struct ClockIndicatorsArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[6];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[6];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(CLOCK_INDICATORS_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(CLOCK_INDICATORS_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[6];
} gMapClockStatusHudSpriteArchive = {
    .selection_count = ARRAY_COUNT(gMapClockStatusHudSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
        { 1, 2 },
        { 1, 3 },
        { 1, 4 },
        { 1, 5 },
    },
    .group_count = ARRAY_COUNT(gMapClockStatusHudSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 0, 4,  4, 1, 0, 0, 0 },
        { 1, 0, 4,  8, 1, 0, 0, 0 },
        { 1, 0, 4, 12, 1, 0, 0, 0 },
        { 1, 0, 4, 16, 1, 0, 0, 0 },
        { 1, 0, 4, 20, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMapClockStatusHudSpriteArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gMapClockStatusHudSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(CLOCK_INDICATORS_TILE_FILES),
    .palette_count = sizeof(gMapClockStatusHudSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(CLOCK_INDICATORS_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMapClockStatusHudSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
        { 2, 0 },
        { 3, 0 },
        { 4, 0 },
        { 5, 0 },
    },
};

#undef CLOCK_INDICATORS_TILE_FILES
#undef CLOCK_INDICATORS_PALETTE_FILES
