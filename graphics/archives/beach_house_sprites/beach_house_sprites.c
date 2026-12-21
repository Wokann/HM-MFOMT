#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define BEACH_HOUSE_SPRITES_TILE_FILES "graphics/archives/beach_house_sprites/beach_house_sprites_tiles.4bpp"
#define BEACH_HOUSE_SPRITES_PALETTE_FILES "graphics/archives/beach_house_sprites/beach_house_sprites_palettes.gbapal"

const struct BeachHouseSpritesArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[4];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[16];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(BEACH_HOUSE_SPRITES_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(BEACH_HOUSE_SPRITES_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[16];
} gWorldBeachHouseSpriteArchive = {
    .selection_count = ARRAY_COUNT(gWorldBeachHouseSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4,  0 },
        { 4,  4 },
        { 4,  8 },
        { 4, 12 },
    },
    .group_count = ARRAY_COUNT(gWorldBeachHouseSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 24,   0, 1, 0, 0, 0 },
        { 2, 0, 24,  24, 1, 0, 0, 0 },
        { 2, 0, 24,  48, 1, 0, 0, 0 },
        { 2, 0, 24,  72, 1, 0, 0, 0 },
        { 2, 0, 24,  96, 1, 1, 0, 0 },
        { 2, 0, 24, 120, 1, 1, 0, 0 },
        { 2, 0, 24, 144, 1, 1, 0, 0 },
        { 2, 0, 24, 168, 1, 1, 0, 0 },
        { 2, 0, 24, 192, 1, 2, 0, 0 },
        { 2, 0, 24, 216, 1, 2, 0, 0 },
        { 2, 0, 24, 240, 1, 2, 0, 0 },
        { 2, 0, 24, 264, 1, 2, 0, 0 },
        { 2, 0, 24, 288, 1, 3, 0, 0 },
        { 2, 0, 24, 312, 1, 3, 0, 0 },
        { 2, 0, 24, 336, 1, 3, 0, 0 },
        { 2, 0, 24, 360, 1, 3, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gWorldBeachHouseSpriteArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
    },
    .tile_count = sizeof(gWorldBeachHouseSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(BEACH_HOUSE_SPRITES_TILE_FILES),
    .palette_count = sizeof(gWorldBeachHouseSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(BEACH_HOUSE_SPRITES_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gWorldBeachHouseSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        {  0, 12 },
        {  1, 12 },
        {  2, 12 },
        {  3, 12 },
        {  4, 12 },
        {  5, 12 },
        {  6, 12 },
        {  7, 12 },
        {  8, 14 },
        {  9, 14 },
        { 10, 14 },
        { 11, 14 },
        { 12, 12 },
        { 13, 12 },
        { 14, 12 },
        { 15, 12 },
    },
};

#undef BEACH_HOUSE_SPRITES_TILE_FILES
#undef BEACH_HOUSE_SPRITES_PALETTE_FILES
