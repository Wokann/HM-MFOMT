#include "hardware_sprite_buffer.hh"
#include "player_outfit_palettes.h"
#include "resource_archive_records.h"
#include "graphics/others/farm_map_styles.h"

#include "graphics/archives/navigation_arrow/navigation_arrow.c"

const u8 gFarmMapBg3TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_00.map.lz");

const u8 gFarmMapBg2TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_01.map.lz");

const u8 gFarmMapBg1TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_02.map.lz");

const u8 gFarmMapBackgroundTilesLz[] = INCBIN_U8("graphics/others/farm_status/base_tiles.4bpp.lz");

const u16 gFarmMapBackgroundPalette[] = INCBIN_U16("graphics/others/farm_status/base_palettes.gbapal");

const struct FarmMapDoghouseStyleTiles gFarmMapDoghouseStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMapDoghouseStyleTiles.tiles)
            / INCBIN_SIZE("graphics/others/farm_status_exterior_styles_doghouse/doghouse_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_DOGHOUSE_STYLE_TILES_FRAME_FILES),
};

const u16 gFarmMapCoopLevel1PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_1_primary.map");

const u16 gFarmMapCoopLevel0PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_0_primary.map");

const struct FarmMapMailboxStyleTiles gFarmMapMailboxStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMapMailboxStyleTiles.tiles)
            / INCBIN_SIZE("graphics/others/farm_status_exterior_styles_mailbox/mailbox_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_MAILBOX_STYLE_TILES_FRAME_FILES),
};

const u16 gFarmMapHouseLevel2PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_2_primary.map");

const u16 gFarmMapHouseLevel1PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_1_primary.map");

const u16 gFarmMapHouseLevel0PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_0_primary.map");

const struct FarmMapWindowStyleTiles gFarmMapWindowStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_exterior_styles_window/window_style_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMapWindowStyleTiles.tiles)
            / INCBIN_SIZE("graphics/others/farm_status_exterior_styles_window/window_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINDOW_STYLE_TILES_FRAME_FILES),
};

const u16 gFarmMapBarnLevel1PrimaryTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_1_primary.map");

const u16 gFarmMapBarnLevel0PrimaryTilemap[] ALIGN(4) = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_0_primary.map");

const u8 gFarmMapWinterBg3TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_03.map.lz");

const u8 gFarmMapWinterBg2TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_04.map.lz");

const u8 gFarmMapWinterBg1TilemapLz[] = INCBIN_U8("graphics/others/farm_status_secondary_tilemaps/secondary_05.map.lz");

const u8 gFarmMapWinterBackgroundTilesLz[] = INCBIN_U8("graphics/others/farm_status_winter/farm_map_winter_tiles.4bpp.lz");

const u16 gFarmMapWinterBackgroundPalette[] = INCBIN_U16("graphics/others/farm_status_winter/background.gbapal");

#define FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_02.4bpp"
const struct FarmMapDoghouseStyleTiles gFarmMapWinterDoghouseStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp") / 32,
        .frame_count = INCBIN_SIZE(FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES)
            / INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_doghouse/doghouse_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_DOGHOUSE_STYLE_TILES_FRAME_FILES

const u16 gFarmMapCoopLevel1AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_1_alternate.map");

const u16 gFarmMapCoopLevel0AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/coop_level_0_alternate.map");

#define FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_02.4bpp"
const struct FarmMapMailboxStyleTiles gFarmMapWinterMailboxStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp") / 32,
        .frame_count = INCBIN_SIZE(FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES)
            / INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_mailbox/mailbox_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_MAILBOX_STYLE_TILES_FRAME_FILES

const u16 gFarmMapHouseLevel2AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_2_alternate.map");

const u16 gFarmMapHouseLevel1AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_1_alternate.map");

const u16 gFarmMapHouseLevel0AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/farm_house_level_0_alternate.map");

#define FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_01.4bpp", \
    "graphics/others/farm_status_winter_exterior_styles_window/window_style_02.4bpp"
const struct FarmMapWindowStyleTiles gFarmMapWinterWindowStyleTiles = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp") / 32,
        .frame_count = INCBIN_SIZE(FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES)
            / INCBIN_SIZE("graphics/others/farm_status_winter_exterior_styles_window/window_style_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES),
};
#undef FARM_MAP_WINTER_WINDOW_STYLE_TILES_FRAME_FILES

const u16 gFarmMapBarnLevel1AlternateTilemap[] = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_1_alternate.map");

const u16 gFarmMapBarnLevel0AlternateTilemap[] ALIGN(4) = INCBIN_U16("graphics/others/farm_status_tilemaps/barn_level_0_alternate.map");

