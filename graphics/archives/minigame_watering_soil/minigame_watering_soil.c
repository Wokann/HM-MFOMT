#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MINIGAME_WATERING_SOIL_TILE_FILES "graphics/archives/minigame_watering_soil/minigame_watering_soil.4bpp"
#define MINIGAME_WATERING_SOIL_PALETTE_FILES "graphics/archives/minigame_watering_soil/minigame_watering_soil.gbapal"

const struct MinigameWateringSoilArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_WATERING_SOIL_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_WATERING_SOIL_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gWateringMinigameSoilTileArchive = {
    .selection_count = ARRAY_COUNT(gWateringMinigameSoilTileArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gWateringMinigameSoilTileArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWateringMinigameSoilTileArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gWateringMinigameSoilTileArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_WATERING_SOIL_TILE_FILES),
    .palette_count = sizeof(gWateringMinigameSoilTileArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_WATERING_SOIL_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWateringMinigameSoilTileArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef MINIGAME_WATERING_SOIL_TILE_FILES
#undef MINIGAME_WATERING_SOIL_PALETTE_FILES
