#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define SPECIAL_MERCHANT_RECORD_PLAYER_TILE_FILES "graphics/archives/special_merchant_record_player/special_merchant_record_player.4bpp"
#define SPECIAL_MERCHANT_RECORD_PLAYER_PALETTE_FILES "graphics/archives/special_merchant_record_player/special_merchant_record_player.gbapal"

const struct SpecialMerchantRecordPlayerArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(SPECIAL_MERCHANT_RECORD_PLAYER_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(SPECIAL_MERCHANT_RECORD_PLAYER_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gSpecialMerchantRecordPlayerArchive = {
    .selection_count = ARRAY_COUNT(gSpecialMerchantRecordPlayerArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gSpecialMerchantRecordPlayerArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gSpecialMerchantRecordPlayerArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gSpecialMerchantRecordPlayerArchive.tiles) / 32,
    .tiles = INCBIN_U32(SPECIAL_MERCHANT_RECORD_PLAYER_TILE_FILES),
    .palette_count = sizeof(gSpecialMerchantRecordPlayerArchive.palettes) / 32,
    .palettes = INCBIN_U32(SPECIAL_MERCHANT_RECORD_PLAYER_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gSpecialMerchantRecordPlayerArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef SPECIAL_MERCHANT_RECORD_PLAYER_TILE_FILES
#undef SPECIAL_MERCHANT_RECORD_PLAYER_PALETTE_FILES