#include "graphics/archives/dialogue_portraits/dialogue_portraits.c"

#if defined(REGION_US)
const u16 gPlayerOutfitPinkPalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_pink.gbapal");

const u16 gPlayerOutfitPinkFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_pink_fatigue.gbapal");

const u16 gPlayerOutfitGreenPalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_green.gbapal");

const u16 gPlayerOutfitGreenFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_green_fatigue.gbapal");

const u16 gPlayerOutfitOrangePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_orange.gbapal");

const u16 gPlayerOutfitOrangeFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_orange_fatigue.gbapal");

const u16 gPlayerOutfitWhitePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_white.gbapal");

const u16 gPlayerOutfitWhiteFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_white_fatigue.gbapal");

const u16 gPlayerOutfitRedPalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_red.gbapal");

const u16 gPlayerOutfitRedFatiguePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_red_fatigue.gbapal");

const u16 gPlayerOutfitBluePalette[] =
    INCBIN_U16("graphics/archives/actors/player_outfit_blue.gbapal");
#endif

const u16 gPortraitArchivePaletteTrailer[] =
    INCBIN_U16("graphics/archives/dialogue_portraits/palette_trailer.gbapal");

#include "graphics/archives/actors/actors.c"

#include "graphics/archives/town_map_sprites/town_map_sprites.c"

#include "graphics/archives/object_icons/object_icons.c"

const u8 gMapMothersHillMiddleTilesLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz");

const u8 gMapMothersHillMiddleDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz");

const u8 gMapMothersHillMiddleTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_layer_0.map.lz");

const u8 gMapMothersHillMiddleTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_layer_1.map.lz");

const u8 gMapMothersHillMiddleTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_layer_2.map.lz");

const u8 gMapMothersHillMiddleNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz");

const u8 gMapMothersHillMiddleWinterTilesLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz");

const u8 gMapMothersHillMiddleWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_0.map.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_1.map.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_2.map.lz");

const u8 gMapMothersHillMiddleWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz");

const u8 gMapHorseStableTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/horse_stable/horse_stable_layer_0.map.lz");

const u8 gMapHorseStableTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/horse_stable/horse_stable_layer_1.map.lz");

const u8 gMapHorseStableTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/horse_stable/horse_stable_layer_2.map.lz");

const u8 gMapMineralBeachTilesLz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_tiles.4bpp.lz");

const u8 gMapMineralBeachDayPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_day_palette.gbapal.lz");

const u8 gMapMineralBeachTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_layer_0.map.lz");

const u8 gMapMineralBeachTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_layer_1.map.lz");

const u8 gMapMineralBeachTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_layer_2.map.lz");

const u8 gMapMineralBeachNightPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_night_palette.gbapal.lz");

const u8 gMapMineralBeachWinterTilesLz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz");

const u8 gMapMineralBeachWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz");

const u8 gMapMineralBeachWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_layer_0.map.lz");

const u8 gMapMineralBeachWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_layer_1.map.lz");

const u8 gMapMineralBeachWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_layer_2.map.lz");

const u8 gMapMineralBeachWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz");

const u8 gMapFarmAnimalBuildingsTilesLz[] = INCBIN_U8("graphics/maps/chicken_coop/farm_animal_buildings_tiles.4bpp.lz");

const u8 gMapFarmAnimalBuildingsPaletteLz[] = INCBIN_U8("graphics/maps/chicken_coop/farm_animal_buildings_palette.gbapal.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_1f_layer_0.map.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_1f_layer_1.map.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_1f_layer_2.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/poultry_farm_house_2f/poultry_farm_house_2f_layer_0.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/poultry_farm_house_2f/poultry_farm_house_2f_layer_1.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/poultry_farm_house_2f/poultry_farm_house_2f_layer_2.map.lz");

const u8 gMapPoultryFarmHouseTilesLz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz");

const u8 gMapPoultryFarmHousePaletteLz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz");

const u8 gMapChurchTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/church/church_layer_0.map.lz");

const u8 gMapChurchTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/church/church_layer_1.map.lz");

const u8 gMapChurchTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/church/church_layer_2.map.lz");

const u8 gMapCottagesTilesLz[] = INCBIN_U8("graphics/maps/mountain_cottage/cottages_tiles.4bpp.lz");

const u8 gMapCottagesPaletteLz[] = INCBIN_U8("graphics/maps/mountain_cottage/cottages_palette.gbapal.lz");

const u8 gFarmFallFieldDetailTiles[] = INCBIN_U8("graphics/maps/farm/fall_field_detail_tiles.4bpp");

