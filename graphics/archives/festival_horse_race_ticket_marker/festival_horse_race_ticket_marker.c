#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_HORSE_RACE_TICKET_MARKER_TILE_FILES \
    "graphics/archives/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker_000.4bpp", \
    "graphics/archives/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker_001.4bpp", \
    "graphics/archives/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker_002.4bpp", \
    "graphics/archives/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker_003.4bpp"
#define FESTIVAL_HORSE_RACE_TICKET_MARKER_PALETTE_FILES "graphics/archives/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker_000.gbapal"

const struct FestivalHorseRaceTicketMarkerArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[4];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[4];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_HORSE_RACE_TICKET_MARKER_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_HORSE_RACE_TICKET_MARKER_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[4];
} gHorseRaceTicketEntryMarkerArchive = {
    .selection_count = ARRAY_COUNT(gHorseRaceTicketEntryMarkerArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 1, 0 },
        { 1, 1 },
        { 1, 2 },
        { 1, 3 },
    },
    .group_count = ARRAY_COUNT(gHorseRaceTicketEntryMarkerArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 0, 4,  4, 1, 0, 0, 0 },
        { 1, 0, 4,  8, 1, 0, 0, 0 },
        { 1, 0, 4, 12, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gHorseRaceTicketEntryMarkerArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gHorseRaceTicketEntryMarkerArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_HORSE_RACE_TICKET_MARKER_TILE_FILES),
    .palette_count = sizeof(gHorseRaceTicketEntryMarkerArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_HORSE_RACE_TICKET_MARKER_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gHorseRaceTicketEntryMarkerArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 0 },
        { 1, 0 },
        { 2, 0 },
        { 3, 0 },
    },
};

#undef FESTIVAL_HORSE_RACE_TICKET_MARKER_TILE_FILES
#undef FESTIVAL_HORSE_RACE_TICKET_MARKER_PALETTE_FILES
