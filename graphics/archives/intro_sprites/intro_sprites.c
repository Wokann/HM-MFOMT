#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define INTRO_SPRITES_TILE_FILES "graphics/archives/intro_sprites/frame_0000.4bpp"
#define INTRO_SPRITES_PALETTE_FILES "graphics/archives/intro_sprites/frame_0000.gbapal"

const struct IntroSpritesArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[3];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(INTRO_SPRITES_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(INTRO_SPRITES_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gIntroSceneSmallIndexedArchive = {
    .selection_count = ARRAY_COUNT(gIntroSceneSmallIndexedArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4, 0 },
    },
    .group_count = ARRAY_COUNT(gIntroSceneSmallIndexedArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
        { 1, 1, 4, 0, 1, 0, 0, 0 },
        { 1, 2, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gIntroSceneSmallIndexedArchive.sprites),
    .sprites = {
        { .x = -16, .y = -6, .size = ST_OAM_SIZE_1 },
        { .x = -15, .y = -6, .size = ST_OAM_SIZE_1 },
        { .x = -14, .y = -6, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gIntroSceneSmallIndexedArchive.tiles) / 32,
    .tiles = INCBIN_U32(INTRO_SPRITES_TILE_FILES),
    .palette_count = sizeof(gIntroSceneSmallIndexedArchive.palettes) / 32,
    .palettes = INCBIN_U32(INTRO_SPRITES_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gIntroSceneSmallIndexedArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 6 },
        { 1, 6 },
        { 2, 6 },
        { 1, 6 },
    },
};

#undef INTRO_SPRITES_TILE_FILES
#undef INTRO_SPRITES_PALETTE_FILES