const u16 gFarmFallPalette[] = INCBIN_U16("graphics/maps/farm/fall_palette.gbapal");

const u16 gFieldPlotCabbageRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC39E, 0xC39F, 0xC3A0, 0xC3A1, 0xC3FF, 0xC3FF,
    0xC3A2, 0xC3A3, 0xC3A4, 0xC3A5, 0xC3FF, 0xC3FF, 0xC3A6, 0xC3A7,
    0xC3A8, 0xC3A9, 0xF3FF, 0xF3FF, 0xF383, 0xF384, 0xF385, 0xF386,
};

const u16 gFieldPlotCarrotRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xD3B9, 0xD3BA, 0xD3BB, 0xD3BC, 0xD3BD, 0xD3BE,
    0xD3BF, 0xD3C0, 0xD3C1, 0xD3C2,
};

const u16 gFieldPlotCornRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xC3A5, 0xC3A6, 0xC3A7, 0xC3A8, 0xC3A9, 0xC3AA,
    0xC3AB, 0xC3AC, 0xC3AD, 0xF3FF, 0xC3AE, 0xC3AF, 0xC3B0, 0xC3B1,
    0xC3B2, 0xC3B3, 0xC3B4, 0xC3B5, 0xC3B6, 0xC3B7, 0xC3B8, 0xC3B9,
    0xF375, 0xF376, 0xF377, 0xF378, 0xF379, 0xF37A,
};

const u16 gFieldPlotCucumberRenderVariants[] = {
    0xD3FF, 0xD3FF, 0xD385, 0xD386, 0xD387, 0xD388, 0xD3FF, 0xD3FF,
    0xD389, 0xD38A, 0xD38B, 0xD38C, 0xD3FF, 0xD38D, 0xD38E, 0xD38F,
    0xD390, 0xD391, 0xF3FF, 0xF3FF, 0xF37B, 0xF37C, 0xF37D, 0xF37E,
};

const u16 gFieldPlotEggplantRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xE38E, 0xE38F, 0xE390, 0xE391, 0xE392, 0xE393,
    0xE394, 0xE395, 0xE396, 0xE397, 0xE398, 0xE399, 0xE39A, 0xE39B,
    0xE39C, 0xE39D,
};

const u16 gFieldPlotGreenPepperRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xE3A9, 0xE3AA, 0xE3AB, 0xC3FF, 0xE3AC, 0xE3AD,
    0xE3AE, 0xE3AF, 0xE3AB, 0xC3FF, 0xE3B0, 0xE3B1, 0xE3B2, 0xE3B3,
    0xE3AB, 0xC3FF, 0xE3B4, 0xE3B5, 0xE3B6, 0xE3B7, 0xE3AB, 0xE3B8,
};

const u16 gFieldPlotBlueMagicGrassRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC3CD, 0xC3CE, 0xC3CF, 0xC3D0, 0xC3FF, 0xC3FF,
    0xC3D1, 0xC3D2, 0xC3FF, 0xC3D3, 0xC3DF, 0xC3E0, 0xC3E1, 0xC3D7,
    0xC3D8, 0xC3D9, 0xC3E2, 0xC3E3, 0xC3E4, 0xC3E5, 0xC3FF, 0xC3DE,
};

const u16 gFieldPlotRedMagicGrassRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC3CD, 0xC3CE, 0xC3CF, 0xC3D0, 0xC3FF, 0xC3FF,
    0xC3D1, 0xC3D2, 0xC3FF, 0xC3D3, 0xC3D4, 0xC3D5, 0xC3D6, 0xC3D7,
    0xC3D8, 0xC3D9, 0xC3DA, 0xC3DB, 0xC3DC, 0xC3DD, 0xC3FF, 0xC3DE,
};

const u16 gFieldPlotMoonDropRenderVariants[] = {
    0xE3FF, 0xE3FF, 0xE3AA, 0xE3AB, 0xE3AC, 0xE3AD, 0xE3AE, 0xE3AF,
    0xE3B0, 0xE3B1, 0xE3FF, 0xE3B2, 0xE3B3, 0xE3B4, 0xE3B5, 0xE3B6,
    0xE3FF, 0xE3B7, 0xF3FF, 0xF3FF, 0xF387, 0xF388, 0xF389, 0xF38A,
};

const u16 gFieldPlotOnionRenderVariants[] = {
    0xE3E0, 0xE3E1, 0xE3E2, 0xE3E3, 0xE3E4, 0xE3E5, 0xE3E6, 0xE3E7,
    0xE3E8, 0xE3E9, 0xE3EA, 0xE3EB, 0xF3FF, 0xF3FF, 0xF386, 0xF387,
    0xF388, 0xF389,
};

