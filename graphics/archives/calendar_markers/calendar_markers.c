#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define CALENDAR_MARKERS_TILE_FILES "graphics/archives/calendar_markers/calendar_markers_tiles.4bpp"
#define CALENDAR_MARKERS_PALETTE_FILES "graphics/archives/calendar_markers/calendar_markers_palettes.gbapal"

const struct CalendarMarkersArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[4];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[4];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[10];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(CALENDAR_MARKERS_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(CALENDAR_MARKERS_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gCalendarMarkerIndexedResourceArchive = {
    .selection_count = ARRAY_COUNT(gCalendarMarkerIndexedResourceArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
        { 1, 2 },
        { 1, 3 },
    },
    .group_count = ARRAY_COUNT(gCalendarMarkerIndexedResourceArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 3, 0,  8,  0, 1, 0, 0, 0 },
        { 4, 3,  9,  8, 1, 0, 0, 0 },
        { 3, 0,  8, 17, 1, 0, 0, 0 },
        { 3, 7, 11, 25, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gCalendarMarkerIndexedResourceArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
        { .x = 16, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .y = 16, .shape = ST_OAM_H_RECTANGLE, .tile_index = 6 },
        { .size = ST_OAM_SIZE_1 },
        { .x = 16, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .y = 16, .shape = ST_OAM_H_RECTANGLE, .tile_index = 6 },
        { .x = 16, .y = 16, .tile_index = 8 },
        { .y = -2, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .y = 14, .shape = ST_OAM_H_RECTANGLE, .tile_index = 8 },
        { .x = 16, .y = 14, .tile_index = 10 },
    },
    .tile_count = sizeof(gCalendarMarkerIndexedResourceArchive.tiles) / 32,
    .tiles = INCBIN_U32(CALENDAR_MARKERS_TILE_FILES),
    .palette_count = sizeof(gCalendarMarkerIndexedResourceArchive.palettes) / 32,
    .palettes = INCBIN_U32(CALENDAR_MARKERS_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gCalendarMarkerIndexedResourceArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
        { 2, 0 },
        { 3, 0 },
    },
};

#undef CALENDAR_MARKERS_TILE_FILES
#undef CALENDAR_MARKERS_PALETTE_FILES
