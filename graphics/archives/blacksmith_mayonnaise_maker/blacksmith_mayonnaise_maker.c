#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define BLACKSMITH_MAYONNAISE_MAKER_TILE_FILES "graphics/archives/blacksmith_mayonnaise_maker/blacksmith_mayonnaise_maker.4bpp"
#define BLACKSMITH_MAYONNAISE_MAKER_PALETTE_FILES "graphics/archives/blacksmith_mayonnaise_maker/blacksmith_mayonnaise_maker.gbapal"

const struct BlacksmithMayonnaiseMakerArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(BLACKSMITH_MAYONNAISE_MAKER_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(BLACKSMITH_MAYONNAISE_MAKER_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gBlacksmithMayonnaiseMakerArchive = {
    .selection_count = ARRAY_COUNT(gBlacksmithMayonnaiseMakerArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gBlacksmithMayonnaiseMakerArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gBlacksmithMayonnaiseMakerArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gBlacksmithMayonnaiseMakerArchive.tiles) / 32,
    .tiles = INCBIN_U32(BLACKSMITH_MAYONNAISE_MAKER_TILE_FILES),
    .palette_count = sizeof(gBlacksmithMayonnaiseMakerArchive.palettes) / 32,
    .palettes = INCBIN_U32(BLACKSMITH_MAYONNAISE_MAKER_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gBlacksmithMayonnaiseMakerArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef BLACKSMITH_MAYONNAISE_MAKER_TILE_FILES
#undef BLACKSMITH_MAYONNAISE_MAKER_PALETTE_FILES
