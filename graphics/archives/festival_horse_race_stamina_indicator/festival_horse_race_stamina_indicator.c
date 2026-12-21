#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#define FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_TILE_FILES "graphics/archives/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator_tiles.4bpp"
#define FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_PALETTE_FILES "graphics/archives/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator_palettes.gbapal"

const struct FestivalHorseRaceStaminaIndicatorArchive
{
    u32 selection_count;
    struct IndexedResourceArchiveEntry selections[3];
    u32 group_count;
    struct IndexedResourceArchiveGroupDescriptor groups[6];
    u32 sprite_count;
    struct HardwareSpriteOamRecord sprites[1];
    u32 tile_count;
    u32 tiles[INCBIN_SIZE(FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_TILE_FILES) / sizeof(u32)];
    u32 palette_count;
    u32 palettes[INCBIN_SIZE(FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_PALETTE_FILES) / sizeof(u32)];
    u32 auxiliary_count;
    u32 frame_count;
    struct IndexedResourceEntry frames[6];
} gHorseRaceStaminaIndicatorArchive = {
    .selection_count = ARRAY_COUNT(gHorseRaceStaminaIndicatorArchive.selections),
    .selections = {
        // Frame count, first frame index
        { 2, 0 },
        { 2, 2 },
        { 2, 4 },
    },
    .group_count = ARRAY_COUNT(gHorseRaceStaminaIndicatorArchive.groups),
    .groups = {
        // OAM count/start, tile count/start, palette count/start, auxiliary count/start
        { 1, 0, 4,  0, 1, 0, 0, 0 },
        { 1, 0, 4,  4, 1, 0, 0, 0 },
        { 1, 0, 4,  8, 1, 0, 0, 0 },
        { 1, 0, 4, 12, 1, 0, 0, 0 },
        { 1, 0, 4, 16, 1, 0, 0, 0 },
        { 1, 0, 4, 20, 1, 0, 0, 0 },
    },
    .sprite_count = ARRAY_COUNT(gHorseRaceStaminaIndicatorArchive.sprites),
    .sprites = {
        { .size = ST_OAM_SIZE_1 },
    },
    .tile_count = sizeof(gHorseRaceStaminaIndicatorArchive.tiles) / 32,
    .tiles = INCBIN_U32(FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_TILE_FILES),
    .palette_count = sizeof(gHorseRaceStaminaIndicatorArchive.palettes) / 32,
    .palettes = INCBIN_U32(FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_PALETTE_FILES),
    .auxiliary_count = 0,
    .frame_count = ARRAY_COUNT(gHorseRaceStaminaIndicatorArchive.frames),
    .frames = {
        // Resource group, entry parameter
        { 0, 40 },
        { 1, 40 },
        { 2, 12 },
        { 3, 12 },
        { 4,  8 },
        { 5,  8 },
    },
};

#undef FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_TILE_FILES
#undef FESTIVAL_HORSE_RACE_STAMINA_INDICATOR_PALETTE_FILES
