#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MAIN_MENU_TILE_FILES \
    "graphics/archives/main_menu/main_menu_000.4bpp", \
    "graphics/archives/main_menu/main_menu_001.4bpp", \
    "graphics/archives/main_menu/main_menu_002.4bpp", \
    "graphics/archives/main_menu/main_menu_003.4bpp", \
    "graphics/archives/main_menu/main_menu_004.4bpp", \
    "graphics/archives/main_menu/main_menu_005.4bpp", \
    "graphics/archives/main_menu/main_menu_006.4bpp", \
    "graphics/archives/main_menu/main_menu_007.4bpp"
#define MAIN_MENU_PALETTE_FILES "graphics/archives/main_menu/main_menu_000.gbapal"

const struct MainMenuArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[8];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[8];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MAIN_MENU_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MAIN_MENU_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[8];
} gMainMenuSpriteResourceArchive = {
    .selection_count = ARRAY_COUNT(gMainMenuSpriteResourceArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
        { 1, 2 },
        { 1, 3 },
        { 1, 4 },
        { 1, 5 },
        { 1, 6 },
        { 1, 7 },
    },
    .group_count = ARRAY_COUNT(gMainMenuSpriteResourceArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 0, 4,  4, 1, 0, 0, 0 },
        { 1, 0, 4,  8, 1, 0, 0, 0 },
        { 1, 0, 4, 12, 1, 0, 0, 0 },
        { 1, 0, 4, 16, 1, 0, 0, 0 },
        { 1, 0, 4, 20, 1, 0, 0, 0 },
        { 1, 0, 4, 24, 1, 0, 0, 0 },
        { 1, 0, 4, 28, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMainMenuSpriteResourceArchive.sprites),
    .sprites = {
        { .x = -8, .y = -8, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gMainMenuSpriteResourceArchive.tiles) / 32,
    .tiles = INCBIN_U32(MAIN_MENU_TILE_FILES),
    .palette_count = sizeof(gMainMenuSpriteResourceArchive.palettes) / 32,
    .palettes = INCBIN_U32(MAIN_MENU_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMainMenuSpriteResourceArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
        { 2, 0 },
        { 3, 0 },
        { 4, 0 },
        { 5, 0 },
        { 6, 0 },
        { 7, 0 },
    },
};

#undef MAIN_MENU_TILE_FILES
#undef MAIN_MENU_PALETTE_FILES
