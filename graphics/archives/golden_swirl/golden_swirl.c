#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define GOLDEN_SWIRL_TILE_FILES "graphics/archives/golden_swirl/golden_swirl_tiles.4bpp"
#define GOLDEN_SWIRL_PALETTE_FILES "graphics/archives/golden_swirl/golden_swirl_palettes.gbapal"

const struct GoldenSwirlArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[2];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(GOLDEN_SWIRL_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(GOLDEN_SWIRL_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gMinigameGoldenSwirlArchive = {
    .selection_count = ARRAY_COUNT(gMinigameGoldenSwirlArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gMinigameGoldenSwirlArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 24, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gMinigameGoldenSwirlArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
    },
    .tile_count = sizeof(gMinigameGoldenSwirlArchive.tiles) / 32,
    .tiles = INCBIN_U32(GOLDEN_SWIRL_TILE_FILES),
    .palette_count = sizeof(gMinigameGoldenSwirlArchive.palettes) / 32,
    .palettes = INCBIN_U32(GOLDEN_SWIRL_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gMinigameGoldenSwirlArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef GOLDEN_SWIRL_TILE_FILES
#undef GOLDEN_SWIRL_PALETTE_FILES
