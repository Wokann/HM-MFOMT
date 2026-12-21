#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define EVENT_SCROLLING_SPRITES_TILE_FILES "graphics/archives/event_scrolling_sprites/event_scrolling_sprites_tiles.4bpp"
#define EVENT_SCROLLING_SPRITES_PALETTE_FILES "graphics/archives/event_scrolling_sprites/event_scrolling_sprites_palettes.gbapal"

const struct EventScrollingSpritesArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[6];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[6];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[20];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(EVENT_SCROLLING_SPRITES_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(EVENT_SCROLLING_SPRITES_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[6];
} gEventScrollingSpriteArchive = {
    .selection_count = ARRAY_COUNT(gEventScrollingSpriteArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
        { 1, 2 },
        { 1, 3 },
        { 1, 4 },
        { 1, 5 },
    },
    .group_count = ARRAY_COUNT(gEventScrollingSpriteArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 8,  0, 39,  0, 1, 0, 0, 0 },
        { 8,  8, 48, 39, 1, 0, 0, 0 },
        { 4, 16, 22, 87, 1, 0, 0, 0 },
        { 8,  0, 39,  0, 1, 1, 0, 0 },
        { 8,  8, 48, 39, 1, 1, 0, 0 },
        { 4, 16, 22, 87, 1, 1, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gEventScrollingSpriteArchive.sprites),
    .sprites = {
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 96, .shape = ST_OAM_V_RECTANGLE, .tile_index = 24 },
        { .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 26 },
        { .x = 32, .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 30 },
        { .x = 64, .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 34 },
        { .x = 96, .y = 16, .tile_index = 38 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
        { .x = 96, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 24 },
        { .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 32 },
        { .x = 32, .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 36 },
        { .x = 64, .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 40 },
        { .x = 96, .y = 16, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_1, .tile_index = 44 },
        { .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_H_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 8 },
        { .x = 64, .size = ST_OAM_SIZE_1, .tile_index = 16 },
        { .x = 80, .shape = ST_OAM_V_RECTANGLE, .tile_index = 20 },
    },
    .tile_count = sizeof(gEventScrollingSpriteArchive.tiles) / 32,
    .tiles = INCBIN_U32(EVENT_SCROLLING_SPRITES_TILE_FILES),
    .palette_count = sizeof(gEventScrollingSpriteArchive.palettes) / 32,
    .palettes = INCBIN_U32(EVENT_SCROLLING_SPRITES_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gEventScrollingSpriteArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
        { 2, 0 },
        { 3, 0 },
        { 4, 0 },
        { 5, 0 },
    },
};

#undef EVENT_SCROLLING_SPRITES_TILE_FILES
#undef EVENT_SCROLLING_SPRITES_PALETTE_FILES
