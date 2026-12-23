#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define CALENDAR_INTERFACE_TILE_FILES "graphics/archives/calendar_interface/calendar_interface_tiles.4bpp"
#define CALENDAR_INTERFACE_PALETTE_FILES "graphics/archives/calendar_interface/calendar_interface_palettes.gbapal"

const struct CalendarInterfaceArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[22];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[22];
    u32 sprite_count;
#if defined(LANGUAGE_JP)
    struct HardwareSpriteOamRecord sprites[3];
#elif defined(LANGUAGE_US)
    struct HardwareSpriteOamRecord sprites[9];
#endif
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(CALENDAR_INTERFACE_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(CALENDAR_INTERFACE_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[22];
} gCalendarUiIndexedResourceArchive = {
    .selection_count = ARRAY_COUNT(gCalendarUiIndexedResourceArchive.selections),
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
        { 1, 20 },
        { 1, 21 },
    },
    .group_count = ARRAY_COUNT(gCalendarUiIndexedResourceArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
#if defined(LANGUAGE_JP)
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 0, 4,  4, 1, 0, 0, 0 },
        { 1, 0, 4,  8, 1, 0, 0, 0 },
        { 1, 0, 4, 12, 1, 0, 0, 0 },
        { 1, 0, 4, 16, 1, 0, 0, 0 },
        { 1, 0, 4, 20, 1, 0, 0, 0 },
        { 1, 0, 4, 24, 1, 0, 0, 0 },
        { 1, 0, 4, 28, 1, 0, 0, 0 },
        { 1, 0, 4, 32, 1, 0, 0, 0 },
        { 1, 0, 4, 36, 1, 0, 0, 0 },
        { 1, 1, 8, 40, 1, 0, 0, 0 },
        { 1, 2, 4, 48, 1, 0, 0, 0 },
        { 1, 2, 4, 52, 1, 0, 0, 0 },
        { 1, 2, 4, 56, 1, 0, 0, 0 },
        { 1, 2, 4, 60, 1, 0, 0, 0 },
        { 1, 0, 4, 64, 1, 1, 0, 0 },
        { 1, 0, 4, 68, 1, 0, 0, 0 },
        { 1, 0, 4, 72, 1, 0, 0, 0 },
        { 1, 0, 4, 76, 1, 0, 0, 0 },
        { 1, 0, 4, 80, 1, 0, 0, 0 },
        { 1, 0, 4, 84, 1, 0, 0, 0 },
        { 1, 0, 4, 88, 1, 2, 0, 0 },
#elif defined(LANGUAGE_US)
        { 1, 0,  4,   0, 1, 0, 0, 0 },
        { 1, 0,  4,   4, 1, 0, 0, 0 },
        { 1, 0,  4,   8, 1, 0, 0, 0 },
        { 1, 0,  4,  12, 1, 0, 0, 0 },
        { 1, 0,  4,  16, 1, 0, 0, 0 },
        { 1, 0,  4,  20, 1, 0, 0, 0 },
        { 1, 0,  4,  24, 1, 0, 0, 0 },
        { 1, 0,  4,  28, 1, 0, 0, 0 },
        { 1, 0,  4,  32, 1, 0, 0, 0 },
        { 1, 0,  4,  36, 1, 0, 0, 0 },
        { 1, 1,  8,  40, 1, 0, 0, 0 },
        { 2, 2, 12,  48, 1, 0, 0, 0 },
        { 2, 2, 12,  60, 1, 0, 0, 0 },
        { 3, 4,  8,  72, 1, 0, 0, 0 },
        { 2, 2, 12,  80, 1, 0, 0, 0 },
        { 2, 7,  6,  92, 1, 1, 0, 0 },
        { 2, 7,  6,  98, 1, 0, 0, 0 },
        { 2, 7,  6, 104, 1, 0, 0, 0 },
        { 2, 7,  6, 110, 1, 0, 0, 0 },
        { 2, 7,  6, 116, 1, 0, 0, 0 },
        { 2, 7,  6, 122, 1, 0, 0, 0 },
        { 2, 7,  6, 128, 1, 2, 0, 0 },
#endif
    },
    .sprite_count = ARRAY_COUNT(gCalendarUiIndexedResourceArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
        { .y = -1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
#if defined(LANGUAGE_JP)
        { .y = -1, .size = ST_OAM_SIZE_1 },
#elif defined(LANGUAGE_US)
        { .y = -1, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .y = -1, .size = ST_OAM_SIZE_1, .tile_index = 8 },
        { .y = -1, .size = ST_OAM_SIZE_1 },
        { .x = 16, .y = -1, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
        { .x = 24, .y = -1, .shape = ST_OAM_V_RECTANGLE, .tile_index = 6 },
        { .size = ST_OAM_SIZE_1 },
        { .x = 16, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
#endif
    },
    .tile_count = sizeof(gCalendarUiIndexedResourceArchive.tiles) / 32,
    .tiles = INCBIN_U32(CALENDAR_INTERFACE_TILE_FILES),
    .palette_count = sizeof(gCalendarUiIndexedResourceArchive.palettes) / 32,
    .palettes = INCBIN_U32(CALENDAR_INTERFACE_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gCalendarUiIndexedResourceArchive.frames),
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
        { 17, 0 },
        { 18, 0 },
        { 19, 0 },
        { 20, 0 },
        { 21, 0 },
    },
};

#undef CALENDAR_INTERFACE_TILE_FILES
#undef CALENDAR_INTERFACE_PALETTE_FILES
