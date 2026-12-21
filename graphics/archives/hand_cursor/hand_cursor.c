#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define HAND_CURSOR_TILE_FILES "graphics/archives/hand_cursor/hand_cursor.4bpp"
#define HAND_CURSOR_PALETTE_FILES "graphics/archives/hand_cursor/hand_cursor.gbapal"

enum { HAND_CURSOR_FRAME_COUNT = 4 };

const struct HandCursorArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[3];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(HAND_CURSOR_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(HAND_CURSOR_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[HAND_CURSOR_FRAME_COUNT];
} gUiHandCursorArchive = {
    .selection_count = ARRAY_COUNT(gUiHandCursorArchive.selections),
    .selections = {
        // Frame count, first frame index
        { HAND_CURSOR_FRAME_COUNT, 0 },
    },
    .group_count = ARRAY_COUNT(gUiHandCursorArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, INCBIN_SIZE(HAND_CURSOR_TILE_FILES) / 32, 0, 1, 0, 0, 0 },
        { 1, 1, INCBIN_SIZE(HAND_CURSOR_TILE_FILES) / 32, 0, 1, 0, 0, 0 },
        { 1, 2, INCBIN_SIZE(HAND_CURSOR_TILE_FILES) / 32, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gUiHandCursorArchive.sprites),
    .sprites = {
        { .x = -16, .y = -5, .size = ST_OAM_SIZE_1 },
        { .x = -15, .y = -5, .size = ST_OAM_SIZE_1 },
        { .x = -14, .y = -5, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gUiHandCursorArchive.tiles) / 32,
    .tiles = INCBIN_U32(HAND_CURSOR_TILE_FILES),
    .palette_count = sizeof(gUiHandCursorArchive.palettes) / 32,
    .palettes = INCBIN_U32(HAND_CURSOR_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gUiHandCursorArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 6 },
        { 1, 6 },
        { 2, 6 },
        { 1, 6 },
    },
};

#undef HAND_CURSOR_TILE_FILES
#undef HAND_CURSOR_PALETTE_FILES
