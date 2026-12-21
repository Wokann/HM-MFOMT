#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MINIGAME_START_BANNER_TILE_FILES "graphics/archives/minigame_start_banner/minigame_start_banner_tiles.4bpp"
#define MINIGAME_START_BANNER_PALETTE_FILES "graphics/archives/minigame_start_banner/minigame_start_banner_palettes.gbapal"

const struct MinigameStartBannerArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[3];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_START_BANNER_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_START_BANNER_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gMinigameStartBannerArchive = {
    .selection_count = ARRAY_COUNT(gMinigameStartBannerArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gMinigameStartBannerArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 3, 0, 56, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMinigameStartBannerArchive.sprites),
    .sprites = {
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_3 },
        { .x = 64, .size = ST_OAM_SIZE_2, .tile_index = 32 },
        { .x = 96, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 48 },
    },
    .tile_count = sizeof(gMinigameStartBannerArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_START_BANNER_TILE_FILES),
    .palette_count = sizeof(gMinigameStartBannerArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_START_BANNER_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMinigameStartBannerArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef MINIGAME_START_BANNER_TILE_FILES
#undef MINIGAME_START_BANNER_PALETTE_FILES
