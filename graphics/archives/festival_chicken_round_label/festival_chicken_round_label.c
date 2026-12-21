#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_CHICKEN_ROUND_LABEL_TILE_FILES "graphics/archives/festival_chicken_round_label/festival_chicken_round_label_tiles.4bpp"
#define FESTIVAL_CHICKEN_ROUND_LABEL_PALETTE_FILES "graphics/archives/festival_chicken_round_label/festival_chicken_round_label_palettes.gbapal"

const struct FestivalChickenRoundLabelArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[3];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[3];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_CHICKEN_ROUND_LABEL_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_CHICKEN_ROUND_LABEL_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[3];
} gChickenFestivalRoundLabelArchive = {
    .selection_count = ARRAY_COUNT(gChickenFestivalRoundLabelArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
        { 1, 2 },
    },
    .group_count = ARRAY_COUNT(gChickenFestivalRoundLabelArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 24,  0, 1, 0, 0, 0 },
        { 2, 0, 24, 24, 1, 0, 0, 0 },
        { 2, 0, 24, 48, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gChickenFestivalRoundLabelArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_2 },
        { .x = 32, .shape = ST_OAM_V_RECTANGLE, .size = ST_OAM_SIZE_2, .tile_index = 16 },
    },
    .tile_count = sizeof(gChickenFestivalRoundLabelArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_CHICKEN_ROUND_LABEL_TILE_FILES),
    .palette_count = sizeof(gChickenFestivalRoundLabelArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_CHICKEN_ROUND_LABEL_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gChickenFestivalRoundLabelArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
        { 2, 0 },
    },
};

#undef FESTIVAL_CHICKEN_ROUND_LABEL_TILE_FILES
#undef FESTIVAL_CHICKEN_ROUND_LABEL_PALETTE_FILES
