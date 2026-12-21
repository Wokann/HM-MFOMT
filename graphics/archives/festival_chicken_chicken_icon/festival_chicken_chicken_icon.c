#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_CHICKEN_CHICKEN_ICON_TILE_FILES "graphics/archives/festival_chicken_chicken_icon/festival_chicken_chicken_icon.4bpp"
#define FESTIVAL_CHICKEN_CHICKEN_ICON_PALETTE_FILES "graphics/archives/festival_chicken_chicken_icon/festival_chicken_chicken_icon.gbapal"

const struct FestivalChickenChickenIconArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_CHICKEN_CHICKEN_ICON_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_CHICKEN_CHICKEN_ICON_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gChickenFestivalChickenIconArchive = {
    .selection_count = ARRAY_COUNT(gChickenFestivalChickenIconArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gChickenFestivalChickenIconArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gChickenFestivalChickenIconArchive.sprites),
    .sprites = {
        { .shape = ST_OAM_H_RECTANGLE },
        { .y = 8, .shape = ST_OAM_H_RECTANGLE, .tile_index = 2 },
    },
    .tile_count = sizeof(gChickenFestivalChickenIconArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_CHICKEN_CHICKEN_ICON_TILE_FILES),
    .palette_count = sizeof(gChickenFestivalChickenIconArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_CHICKEN_CHICKEN_ICON_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gChickenFestivalChickenIconArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef FESTIVAL_CHICKEN_CHICKEN_ICON_TILE_FILES
#undef FESTIVAL_CHICKEN_CHICKEN_ICON_PALETTE_FILES
