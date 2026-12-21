#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define SHOP_QUANTITY_ARROW_TILE_FILES "graphics/archives/shop_quantity_arrow/shop_quantity_arrow_tiles.4bpp"
#define SHOP_QUANTITY_ARROW_PALETTE_FILES "graphics/archives/shop_quantity_arrow/shop_quantity_arrow_palettes.gbapal"

const struct ShopQuantityArrowArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[2];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[4];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[3];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(SHOP_QUANTITY_ARROW_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(SHOP_QUANTITY_ARROW_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gShopQuantityArrowArchive = {
    .selection_count = ARRAY_COUNT(gShopQuantityArrowArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 2, 0 },
        { 2, 2 },
    },
    .group_count = ARRAY_COUNT(gShopQuantityArrowArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 1, 0, 1, 0, 0, 0 },
        { 1, 1, 1, 0, 1, 0, 0, 0 },
        { 1, 2, 1, 1, 1, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gShopQuantityArrowArchive.sprites),
    .sprites = {
        { .y = 1 },
        { 0 },
        { .y = -1 },
    },
    .tile_count = sizeof(gShopQuantityArrowArchive.tiles) / 32,
    .tiles = INCBIN_U32(SHOP_QUANTITY_ARROW_TILE_FILES),
    .palette_count = sizeof(gShopQuantityArrowArchive.palettes) / 32,
    .palettes = INCBIN_U32(SHOP_QUANTITY_ARROW_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gShopQuantityArrowArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 16 },
        { 1, 12 },
        { 2, 16 },
        { 3, 12 },
    },
};

#undef SHOP_QUANTITY_ARROW_TILE_FILES
#undef SHOP_QUANTITY_ARROW_PALETTE_FILES
