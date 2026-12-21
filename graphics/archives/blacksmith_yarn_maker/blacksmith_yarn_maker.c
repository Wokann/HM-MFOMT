#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define BLACKSMITH_YARN_MAKER_TILE_FILES "graphics/archives/blacksmith_yarn_maker/blacksmith_yarn_maker.4bpp"
#define BLACKSMITH_YARN_MAKER_PALETTE_FILES "graphics/archives/blacksmith_yarn_maker/blacksmith_yarn_maker.gbapal"

const struct BlacksmithYarnMakerArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[1];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(BLACKSMITH_YARN_MAKER_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(BLACKSMITH_YARN_MAKER_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[1];
} gBlacksmithYarnMakerArchive = {
    .selection_count = ARRAY_COUNT(gBlacksmithYarnMakerArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
    },
    .group_count = ARRAY_COUNT(gBlacksmithYarnMakerArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4, 0, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gBlacksmithYarnMakerArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gBlacksmithYarnMakerArchive.tiles) / 32,
    .tiles = INCBIN_U32(BLACKSMITH_YARN_MAKER_TILE_FILES),
    .palette_count = sizeof(gBlacksmithYarnMakerArchive.palettes) / 32,
    .palettes = INCBIN_U32(BLACKSMITH_YARN_MAKER_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gBlacksmithYarnMakerArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
    },
};

#undef BLACKSMITH_YARN_MAKER_TILE_FILES
#undef BLACKSMITH_YARN_MAKER_PALETTE_FILES
