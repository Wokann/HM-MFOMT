#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_HORSE_RACE_TRACK_DUST_TILE_FILES "graphics/archives/festival_horse_race_track_dust/festival_horse_race_track_dust_tiles.4bpp"
#define FESTIVAL_HORSE_RACE_TRACK_DUST_PALETTE_FILES "graphics/archives/festival_horse_race_track_dust/festival_horse_race_track_dust_palettes.gbapal"

const struct FestivalHorseRaceTrackDustArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[1];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[2];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[2];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_HORSE_RACE_TRACK_DUST_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_HORSE_RACE_TRACK_DUST_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[2];
} gHorseRaceTrackDustArchive = {
    .selection_count = ARRAY_COUNT(gHorseRaceTrackDustArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 2, 0 },
    },
    .group_count = ARRAY_COUNT(gHorseRaceTrackDustArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 2, 0, 6, 0, 1, 0, 0, 0 },
        { 2, 0, 6, 6, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gHorseRaceTrackDustArchive.sprites),
    .sprites = {
        { .x = -3, .y = -11, .size = ST_OAM_SIZE_1 },
        { .x = 13, .y = -11, .shape = ST_OAM_V_RECTANGLE, .tile_index = 4 },
    },
    .tile_count = sizeof(gHorseRaceTrackDustArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_HORSE_RACE_TRACK_DUST_TILE_FILES),
    .palette_count = sizeof(gHorseRaceTrackDustArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_HORSE_RACE_TRACK_DUST_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gHorseRaceTrackDustArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
    },
};

#undef FESTIVAL_HORSE_RACE_TRACK_DUST_TILE_FILES
#undef FESTIVAL_HORSE_RACE_TRACK_DUST_PALETTE_FILES