const u16 gFieldPlotPineappleRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xC3CB, 0xC3CC, 0xC3CD, 0xC3CE, 0xF3FF, 0xC3CF,
    0xC3D0, 0xC3D1, 0xC3D2, 0xC3D3, 0xC3D4, 0xC3D5, 0xC3D6, 0xC3D7,
    0xC3D8, 0xC3D9, 0xC3DA, 0xC3DB, 0xC3DC, 0xC3DD, 0xC3DE, 0xC3DF,
    0xF380, 0xF381, 0xF382, 0xF383, 0xF384, 0xF385,
};

const u16 gFieldPlotPinkCatRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xD3EC, 0xD3ED, 0xD3EE, 0xD3EF, 0xF3FF, 0xF3FF,
    0xD3F0, 0xD3F1, 0xD3F2, 0xD3F3, 0xD3F4, 0xD3F5, 0xD3F6, 0xD3F7,
    0xD3F8, 0xD3F9, 0xF3FF, 0xF3FF, 0xF38A, 0xF38B, 0xF38C, 0xF38D,
};

const u16 gFieldPlotPotatoRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC37B, 0xC37C, 0xC37D, 0xC37E, 0xC37F, 0xC380,
    0xC381, 0xC382, 0xC383, 0xC384, 0xF3FF, 0xF3FF, 0xF377, 0xF378,
    0xF379, 0xF37A,
};

const u16 gFieldPlotPumpkinRenderVariants[] = {
    0xF3FF, 0xD3BA, 0xD3BB, 0xD3BC, 0xD3BD, 0xD3BE, 0xD3BF, 0xD3C0,
    0xD3C1, 0xD3C2, 0xD3C3, 0xD3C4, 0xD3C5, 0xD3C6, 0xD3C7, 0xD3C8,
    0xD3C9, 0xD3CA, 0xF3FF, 0xF37B, 0xF37C, 0xF37D, 0xF37E, 0xF37F,
};

const u16 gFieldPlotSpinachRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xE3C3, 0xE3C4, 0xE3C5, 0xE3C6, 0xE3C7, 0xE3C8,
    0xE3C9, 0xE3CA, 0xE3CB, 0xE3CC,
};

const u8 gFarmSpringFieldDetailTiles[] = INCBIN_U8("graphics/maps/farm/spring_field_detail_tiles.4bpp");

const u16 gFarmSpringPalette[] = INCBIN_U16("graphics/maps/farm/spring_palette.gbapal");

const u16 gFieldPlotStrawberryRenderVariants[] = {
    0xE3FF, 0xE3FF, 0xE392, 0xE393, 0xE394, 0xE395, 0xE3FF, 0xE3FF,
    0xE396, 0xE397, 0xE398, 0xE399, 0xE3FF, 0xE3FF, 0xE39A, 0xE39B,
    0xE39C, 0xE39D, 0xF3FF, 0xF3FF, 0xF37F, 0xF380, 0xF381, 0xF382,
};

const u8 gFarmSummerFieldDetailTiles[] = INCBIN_U8("graphics/maps/farm/summer_field_detail_tiles.4bpp");

const u16 gFarmSummerPalette[] = INCBIN_U16("graphics/maps/farm/summer_palette.gbapal");

const u16 gFieldPlotSweetPotatoRenderVariants[] = {
    0xD39E, 0xC3FF, 0xD39F, 0xD3A0, 0xD3A1, 0xD3A2, 0xD3A3, 0xD3A4,
    0xD3A5, 0xD3A6, 0xD3A7, 0xD3A8,
};

const u16 gFieldPlotTomatoRenderVariants[] = {
    0xF3FF, 0xF3FF, 0xE38F, 0xE390, 0xE391, 0xE392, 0xE393, 0xE394,
    0xE395, 0xE396, 0xE397, 0xE398, 0xE399, 0xE39A, 0xE39B, 0xE39C,
    0xE39D, 0xE39E, 0xE39F, 0xE3A0, 0xE3A1, 0xE3A2, 0xE3A3, 0xE3A4,
    0xF3FF, 0xF3FF, 0xF371, 0xF372, 0xF373, 0xF374,
};

const u16 gFieldPlotToyFlowerRenderVariants[] = {
    0xD3FF, 0xD3FF, 0xD3B8, 0xD3B9, 0xD3FF, 0xD3BA, 0xD3FF, 0xD3FF,
    0xD3BB, 0xD3BC, 0xD3FF, 0xD3BD, 0xD3BE, 0xD3FF, 0xD3BF, 0xD3C0,
    0xD3FF, 0xD3C1, 0xD3C2, 0xD3FF, 0xD3C3, 0xD3C4, 0xD3FF, 0xD3C5,
    0xF3FF, 0xF3FF, 0xF38B, 0xF38C, 0xF38D, 0xF38E,
};

