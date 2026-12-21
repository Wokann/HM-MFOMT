#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MINIGAME_WATERING_SEEDLING_TILE_FILES "graphics/archives/minigame_watering_seedling/minigame_watering_seedling.4bpp"
#define MINIGAME_WATERING_SEEDLING_PALETTE_FILES "graphics/archives/minigame_watering_seedling/minigame_watering_seedling.gbapal"

const struct MinigameWateringSeedlingArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_WATERING_SEEDLING_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_WATERING_SEEDLING_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gWateringMinigameSeedlingArchive = {
    .selection_count = ARRAY_COUNT(gWateringMinigameSeedlingArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gWateringMinigameSeedlingArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWateringMinigameSeedlingArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gWateringMinigameSeedlingArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_WATERING_SEEDLING_TILE_FILES),
    .palette_count = sizeof(gWateringMinigameSeedlingArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_WATERING_SEEDLING_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWateringMinigameSeedlingArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef MINIGAME_WATERING_SEEDLING_TILE_FILES
#undef MINIGAME_WATERING_SEEDLING_PALETTE_FILES
