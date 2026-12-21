#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define TOWN_MAP_SPRITES_TILE_FILES "graphics/archives/town_map_sprites/town_map_sprites_tiles.4bpp"
#define TOWN_MAP_SPRITES_PALETTE_FILES "graphics/archives/town_map_sprites/town_map_sprites_palettes.gbapal"

const struct TownMapSpritesArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[3];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[16];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[3];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(TOWN_MAP_SPRITES_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(TOWN_MAP_SPRITES_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[16];
} gWorldMapSpriteArchive = {
    .selection_count = ARRAY_COUNT(gWorldMapSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 6,  0 },
        { 6,  6 },
        { 4, 12 },
    },
    .group_count = ARRAY_COUNT(gWorldMapSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 6,  0, 1, 0, 0, 0 },
        { 2, 0, 6,  6, 1, 0, 0, 0 },
        { 2, 0, 6, 12, 1, 0, 0, 0 },
        { 2, 0, 6, 18, 1, 0, 0, 0 },
        { 2, 0, 6, 24, 1, 0, 0, 0 },
        { 2, 0, 6, 30, 1, 0, 0, 0 },
        { 2, 0, 6,  0, 1, 0, 0, 0 },
        { 2, 0, 6,  6, 1, 0, 0, 0 },
        { 2, 0, 6, 12, 1, 0, 0, 0 },
        { 2, 0, 6, 18, 1, 0, 0, 0 },
        { 2, 0, 6, 24, 1, 0, 0, 0 },
        { 2, 0, 6, 30, 1, 0, 0, 0 },
        { 1, 2, 4, 36, 1, 1, 0, 0 },
        { 1, 2, 4, 40, 1, 1, 0, 0 },
        { 1, 2, 4, 44, 1, 1, 0, 0 },
        { 1, 2, 4, 48, 1, 1, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWorldMapSpriteArchive.sprites),
    .sprites = {
        { .x = -8, .y = -24, .size = ST_OAM_SIZE_1 },
        { .x = -8, .y = -8, .shape = ST_OAM_H_RECTANGLE, .tile_index = 4 },
        { .x = -8, .y = -8, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gWorldMapSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(TOWN_MAP_SPRITES_TILE_FILES),
    .palette_count = sizeof(gWorldMapSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(TOWN_MAP_SPRITES_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWorldMapSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 16 },
        {  1, 16 },
        {  2, 16 },
        {  3, 16 },
        {  4, 16 },
        {  5, 16 },
        {  6, 16 },
        {  7, 16 },
        {  8, 16 },
        {  9, 16 },
        { 10, 16 },
        { 11, 16 },
        { 12, 18 },
        { 13, 18 },
        { 14, 18 },
        { 15, 18 },
    },
};

#undef TOWN_MAP_SPRITES_TILE_FILES
#undef TOWN_MAP_SPRITES_PALETTE_FILES