const u16 gFieldPlotTurnipRenderVariants[] = {
    0xC3FF, 0xC3FF, 0xC371, 0xC372, 0xC373, 0xC374, 0xC375, 0xC376,
    0xC377, 0xC378, 0xC379, 0xC37A, 0xF371, 0xF372, 0xF373, 0xF374,
    0xF375, 0xF376,
};

const u8 gMapZackHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/zack_house/zack_house_layer_0.map.lz");

const u8 gMapZackHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/zack_house/zack_house_layer_1.map.lz");

const u8 gMapZackHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/zack_house/zack_house_layer_2.map.lz");

const u8 gMapFarmAndTutorialTilesLz[] = INCBIN_U8("graphics/maps/farm/farm_and_tutorial_tiles.4bpp.lz");

const u8 gMapFarmDayAndTutorialPaletteLz[] = INCBIN_U8("graphics/maps/farm/farm_day_and_tutorial_palette.gbapal.lz");

const u8 gMapFarmTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/farm/farm_layer_0.map.lz");

const u8 gMapFarmTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/farm/farm_layer_1.map.lz");

const u8 gMapFarmTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/farm/farm_layer_2.map.lz");

const u8 gMapFarmNightPaletteLz[] = INCBIN_U8("graphics/maps/farm/farm_night_palette.gbapal.lz");

const u8 gMapFarmWinterTilesLz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_tiles.4bpp.lz");

const u8 gMapFarmWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_day_palette.gbapal.lz");

const u8 gMapFarmWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_layer_0.map.lz");

const u8 gMapFarmWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_layer_1.map.lz");

const u8 gMapFarmWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_layer_2.map.lz");

const u8 gMapFarmWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_night_palette.gbapal.lz");

const u8 gMapBehindChurchAndForestTilesLz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_and_forest_tiles.4bpp.lz");

const u8 gMapBehindChurchAndForestDayPaletteLz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_and_forest_day_palette.gbapal.lz");

const u8 gMapForestTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/forest/forest_layer_0.map.lz");

const u8 gMapForestTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/forest/forest_layer_1.map.lz");

const u8 gMapForestTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/forest/forest_layer_2.map.lz");

const u8 gMapBehindChurchAndForestNightPaletteLz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_and_forest_night_palette.gbapal.lz");

const u8 gMapBehindChurchAndForestWinterTilesLz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz");

const u8 gMapBehindChurchAndForestWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz");

const u8 gMapForestWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/forest_winter/forest_winter_layer_0.map.lz");

const u8 gMapForestWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/forest_winter/forest_winter_layer_1.map.lz");

const u8 gMapForestWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/forest_winter/forest_winter_layer_2.map.lz");

const u8 gMapBehindChurchAndForestWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz");

const u8 gMapEllenHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/ellen_house/ellen_house_layer_0.map.lz");

const u8 gMapEllenHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/ellen_house/ellen_house_layer_1.map.lz");

const u8 gMapEllenHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/ellen_house/ellen_house_layer_2.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/supermarket_back_room/supermarket_back_room_layer_0.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/supermarket_back_room/supermarket_back_room_layer_1.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/supermarket_back_room/supermarket_back_room_layer_2.map.lz");

const u8 gMapSupermarketTilesLz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_tiles.4bpp.lz");

const u8 gMapSupermarketPaletteLz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_palette.gbapal.lz");

const u8 gMapSupermarketTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_layer_0.map.lz");

const u8 gMapSupermarketTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_layer_1.map.lz");

