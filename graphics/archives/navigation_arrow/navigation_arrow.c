#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define NAVIGATION_ARROW_TILE_FILES "graphics/archives/navigation_arrow/navigation_arrow_tiles.4bpp"
#define NAVIGATION_ARROW_PALETTE_FILES "graphics/archives/navigation_arrow/navigation_arrow_palettes.gbapal"

const struct NavigationArrowArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[4];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[8];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[7];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(NAVIGATION_ARROW_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(NAVIGATION_ARROW_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[8];
} gUiNavigationArrowArchive = {
    .selection_count = ARRAY_COUNT(gUiNavigationArrowArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 2, 0 },
        { 2, 2 },
        { 2, 4 },
        { 2, 6 },
    },
    .group_count = ARRAY_COUNT(gUiNavigationArrowArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 1, 0, 1, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 0, 0, 0 },
        { 1, 2, 1, 0, 1, 0, 0, 0 },
        { 1, 3, 1, 1, 1, 0, 0, 0 },
        { 1, 4, 1, 2, 1, 0, 0, 0 },
        { 1, 1, 1, 3, 1, 0, 0, 0 },
        { 1, 5, 1, 2, 1, 0, 0, 0 },
        { 1, 6, 1, 3, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gUiNavigationArrowArchive.sprites),
    .sprites = {
        { .y = 1 },
        { 0 },
        { .y = -1, .vertical_flip = 1 },
        { .vertical_flip = 1 },
        { .x = -1 },
        { .x = 1, .horizontal_flip = 1 },
        { .horizontal_flip = 1 },
    },
    .tile_count = sizeof(gUiNavigationArrowArchive.tiles) / 32,
    .tiles = INCBIN_U32(NAVIGATION_ARROW_TILE_FILES),
    .palette_count = sizeof(gUiNavigationArrowArchive.palettes) / 32,
    .palettes = INCBIN_U32(NAVIGATION_ARROW_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gUiNavigationArrowArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 12 },
        { 1, 12 },
        { 2, 12 },
        { 3, 12 },
        { 4, 12 },
        { 5, 12 },
        { 6, 12 },
        { 7, 12 },
    },
};

#undef NAVIGATION_ARROW_TILE_FILES
#undef NAVIGATION_ARROW_PALETTE_FILES
