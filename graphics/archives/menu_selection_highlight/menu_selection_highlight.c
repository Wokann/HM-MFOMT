#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MENU_SELECTION_HIGHLIGHT_TILE_FILES \
    "graphics/archives/menu_selection_highlight/menu_selection_highlight_000.4bpp", \
    "graphics/archives/menu_selection_highlight/menu_selection_highlight_001.4bpp", \
    "graphics/archives/menu_selection_highlight/menu_selection_highlight_002.4bpp"
#define MENU_SELECTION_HIGHLIGHT_PALETTE_FILES \
    "graphics/archives/menu_selection_highlight/menu_selection_highlight_000.gbapal", \
    "graphics/archives/menu_selection_highlight/menu_selection_highlight_001.gbapal"

const struct MenuSelectionHighlightArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[2];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[4];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MENU_SELECTION_HIGHLIGHT_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MENU_SELECTION_HIGHLIGHT_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[5];
} gMenuSelectionHighlightArchive = {
    .selection_count = ARRAY_COUNT(gMenuSelectionHighlightArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 4, 1 },
    },
    .group_count = ARRAY_COUNT(gMenuSelectionHighlightArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0,  4,  0, 1, 0, 0, 0 },
        { 1, 1, 16,  4, 1, 1, 0, 0 },
        { 1, 1, 16, 20, 1, 1, 0, 0 },
        { 0, 0,  0,  0, 0, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMenuSelectionHighlightArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
        { .x = -16, .y = -16, .size = ST_OAM_SIZE_2 },
    },
    .tile_count = sizeof(gMenuSelectionHighlightArchive.tiles) / 32,
    .tiles = INCBIN_U32(MENU_SELECTION_HIGHLIGHT_TILE_FILES),
    .palette_count = sizeof(gMenuSelectionHighlightArchive.palettes) / 32,
    .palettes = INCBIN_U32(MENU_SELECTION_HIGHLIGHT_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMenuSelectionHighlightArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0,  4 },
        { 1, 20 },
        { 2, 10 },
        { 3, 12 },
        { 2, 10 },
    },
};

#undef MENU_SELECTION_HIGHLIGHT_TILE_FILES
#undef MENU_SELECTION_HIGHLIGHT_PALETTE_FILES