const u8 gMapSupermarketTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_layer_2.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer0Lz[] = INCBIN_U8("graphics/maps/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_0.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer1Lz[] = INCBIN_U8("graphics/maps/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_1.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer2Lz[] = INCBIN_U8("graphics/maps/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_2.map.lz");

const u8 gMapChickenCoopTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/chicken_coop/chicken_coop_layer_0.map.lz");

const u8 gMapChickenCoopTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/chicken_coop/chicken_coop_layer_1.map.lz");

const u8 gMapChickenCoopTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/chicken_coop/chicken_coop_layer_2.map.lz");

const u8 gMapMountainCottageTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mountain_cottage/mountain_cottage_layer_0.map.lz");

const u8 gMapMountainCottageTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mountain_cottage/mountain_cottage_layer_1.map.lz");

const u8 gMapMountainCottageTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mountain_cottage/mountain_cottage_layer_2.map.lz");

const u8 gMapMineralClinic1FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/mineral_clinic_1f_layer_0.map.lz");

const u8 gMapMineralClinic1FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/mineral_clinic_1f_layer_1.map.lz");

const u8 gMapMineralClinic1FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/mineral_clinic_1f_layer_2.map.lz");

const u8 gMapMineralClinic2FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mineral_clinic_2f/mineral_clinic_2f_layer_0.map.lz");

const u8 gMapMineralClinic2FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mineral_clinic_2f/mineral_clinic_2f_layer_1.map.lz");

const u8 gMapMineralClinic2FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mineral_clinic_2f/mineral_clinic_2f_layer_2.map.lz");

const u8 gMapClinicAndChurchTilesLz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz");

const u8 gMapClinicAndChurchPaletteLz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz");

const u8 gMapInn1FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/inn_1f/inn_1f_layer_0.map.lz");

const u8 gMapInn1FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/inn_1f/inn_1f_layer_1.map.lz");

const u8 gMapInn1FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/inn_1f/inn_1f_layer_2.map.lz");

const u8 gMapInnBackRoomTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/inn_back_room/inn_back_room_layer_0.map.lz");

const u8 gMapInnBackRoomTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/inn_back_room/inn_back_room_layer_1.map.lz");

const u8 gMapInnBackRoomTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/inn_back_room/inn_back_room_layer_2.map.lz");

const u8 gMapInn2FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/inn_2f/inn_2f_layer_0.map.lz");

const u8 gMapInn2FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/inn_2f/inn_2f_layer_1.map.lz");

const u8 gMapInn2FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/inn_2f/inn_2f_layer_2.map.lz");

const u8 gMapInnTilesLz[] = INCBIN_U8("graphics/maps/inn_1f/inn_tiles.4bpp.lz");

const u8 gMapInnPaletteLz[] = INCBIN_U8("graphics/maps/inn_1f/inn_palette.gbapal.lz");

const u8 gMapMayorAndEllenHousesTilesLz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz");

const u8 gMapMayorAndEllenHousesPaletteLz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz");

const u8 gMapBasilHouse1FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/basil_house_1f/basil_house_1f_layer_0.map.lz");

const u8 gMapBasilHouse1FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/basil_house_1f/basil_house_1f_layer_1.map.lz");

const u8 gMapBasilHouse1FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/basil_house_1f/basil_house_1f_layer_2.map.lz");

const u8 gMapBasilHouse2FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/basil_house_2f/basil_house_2f_layer_0.map.lz");

const u8 gMapBasilHouse2FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/basil_house_2f/basil_house_2f_layer_1.map.lz");

const u8 gMapBasilHouse2FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/basil_house_2f/basil_house_2f_layer_2.map.lz");

const u8 gMapLibrary1FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/library_1f/library_1f_layer_0.map.lz");

const u8 gMapLibrary1FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/library_1f/library_1f_layer_1.map.lz");

const u8 gMapLibrary1FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/library_1f/library_1f_layer_2.map.lz");

const u8 gMapLibrary2FTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/library_2f/library_2f_layer_0.map.lz");

const u8 gMapLibrary2FTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/library_2f/library_2f_layer_1.map.lz");

const u8 gMapLibrary2FTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/library_2f/library_2f_layer_2.map.lz");

const u8 gMapLibraryAndBasilHouseTilesLz[] = INCBIN_U8("graphics/maps/library_1f/library_and_basil_house_tiles.4bpp.lz");

const u8 gMapLibraryAndBasilHousePaletteLz[] = INCBIN_U8("graphics/maps/library_1f/library_and_basil_house_palette.gbapal.lz");

const u8 gMapHarvestSpritesHutTilesLz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz");

const u8 gMapHarvestSpritesHutPaletteLz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz");

const u8 gMapHarvestSpritesHutTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_layer_0.map.lz");

const u8 gMapHarvestSpritesHutTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_layer_1.map.lz");

const u8 gMapHarvestSpritesHutTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_layer_2.map.lz");

const u8 gMapMayorHouseTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_house_layer_0.map.lz");

const u8 gMapMayorHouseTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_house_layer_1.map.lz");

const u8 gMapMayorHouseTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_house_layer_2.map.lz");

const u8 gMapFarmhouseTilesLz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_tiles.4bpp.lz");

const u8 gMapFarmhousePaletteLz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_palette.gbapal.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer0Lz[] = INCBIN_U8("graphics/maps/farmhouse_upgrade_2/farmhouse_upgrade2_layer_0.map.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer1Lz[] = INCBIN_U8("graphics/maps/farmhouse_upgrade_2/farmhouse_upgrade2_layer_1.map.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer2Lz[] = INCBIN_U8("graphics/maps/farmhouse_upgrade_2/farmhouse_upgrade2_layer_2.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer0Lz[] = INCBIN_U8("graphics/maps/farmhouse_upgrade_1/farmhouse_upgrade1_layer_0.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer1Lz[] = INCBIN_U8("graphics/maps/farmhouse_upgrade_1/farmhouse_upgrade1_layer_1.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer2Lz[] = INCBIN_U8("graphics/maps/farmhouse_upgrade_1/farmhouse_upgrade1_layer_2.map.lz");

const u8 gMapFarmhouseTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_layer_0.map.lz");

const u8 gMapFarmhouseTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_layer_1.map.lz");

const u8 gMapFarmhouseTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_layer_2.map.lz");

const u8 gMapBehindChurchTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_layer_0.map.lz");

const u8 gMapBehindChurchTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_layer_1.map.lz");

const u8 gMapBehindChurchTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_layer_2.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_winter_layer_0.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_winter_layer_1.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_winter_layer_2.map.lz");

const u8 gMapNorthSideTownTilesLz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_tiles.4bpp.lz");

const u8 gMapNorthSideTownDayPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_day_palette.gbapal.lz");

const u8 gMapNorthSideTownTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_layer_0.map.lz");

const u8 gMapNorthSideTownTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_layer_1.map.lz");

const u8 gMapNorthSideTownTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_layer_2.map.lz");

const u8 gMapNorthSideTownNightPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_night_palette.gbapal.lz");

const u8 gMapNorthSideTownWinterTilesLz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz");

const u8 gMapNorthSideTownWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz");

const u8 gMapNorthSideTownWinterTilemapLayer0Lz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_layer_0.map.lz");

const u8 gMapNorthSideTownWinterTilemapLayer1Lz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_layer_1.map.lz");

const u8 gMapNorthSideTownWinterTilemapLayer2Lz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_layer_2.map.lz");

const u8 gMapNorthSideTownWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz");

const u8 gFarmNonWinterFieldBaseTiles[] = INCBIN_U8("graphics/maps/farm/non_winter_field_base_tiles.4bpp");

const u16 gFarmDayPalette[] = INCBIN_U16("graphics/maps/farm/day_palette.gbapal");

const u16 gFieldPlotLargeStoneBottomLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA30A, 0xA30B, 0xA30E, 0xA30F, 0xA3FF, 0xA3FF,
    0xA30A, 0xA30B, 0xA30E, 0xA30F,
};

const u16 gFieldPlotLargeStoneTopLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA302, 0xA303, 0xA306, 0xA307, 0xA3FF, 0xA3FF,
    0xA302, 0xA303, 0xA306, 0xA307,
};

const u16 gFieldPlotLargeStoneBottomRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA30C, 0xA30D, 0xA310, 0xA311, 0xA3FF, 0xA3FF,
    0xA30C, 0xA30D, 0xA310, 0xA311,
};

const u16 gFieldPlotLargeStoneTopRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA304, 0xA305, 0xA308, 0xA309, 0xA3FF, 0xA3FF,
    0xA304, 0xA305, 0xA308, 0xA309,
};

