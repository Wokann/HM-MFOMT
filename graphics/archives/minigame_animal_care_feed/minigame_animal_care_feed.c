#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define MINIGAME_ANIMAL_CARE_FEED_TILE_FILES \
    "graphics/archives/minigame_animal_care_feed/minigame_animal_care_feed_000.4bpp", \
    "graphics/archives/minigame_animal_care_feed/minigame_animal_care_feed_001.4bpp"
#define MINIGAME_ANIMAL_CARE_FEED_PALETTE_FILES "graphics/archives/minigame_animal_care_feed/minigame_animal_care_feed_000.gbapal"

const struct MinigameAnimalCareFeedArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[2];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[2];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(MINIGAME_ANIMAL_CARE_FEED_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(MINIGAME_ANIMAL_CARE_FEED_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[2];
} gAnimalCareFeedSpriteArchive = {
    .selection_count = ARRAY_COUNT(gAnimalCareFeedSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
    },
    .group_count = ARRAY_COUNT(gAnimalCareFeedSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
        { 1, 0, 4, 4, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gAnimalCareFeedSpriteArchive.sprites),
    .sprites = {
        { .x = -8, .y = -8, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gAnimalCareFeedSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(MINIGAME_ANIMAL_CARE_FEED_TILE_FILES),
    .palette_count = sizeof(gAnimalCareFeedSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(MINIGAME_ANIMAL_CARE_FEED_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gAnimalCareFeedSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
    },
};

#undef MINIGAME_ANIMAL_CARE_FEED_TILE_FILES
#undef MINIGAME_ANIMAL_CARE_FEED_PALETTE_FILES
