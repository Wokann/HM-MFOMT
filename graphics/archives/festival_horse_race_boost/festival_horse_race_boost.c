#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_HORSE_RACE_BOOST_TILE_FILES "graphics/archives/festival_horse_race_boost/festival_horse_race_boost_tiles.4bpp"
#define FESTIVAL_HORSE_RACE_BOOST_PALETTE_FILES "graphics/archives/festival_horse_race_boost/festival_horse_race_boost_palettes.gbapal"

const struct FestivalHorseRaceBoostArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[4];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[4];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_HORSE_RACE_BOOST_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_HORSE_RACE_BOOST_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gHorseRaceBoostOverlayArchive = {
    .selection_count = ARRAY_COUNT(gHorseRaceBoostOverlayArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 4, 0 },
    },
    .group_count = ARRAY_COUNT(gHorseRaceBoostOverlayArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 1, 4,  4, 1, 0, 0, 0 },
        { 1, 2, 4,  8, 1, 0, 0, 0 },
        { 1, 3, 4, 12, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gHorseRaceBoostOverlayArchive.sprites),
    .sprites = {
        { .x = -16, .y = -32, .size = ST_OAM_SIZE_1 },
        { .x = -10, .y = -30, .size = ST_OAM_SIZE_1 },
        { .x = -6, .y = -28, .size = ST_OAM_SIZE_1 },
        { .x = -3, .y = -26, .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gHorseRaceBoostOverlayArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_HORSE_RACE_BOOST_TILE_FILES),
    .palette_count = sizeof(gHorseRaceBoostOverlayArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_HORSE_RACE_BOOST_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gHorseRaceBoostOverlayArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 6 },
        { 1, 6 },
        { 2, 6 },
        { 3, 6 },
    },
};

#undef FESTIVAL_HORSE_RACE_BOOST_TILE_FILES
#undef FESTIVAL_HORSE_RACE_BOOST_PALETTE_FILES