const u16 gFieldPlotBranchRenderVariants[] = {
    0x93FF, 0x93FF, 0xA331, 0xA332, 0xA333, 0xA334, 0xA3FF, 0xA3FF,
    0xA331, 0xA332, 0xA333, 0xA334,
};

const u16 gUnk_FieldPlotRenderRecord_025[] = {
    0x93FF, 0x93FF, 0xA329, 0xA32A, 0xA32B, 0xA32C, 0xA3FF, 0xA3FF,
    0xA329, 0xA32A, 0xA32B, 0xA32C,
};

const u16 gFieldPlotEmptyOverlayTiles[] = {
    0x93FF, 0x93FF, 0x93FF, 0x93FF, 0x93FF, 0x93FF,
};

const u16 gFieldPlotGoldenLumberRenderVariants[] = {
    0x93FF, 0x93FF, 0xA32D, 0xA32E, 0xA32F, 0xA330, 0xA3FF, 0xA3FF,
    0xA32D, 0xA32E, 0xA32F, 0xA330,
};

const u16 gFieldPlotPastureGrassRenderVariants[] = {
    0x93FF, 0x93FF, 0xB365, 0xB366, 0xB36B, 0xB36C, 0x93FF, 0x93FF,
    0xB367, 0xB368, 0xB36B, 0xB36C, 0x93FF, 0x93FF, 0xB365, 0xB366,
    0xB369, 0xB36A, 0x93FF, 0x93FF, 0xB367, 0xB368, 0xB369, 0xB36A,
    0x93FF, 0x93FF, 0xB35D, 0xB35E, 0xB363, 0xB364, 0x93FF, 0x93FF,
    0xB35F, 0xB360, 0xB363, 0xB364, 0x93FF, 0x93FF, 0xB35D, 0xB35E,
    0xB361, 0xB362, 0x93FF, 0x93FF, 0xB35F, 0xB360, 0xB361, 0xB362,
    0x93FF, 0x93FF, 0xB355, 0xB356, 0xB35B, 0xB35C, 0x93FF, 0x93FF,
    0xB357, 0xB358, 0xB35B, 0xB35C, 0x93FF, 0x93FF, 0xB355, 0xB356,
    0xB359, 0xB35A, 0x93FF, 0x93FF, 0xB357, 0xB358, 0xB359, 0xB35A,
    0x93FF, 0x93FF, 0xB36D, 0xB36E, 0xB36F, 0xB370,
};

const u16 gFieldPlotUntilledGroundTiles[] = {
    0x92FE, 0x92FF, 0x9300, 0x9301,
};

const u16 gFieldPlotTilledGroundTiles[] = {
    0x9349, 0x934A, 0x934B, 0x934C,
};

const u16 gFieldPlotWateredGroundTiles[] = {
    0x934D, 0x934E, 0x934F, 0x9350,
};

const u16 gFieldPlotLumberRenderVariants[] = {
    0x93FF, 0x93FF, 0xA325, 0xA326, 0xA327, 0xA328, 0xA3FF, 0xA3FF,
    0xA325, 0xA326, 0xA327, 0xA328,
};

const u16 gFarmNightPalette[] = INCBIN_U16("graphics/maps/farm/night_palette.gbapal");

const u16 gFieldPlotHugeStoneBottomLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA319, 0xA31A, 0xA31D, 0xA31E, 0xA3FF, 0xA3FF,
    0xA319, 0xA31A, 0xA31D, 0xA31E,
};

const u16 gFieldPlotHugeStoneTopLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA312, 0xA313, 0xA315, 0xA316, 0xA3FF, 0xA3FF,
    0xA312, 0xA313, 0xA315, 0xA316,
};

const u16 gFieldPlotHugeStoneBottomRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA31B, 0xA31C, 0xA31F, 0xA320, 0xA3FF, 0xA3FF,
    0xA31B, 0xA31C, 0xA31F, 0xA320,
};

const u16 gFieldPlotHugeStoneTopRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA314, 0x93FF, 0xA317, 0xA318, 0xA3FF, 0xA3FF,
    0xA314, 0xA3FF, 0xA317, 0xA318,
};

const u16 gFieldPlotSeededOverlayTiles[] = {
    0x93FF, 0x93FF, 0x9351, 0x9352, 0x9353, 0x9354,
};

const u16 gFieldPlotStoneRenderVariants[] = {
    0x93FF, 0x93FF, 0xA321, 0xA322, 0xA323, 0xA324, 0xA3FF, 0xA3FF,
    0xA321, 0xA322, 0xA323, 0xA324,
};

const u16 gFieldPlotStumpBottomLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA33D, 0xA33E, 0xA341, 0xA342, 0xA3FF, 0xA3FF,
    0xA33D, 0xA33E, 0xA341, 0xA342,
};

const u16 gFieldPlotStumpTopLeftRenderVariants[] = {
    0x93FF, 0x93FF, 0xA335, 0xA336, 0xA339, 0xA33A, 0xA3FF, 0xA3FF,
    0xA335, 0xA336, 0xA339, 0xA33A,
};

const u16 gFieldPlotStumpBottomRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA33F, 0xA340, 0xA343, 0xA344, 0xA3FF, 0xA3FF,
    0xA33F, 0xA340, 0xA343, 0xA344,
};

const u16 gFieldPlotStumpTopRightRenderVariants[] = {
    0x93FF, 0x93FF, 0xA337, 0xA338, 0xA33B, 0xA33C, 0xA3FF, 0xA3FF,
    0xA337, 0xA338, 0xA33B, 0xA33C,
};

const u16 gFieldPlotWeedRenderVariants[] = {
    0x93FF, 0x93FF, 0xB345, 0xB346, 0xB347, 0xB348,
};

const u8 gFarmWinterFieldBaseTiles[] = INCBIN_U8("graphics/maps/farm/winter_field_base_tiles.4bpp");

const u16 gFarmWinterPalette[] = INCBIN_U16("graphics/maps/farm_winter/weather_palette.gbapal");
