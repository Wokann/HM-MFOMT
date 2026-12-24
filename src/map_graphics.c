#include "field_graphics.h"
#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"
#include "graphics/maps/tile_patch_frames.h"
#include "generated/maps/doors.h"

const u8 gMapMothersHillMiddleTilesLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz");

const u8 gMapMothersHillMiddleDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz");

const u8 gMapMothersHillMiddleTilemapLayer0Lz[] = INCBIN_U8("data/maps/mothers_hill_middle/layouts/normal/layer_0.map.lz");

const u8 gMapMothersHillMiddleTilemapLayer1Lz[] = INCBIN_U8("data/maps/mothers_hill_middle/layouts/normal/layer_1.map.lz");

const u8 gMapMothersHillMiddleTilemapLayer2Lz[] = INCBIN_U8("data/maps/mothers_hill_middle/layouts/normal/layer_2.map.lz");

const u8 gMapMothersHillMiddleNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz");

const u8 gMapMothersHillMiddleWinterTilesLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz");

const u8 gMapMothersHillMiddleWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/mothers_hill_middle/layouts/winter/layer_0.map.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/mothers_hill_middle/layouts/winter/layer_1.map.lz");

const u8 gMapMothersHillMiddleWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/mothers_hill_middle/layouts/winter/layer_2.map.lz");

const u8 gMapMothersHillMiddleWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz");

const u8 gMapHorseStableTilemapLayer0Lz[] = INCBIN_U8("data/maps/horse_stable/layouts/normal/layer_0.map.lz");

const u8 gMapHorseStableTilemapLayer1Lz[] = INCBIN_U8("data/maps/horse_stable/layouts/normal/layer_1.map.lz");

const u8 gMapHorseStableTilemapLayer2Lz[] = INCBIN_U8("data/maps/horse_stable/layouts/normal/layer_2.map.lz");

const u8 gMapMineralBeachTilesLz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_tiles.4bpp.lz");

const u8 gMapMineralBeachDayPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_day_palette.gbapal.lz");

const u8 gMapMineralBeachTilemapLayer0Lz[] = INCBIN_U8("data/maps/mineral_beach/layouts/normal/layer_0.map.lz");

const u8 gMapMineralBeachTilemapLayer1Lz[] = INCBIN_U8("data/maps/mineral_beach/layouts/normal/layer_1.map.lz");

const u8 gMapMineralBeachTilemapLayer2Lz[] = INCBIN_U8("data/maps/mineral_beach/layouts/normal/layer_2.map.lz");

const u8 gMapMineralBeachNightPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach/mineral_beach_night_palette.gbapal.lz");

const u8 gMapMineralBeachWinterTilesLz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz");

const u8 gMapMineralBeachWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz");

const u8 gMapMineralBeachWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/mineral_beach/layouts/winter/layer_0.map.lz");

const u8 gMapMineralBeachWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/mineral_beach/layouts/winter/layer_1.map.lz");

const u8 gMapMineralBeachWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/mineral_beach/layouts/winter/layer_2.map.lz");

const u8 gMapMineralBeachWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz");

const u8 gMapFarmAnimalBuildingsTilesLz[] = INCBIN_U8("graphics/maps/chicken_coop/farm_animal_buildings_tiles.4bpp.lz");

const u8 gMapFarmAnimalBuildingsPaletteLz[] = INCBIN_U8("graphics/maps/chicken_coop/farm_animal_buildings_palette.gbapal.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/poultry_farm_house_1f/layouts/normal/layer_0.map.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/poultry_farm_house_1f/layouts/normal/layer_1.map.lz");

const u8 gMapPoultryFarmHouse1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/poultry_farm_house_1f/layouts/normal/layer_2.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/poultry_farm_house_2f/layouts/normal/layer_0.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/poultry_farm_house_2f/layouts/normal/layer_1.map.lz");

const u8 gMapPoultryFarmHouse2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/poultry_farm_house_2f/layouts/normal/layer_2.map.lz");

const u8 gMapPoultryFarmHouseTilesLz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz");

const u8 gMapPoultryFarmHousePaletteLz[] = INCBIN_U8("graphics/maps/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz");

const u8 gMapChurchTilemapLayer0Lz[] = INCBIN_U8("data/maps/church/layouts/normal/layer_0.map.lz");

const u8 gMapChurchTilemapLayer1Lz[] = INCBIN_U8("data/maps/church/layouts/normal/layer_1.map.lz");

const u8 gMapChurchTilemapLayer2Lz[] = INCBIN_U8("data/maps/church/layouts/normal/layer_2.map.lz");

const u8 gMapCottagesTilesLz[] = INCBIN_U8("graphics/maps/mountain_cottage/cottages_tiles.4bpp.lz");

const u8 gMapCottagesPaletteLz[] = INCBIN_U8("graphics/maps/mountain_cottage/cottages_palette.gbapal.lz");

const u8 gFarmFallFieldDetailTiles[] = INCBIN_U8("graphics/maps/farm/fall_field_detail_tiles.4bpp");

const u16 gFarmFallPalette[] = INCBIN_U16("graphics/maps/farm/fall_palette.gbapal");

const struct FieldPlotRenderData gFieldPlotCabbageRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xC39E, 0xC39F }, { 0xC3A0, 0xC3A1 } } },
    { { { 0xC3FF, 0xC3FF }, { 0xC3A2, 0xC3A3 }, { 0xC3A4, 0xC3A5 } } },
    { { { 0xC3FF, 0xC3FF }, { 0xC3A6, 0xC3A7 }, { 0xC3A8, 0xC3A9 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF383, 0xF384 }, { 0xF385, 0xF386 } } },
};

const struct FieldPlotRenderData gFieldPlotCarrotRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xD3B9, 0xD3BA }, { 0xD3BB, 0xD3BC } } },
    { { { 0xD3BD, 0xD3BE }, { 0xD3BF, 0xD3C0 }, { 0xD3C1, 0xD3C2 } } },
};

const struct FieldPlotRenderData gFieldPlotCornRenderVariants[] = {
    { { { 0xF3FF, 0xF3FF }, { 0xC3A5, 0xC3A6 }, { 0xC3A7, 0xC3A8 } } },
    { { { 0xC3A9, 0xC3AA }, { 0xC3AB, 0xC3AC }, { 0xC3AD, 0xF3FF } } },
    { { { 0xC3AE, 0xC3AF }, { 0xC3B0, 0xC3B1 }, { 0xC3B2, 0xC3B3 } } },
    { { { 0xC3B4, 0xC3B5 }, { 0xC3B6, 0xC3B7 }, { 0xC3B8, 0xC3B9 } } },
    { { { 0xF375, 0xF376 }, { 0xF377, 0xF378 }, { 0xF379, 0xF37A } } },
};

const struct FieldPlotRenderData gFieldPlotCucumberRenderVariants[] = {
    { { { 0xD3FF, 0xD3FF }, { 0xD385, 0xD386 }, { 0xD387, 0xD388 } } },
    { { { 0xD3FF, 0xD3FF }, { 0xD389, 0xD38A }, { 0xD38B, 0xD38C } } },
    { { { 0xD3FF, 0xD38D }, { 0xD38E, 0xD38F }, { 0xD390, 0xD391 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF37B, 0xF37C }, { 0xF37D, 0xF37E } } },
};

const struct FieldPlotRenderData gFieldPlotEggplantRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xE38E, 0xE38F }, { 0xE390, 0xE391 } } },
    { { { 0xE392, 0xE393 }, { 0xE394, 0xE395 }, { 0xE396, 0xE397 } } },
    { { { 0xE398, 0xE399 }, { 0xE39A, 0xE39B }, { 0xE39C, 0xE39D } } },
};

const struct FieldPlotRenderData gFieldPlotGreenPepperRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xE3A9, 0xE3AA }, { 0xE3AB, 0xC3FF } } },
    { { { 0xE3AC, 0xE3AD }, { 0xE3AE, 0xE3AF }, { 0xE3AB, 0xC3FF } } },
    { { { 0xE3B0, 0xE3B1 }, { 0xE3B2, 0xE3B3 }, { 0xE3AB, 0xC3FF } } },
    { { { 0xE3B4, 0xE3B5 }, { 0xE3B6, 0xE3B7 }, { 0xE3AB, 0xE3B8 } } },
};

const struct FieldPlotRenderData gFieldPlotBlueMagicGrassRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xC3CD, 0xC3CE }, { 0xC3CF, 0xC3D0 } } },
    { { { 0xC3FF, 0xC3FF }, { 0xC3D1, 0xC3D2 }, { 0xC3FF, 0xC3D3 } } },
    { { { 0xC3DF, 0xC3E0 }, { 0xC3E1, 0xC3D7 }, { 0xC3D8, 0xC3D9 } } },
    { { { 0xC3E2, 0xC3E3 }, { 0xC3E4, 0xC3E5 }, { 0xC3FF, 0xC3DE } } },
};

const struct FieldPlotRenderData gFieldPlotRedMagicGrassRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xC3CD, 0xC3CE }, { 0xC3CF, 0xC3D0 } } },
    { { { 0xC3FF, 0xC3FF }, { 0xC3D1, 0xC3D2 }, { 0xC3FF, 0xC3D3 } } },
    { { { 0xC3D4, 0xC3D5 }, { 0xC3D6, 0xC3D7 }, { 0xC3D8, 0xC3D9 } } },
    { { { 0xC3DA, 0xC3DB }, { 0xC3DC, 0xC3DD }, { 0xC3FF, 0xC3DE } } },
};

const struct FieldPlotRenderData gFieldPlotMoonDropRenderVariants[] = {
    { { { 0xE3FF, 0xE3FF }, { 0xE3AA, 0xE3AB }, { 0xE3AC, 0xE3AD } } },
    { { { 0xE3AE, 0xE3AF }, { 0xE3B0, 0xE3B1 }, { 0xE3FF, 0xE3B2 } } },
    { { { 0xE3B3, 0xE3B4 }, { 0xE3B5, 0xE3B6 }, { 0xE3FF, 0xE3B7 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF387, 0xF388 }, { 0xF389, 0xF38A } } },
};

const struct FieldPlotRenderData gFieldPlotOnionRenderVariants[] = {
    { { { 0xE3E0, 0xE3E1 }, { 0xE3E2, 0xE3E3 }, { 0xE3E4, 0xE3E5 } } },
    { { { 0xE3E6, 0xE3E7 }, { 0xE3E8, 0xE3E9 }, { 0xE3EA, 0xE3EB } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF386, 0xF387 }, { 0xF388, 0xF389 } } },
};

const struct FieldPlotRenderData gFieldPlotPineappleRenderVariants[] = {
    { { { 0xF3FF, 0xF3FF }, { 0xC3CB, 0xC3CC }, { 0xC3CD, 0xC3CE } } },
    { { { 0xF3FF, 0xC3CF }, { 0xC3D0, 0xC3D1 }, { 0xC3D2, 0xC3D3 } } },
    { { { 0xC3D4, 0xC3D5 }, { 0xC3D6, 0xC3D7 }, { 0xC3D8, 0xC3D9 } } },
    { { { 0xC3DA, 0xC3DB }, { 0xC3DC, 0xC3DD }, { 0xC3DE, 0xC3DF } } },
    { { { 0xF380, 0xF381 }, { 0xF382, 0xF383 }, { 0xF384, 0xF385 } } },
};

const struct FieldPlotRenderData gFieldPlotPinkCatRenderVariants[] = {
    { { { 0xF3FF, 0xF3FF }, { 0xD3EC, 0xD3ED }, { 0xD3EE, 0xD3EF } } },
    { { { 0xF3FF, 0xF3FF }, { 0xD3F0, 0xD3F1 }, { 0xD3F2, 0xD3F3 } } },
    { { { 0xD3F4, 0xD3F5 }, { 0xD3F6, 0xD3F7 }, { 0xD3F8, 0xD3F9 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF38A, 0xF38B }, { 0xF38C, 0xF38D } } },
};

const struct FieldPlotRenderData gFieldPlotPotatoRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xC37B, 0xC37C }, { 0xC37D, 0xC37E } } },
    { { { 0xC37F, 0xC380 }, { 0xC381, 0xC382 }, { 0xC383, 0xC384 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF377, 0xF378 }, { 0xF379, 0xF37A } } },
};

const struct FieldPlotRenderData gFieldPlotPumpkinRenderVariants[] = {
    { { { 0xF3FF, 0xD3BA }, { 0xD3BB, 0xD3BC }, { 0xD3BD, 0xD3BE } } },
    { { { 0xD3BF, 0xD3C0 }, { 0xD3C1, 0xD3C2 }, { 0xD3C3, 0xD3C4 } } },
    { { { 0xD3C5, 0xD3C6 }, { 0xD3C7, 0xD3C8 }, { 0xD3C9, 0xD3CA } } },
    { { { 0xF3FF, 0xF37B }, { 0xF37C, 0xF37D }, { 0xF37E, 0xF37F } } },
};

const struct FieldPlotRenderData gFieldPlotSpinachRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xE3C3, 0xE3C4 }, { 0xE3C5, 0xE3C6 } } },
    { { { 0xE3C7, 0xE3C8 }, { 0xE3C9, 0xE3CA }, { 0xE3CB, 0xE3CC } } },
};

const u8 gFarmSpringFieldDetailTiles[] = INCBIN_U8("graphics/maps/farm/spring_field_detail_tiles.4bpp");

const u16 gFarmSpringPalette[] = INCBIN_U16("graphics/maps/farm/spring_palette.gbapal");

const struct FieldPlotRenderData gFieldPlotStrawberryRenderVariants[] = {
    { { { 0xE3FF, 0xE3FF }, { 0xE392, 0xE393 }, { 0xE394, 0xE395 } } },
    { { { 0xE3FF, 0xE3FF }, { 0xE396, 0xE397 }, { 0xE398, 0xE399 } } },
    { { { 0xE3FF, 0xE3FF }, { 0xE39A, 0xE39B }, { 0xE39C, 0xE39D } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF37F, 0xF380 }, { 0xF381, 0xF382 } } },
};

const u8 gFarmSummerFieldDetailTiles[] = INCBIN_U8("graphics/maps/farm/summer_field_detail_tiles.4bpp");

const u16 gFarmSummerPalette[] = INCBIN_U16("graphics/maps/farm/summer_palette.gbapal");

const struct FieldPlotRenderData gFieldPlotSweetPotatoRenderVariants[] = {
    { { { 0xD39E, 0xC3FF }, { 0xD39F, 0xD3A0 }, { 0xD3A1, 0xD3A2 } } },
    { { { 0xD3A3, 0xD3A4 }, { 0xD3A5, 0xD3A6 }, { 0xD3A7, 0xD3A8 } } },
};

const struct FieldPlotRenderData gFieldPlotTomatoRenderVariants[] = {
    { { { 0xF3FF, 0xF3FF }, { 0xE38F, 0xE390 }, { 0xE391, 0xE392 } } },
    { { { 0xE393, 0xE394 }, { 0xE395, 0xE396 }, { 0xE397, 0xE398 } } },
    { { { 0xE399, 0xE39A }, { 0xE39B, 0xE39C }, { 0xE39D, 0xE39E } } },
    { { { 0xE39F, 0xE3A0 }, { 0xE3A1, 0xE3A2 }, { 0xE3A3, 0xE3A4 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF371, 0xF372 }, { 0xF373, 0xF374 } } },
};

const struct FieldPlotRenderData gFieldPlotToyFlowerRenderVariants[] = {
    { { { 0xD3FF, 0xD3FF }, { 0xD3B8, 0xD3B9 }, { 0xD3FF, 0xD3BA } } },
    { { { 0xD3FF, 0xD3FF }, { 0xD3BB, 0xD3BC }, { 0xD3FF, 0xD3BD } } },
    { { { 0xD3BE, 0xD3FF }, { 0xD3BF, 0xD3C0 }, { 0xD3FF, 0xD3C1 } } },
    { { { 0xD3C2, 0xD3FF }, { 0xD3C3, 0xD3C4 }, { 0xD3FF, 0xD3C5 } } },
    { { { 0xF3FF, 0xF3FF }, { 0xF38B, 0xF38C }, { 0xF38D, 0xF38E } } },
};

const struct FieldPlotRenderData gFieldPlotTurnipRenderVariants[] = {
    { { { 0xC3FF, 0xC3FF }, { 0xC371, 0xC372 }, { 0xC373, 0xC374 } } },
    { { { 0xC375, 0xC376 }, { 0xC377, 0xC378 }, { 0xC379, 0xC37A } } },
    { { { 0xF371, 0xF372 }, { 0xF373, 0xF374 }, { 0xF375, 0xF376 } } },
};

const u8 gMapZackHouseTilemapLayer0Lz[] = INCBIN_U8("data/maps/zack_house/layouts/normal/layer_0.map.lz");

const u8 gMapZackHouseTilemapLayer1Lz[] = INCBIN_U8("data/maps/zack_house/layouts/normal/layer_1.map.lz");

const u8 gMapZackHouseTilemapLayer2Lz[] = INCBIN_U8("data/maps/zack_house/layouts/normal/layer_2.map.lz");

const u8 gMapFarmAndTutorialTilesLz[] = INCBIN_U8("graphics/maps/farm/farm_and_tutorial_tiles.4bpp.lz");

const u8 gMapFarmDayAndTutorialPaletteLz[] = INCBIN_U8("graphics/maps/farm/farm_day_and_tutorial_palette.gbapal.lz");

const u8 gMapFarmTilemapLayer0Lz[] = INCBIN_U8("data/maps/farm/layouts/normal/layer_0.map.lz");

const u8 gMapFarmTilemapLayer1Lz[] = INCBIN_U8("data/maps/farm/layouts/normal/layer_1.map.lz");

const u8 gMapFarmTilemapLayer2Lz[] = INCBIN_U8("data/maps/farm/layouts/normal/layer_2.map.lz");

const u8 gMapFarmNightPaletteLz[] = INCBIN_U8("graphics/maps/farm/farm_night_palette.gbapal.lz");

const u8 gMapFarmWinterTilesLz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_tiles.4bpp.lz");

const u8 gMapFarmWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_day_palette.gbapal.lz");

const u8 gMapFarmWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/farm/layouts/winter/layer_0.map.lz");

const u8 gMapFarmWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/farm/layouts/winter/layer_1.map.lz");

const u8 gMapFarmWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/farm/layouts/winter/layer_2.map.lz");

const u8 gMapFarmWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/farm_winter/farm_winter_night_palette.gbapal.lz");

const u8 gMapBehindChurchAndForestTilesLz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_and_forest_tiles.4bpp.lz");

const u8 gMapBehindChurchAndForestDayPaletteLz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_and_forest_day_palette.gbapal.lz");

const u8 gMapForestTilemapLayer0Lz[] = INCBIN_U8("data/maps/forest/layouts/normal/layer_0.map.lz");

const u8 gMapForestTilemapLayer1Lz[] = INCBIN_U8("data/maps/forest/layouts/normal/layer_1.map.lz");

const u8 gMapForestTilemapLayer2Lz[] = INCBIN_U8("data/maps/forest/layouts/normal/layer_2.map.lz");

const u8 gMapBehindChurchAndForestNightPaletteLz[] = INCBIN_U8("graphics/maps/behind_church/behind_church_and_forest_night_palette.gbapal.lz");

const u8 gMapBehindChurchAndForestWinterTilesLz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz");

const u8 gMapBehindChurchAndForestWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz");

const u8 gMapForestWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/forest/layouts/winter/layer_0.map.lz");

const u8 gMapForestWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/forest/layouts/winter/layer_1.map.lz");

const u8 gMapForestWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/forest/layouts/winter/layer_2.map.lz");

const u8 gMapBehindChurchAndForestWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz");

const u8 gMapEllenHouseTilemapLayer0Lz[] = INCBIN_U8("data/maps/ellen_house/layouts/normal/layer_0.map.lz");

const u8 gMapEllenHouseTilemapLayer1Lz[] = INCBIN_U8("data/maps/ellen_house/layouts/normal/layer_1.map.lz");

const u8 gMapEllenHouseTilemapLayer2Lz[] = INCBIN_U8("data/maps/ellen_house/layouts/normal/layer_2.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer0Lz[] = INCBIN_U8("data/maps/supermarket_back_room/layouts/normal/layer_0.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer1Lz[] = INCBIN_U8("data/maps/supermarket_back_room/layouts/normal/layer_1.map.lz");

const u8 gMapSupermarketBackRoomTilemapLayer2Lz[] = INCBIN_U8("data/maps/supermarket_back_room/layouts/normal/layer_2.map.lz");

const u8 gMapSupermarketTilesLz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_tiles.4bpp.lz");

const u8 gMapSupermarketPaletteLz[] = INCBIN_U8("graphics/maps/supermarket/supermarket_palette.gbapal.lz");

const u8 gMapSupermarketTilemapLayer0Lz[] = INCBIN_U8("data/maps/supermarket/layouts/normal/layer_0.map.lz");

const u8 gMapSupermarketTilemapLayer1Lz[] = INCBIN_U8("data/maps/supermarket/layouts/normal/layer_1.map.lz");

const u8 gMapSupermarketTilemapLayer2Lz[] = INCBIN_U8("data/maps/supermarket/layouts/normal/layer_2.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer0Lz[] = INCBIN_U8("data/maps/chicken_coop/layouts/upgrade_1/layer_0.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer1Lz[] = INCBIN_U8("data/maps/chicken_coop/layouts/upgrade_1/layer_1.map.lz");

const u8 gMapChickenCoopUpgrade1TilemapLayer2Lz[] = INCBIN_U8("data/maps/chicken_coop/layouts/upgrade_1/layer_2.map.lz");

const u8 gMapChickenCoopTilemapLayer0Lz[] = INCBIN_U8("data/maps/chicken_coop/layouts/normal/layer_0.map.lz");

const u8 gMapChickenCoopTilemapLayer1Lz[] = INCBIN_U8("data/maps/chicken_coop/layouts/normal/layer_1.map.lz");

const u8 gMapChickenCoopTilemapLayer2Lz[] = INCBIN_U8("data/maps/chicken_coop/layouts/normal/layer_2.map.lz");

const u8 gMapMountainCottageTilemapLayer0Lz[] = INCBIN_U8("data/maps/mountain_cottage/layouts/normal/layer_0.map.lz");

const u8 gMapMountainCottageTilemapLayer1Lz[] = INCBIN_U8("data/maps/mountain_cottage/layouts/normal/layer_1.map.lz");

const u8 gMapMountainCottageTilemapLayer2Lz[] = INCBIN_U8("data/maps/mountain_cottage/layouts/normal/layer_2.map.lz");

const u8 gMapMineralClinic1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/mineral_clinic_1f/layouts/normal/layer_0.map.lz");

const u8 gMapMineralClinic1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/mineral_clinic_1f/layouts/normal/layer_1.map.lz");

const u8 gMapMineralClinic1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/mineral_clinic_1f/layouts/normal/layer_2.map.lz");

const u8 gMapMineralClinic2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/mineral_clinic_2f/layouts/normal/layer_0.map.lz");

const u8 gMapMineralClinic2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/mineral_clinic_2f/layouts/normal/layer_1.map.lz");

const u8 gMapMineralClinic2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/mineral_clinic_2f/layouts/normal/layer_2.map.lz");

const u8 gMapClinicAndChurchTilesLz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz");

const u8 gMapClinicAndChurchPaletteLz[] = INCBIN_U8("graphics/maps/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz");

const u8 gMapInn1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/inn_1f/layouts/normal/layer_0.map.lz");

const u8 gMapInn1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/inn_1f/layouts/normal/layer_1.map.lz");

const u8 gMapInn1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/inn_1f/layouts/normal/layer_2.map.lz");

const u8 gMapInnBackRoomTilemapLayer0Lz[] = INCBIN_U8("data/maps/inn_back_room/layouts/normal/layer_0.map.lz");

const u8 gMapInnBackRoomTilemapLayer1Lz[] = INCBIN_U8("data/maps/inn_back_room/layouts/normal/layer_1.map.lz");

const u8 gMapInnBackRoomTilemapLayer2Lz[] = INCBIN_U8("data/maps/inn_back_room/layouts/normal/layer_2.map.lz");

const u8 gMapInn2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/inn_2f/layouts/normal/layer_0.map.lz");

const u8 gMapInn2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/inn_2f/layouts/normal/layer_1.map.lz");

const u8 gMapInn2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/inn_2f/layouts/normal/layer_2.map.lz");

const u8 gMapInnTilesLz[] = INCBIN_U8("graphics/maps/inn_1f/inn_tiles.4bpp.lz");

const u8 gMapInnPaletteLz[] = INCBIN_U8("graphics/maps/inn_1f/inn_palette.gbapal.lz");

const u8 gMapMayorAndEllenHousesTilesLz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz");

const u8 gMapMayorAndEllenHousesPaletteLz[] = INCBIN_U8("graphics/maps/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz");

const u8 gMapBasilHouse1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/basil_house_1f/layouts/normal/layer_0.map.lz");

const u8 gMapBasilHouse1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/basil_house_1f/layouts/normal/layer_1.map.lz");

const u8 gMapBasilHouse1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/basil_house_1f/layouts/normal/layer_2.map.lz");

const u8 gMapBasilHouse2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/basil_house_2f/layouts/normal/layer_0.map.lz");

const u8 gMapBasilHouse2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/basil_house_2f/layouts/normal/layer_1.map.lz");

const u8 gMapBasilHouse2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/basil_house_2f/layouts/normal/layer_2.map.lz");

const u8 gMapLibrary1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/library_1f/layouts/normal/layer_0.map.lz");

const u8 gMapLibrary1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/library_1f/layouts/normal/layer_1.map.lz");

const u8 gMapLibrary1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/library_1f/layouts/normal/layer_2.map.lz");

const u8 gMapLibrary2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/library_2f/layouts/normal/layer_0.map.lz");

const u8 gMapLibrary2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/library_2f/layouts/normal/layer_1.map.lz");

const u8 gMapLibrary2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/library_2f/layouts/normal/layer_2.map.lz");

const u8 gMapLibraryAndBasilHouseTilesLz[] = INCBIN_U8("graphics/maps/library_1f/library_and_basil_house_tiles.4bpp.lz");

const u8 gMapLibraryAndBasilHousePaletteLz[] = INCBIN_U8("graphics/maps/library_1f/library_and_basil_house_palette.gbapal.lz");

const u8 gMapHarvestSpritesHutTilesLz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz");

const u8 gMapHarvestSpritesHutPaletteLz[] = INCBIN_U8("graphics/maps/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz");

const u8 gMapHarvestSpritesHutTilemapLayer0Lz[] = INCBIN_U8("data/maps/harvest_sprites_hut/layouts/normal/layer_0.map.lz");

const u8 gMapHarvestSpritesHutTilemapLayer1Lz[] = INCBIN_U8("data/maps/harvest_sprites_hut/layouts/normal/layer_1.map.lz");

const u8 gMapHarvestSpritesHutTilemapLayer2Lz[] = INCBIN_U8("data/maps/harvest_sprites_hut/layouts/normal/layer_2.map.lz");

const u8 gMapMayorHouseTilemapLayer0Lz[] = INCBIN_U8("data/maps/mayor_house/layouts/normal/layer_0.map.lz");

const u8 gMapMayorHouseTilemapLayer1Lz[] = INCBIN_U8("data/maps/mayor_house/layouts/normal/layer_1.map.lz");

const u8 gMapMayorHouseTilemapLayer2Lz[] = INCBIN_U8("data/maps/mayor_house/layouts/normal/layer_2.map.lz");

const u8 gMapFarmhouseTilesLz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_tiles.4bpp.lz");

const u8 gMapFarmhousePaletteLz[] = INCBIN_U8("graphics/maps/farmhouse/farmhouse_palette.gbapal.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer0Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/upgrade_2/layer_0.map.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer1Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/upgrade_2/layer_1.map.lz");

const u8 gMapFarmhouseUpgrade2TilemapLayer2Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/upgrade_2/layer_2.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer0Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/upgrade_1/layer_0.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer1Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/upgrade_1/layer_1.map.lz");

const u8 gMapFarmhouseUpgrade1TilemapLayer2Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/upgrade_1/layer_2.map.lz");

const u8 gMapFarmhouseTilemapLayer0Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/normal/layer_0.map.lz");

const u8 gMapFarmhouseTilemapLayer1Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/normal/layer_1.map.lz");

const u8 gMapFarmhouseTilemapLayer2Lz[] = INCBIN_U8("data/maps/farmhouse/layouts/normal/layer_2.map.lz");

const u8 gMapBehindChurchTilemapLayer0Lz[] = INCBIN_U8("data/maps/behind_church/layouts/normal/layer_0.map.lz");

const u8 gMapBehindChurchTilemapLayer1Lz[] = INCBIN_U8("data/maps/behind_church/layouts/normal/layer_1.map.lz");

const u8 gMapBehindChurchTilemapLayer2Lz[] = INCBIN_U8("data/maps/behind_church/layouts/normal/layer_2.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/behind_church/layouts/winter/layer_0.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/behind_church/layouts/winter/layer_1.map.lz");

const u8 gMapBehindChurchWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/behind_church/layouts/winter/layer_2.map.lz");

const u8 gMapNorthSideTownTilesLz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_tiles.4bpp.lz");

const u8 gMapNorthSideTownDayPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_day_palette.gbapal.lz");

const u8 gMapNorthSideTownTilemapLayer0Lz[] = INCBIN_U8("data/maps/north_side_town/layouts/normal/layer_0.map.lz");

const u8 gMapNorthSideTownTilemapLayer1Lz[] = INCBIN_U8("data/maps/north_side_town/layouts/normal/layer_1.map.lz");

const u8 gMapNorthSideTownTilemapLayer2Lz[] = INCBIN_U8("data/maps/north_side_town/layouts/normal/layer_2.map.lz");

const u8 gMapNorthSideTownNightPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town/north_side_town_night_palette.gbapal.lz");

const u8 gMapNorthSideTownWinterTilesLz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz");

const u8 gMapNorthSideTownWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz");

const u8 gMapNorthSideTownWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/north_side_town/layouts/winter/layer_0.map.lz");

const u8 gMapNorthSideTownWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/north_side_town/layouts/winter/layer_1.map.lz");

const u8 gMapNorthSideTownWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/north_side_town/layouts/winter/layer_2.map.lz");

const u8 gMapNorthSideTownWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz");

const u8 gFarmNonWinterFieldBaseTiles[] = INCBIN_U8("graphics/maps/farm/non_winter_field_base_tiles.4bpp");

const u16 gFarmDayPalette[] = INCBIN_U16("graphics/maps/farm/day_palette.gbapal");

const struct FieldPlotRenderData gFieldPlotLargeStoneBottomLeftRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA30A, 0xA30B }, { 0xA30E, 0xA30F } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA30A, 0xA30B }, { 0xA30E, 0xA30F } } },
};

const struct FieldPlotRenderData gFieldPlotLargeStoneTopLeftRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA302, 0xA303 }, { 0xA306, 0xA307 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA302, 0xA303 }, { 0xA306, 0xA307 } } },
};

const struct FieldPlotRenderData gFieldPlotLargeStoneBottomRightRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA30C, 0xA30D }, { 0xA310, 0xA311 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA30C, 0xA30D }, { 0xA310, 0xA311 } } },
};

const struct FieldPlotRenderData gFieldPlotLargeStoneTopRightRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA304, 0xA305 }, { 0xA308, 0xA309 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA304, 0xA305 }, { 0xA308, 0xA309 } } },
};

const struct FieldPlotRenderData gFieldPlotBranchRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA331, 0xA332 }, { 0xA333, 0xA334 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA331, 0xA332 }, { 0xA333, 0xA334 } } },
};

const struct FieldPlotRenderData gFieldPlotDecayedLumberRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA329, 0xA32A }, { 0xA32B, 0xA32C } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA329, 0xA32A }, { 0xA32B, 0xA32C } } },
};

const struct FieldPlotRenderData gFieldPlotEmptyOverlayTiles = {
    { { 0x93FF, 0x93FF }, { 0x93FF, 0x93FF }, { 0x93FF, 0x93FF } },
};

const struct FieldPlotRenderData gFieldPlotGoldenLumberRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA32D, 0xA32E }, { 0xA32F, 0xA330 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA32D, 0xA32E }, { 0xA32F, 0xA330 } } },
};

const struct FieldPlotRenderData gFieldPlotPastureGrassRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xB365, 0xB366 }, { 0xB36B, 0xB36C } } },
    { { { 0x93FF, 0x93FF }, { 0xB367, 0xB368 }, { 0xB36B, 0xB36C } } },
    { { { 0x93FF, 0x93FF }, { 0xB365, 0xB366 }, { 0xB369, 0xB36A } } },
    { { { 0x93FF, 0x93FF }, { 0xB367, 0xB368 }, { 0xB369, 0xB36A } } },
    { { { 0x93FF, 0x93FF }, { 0xB35D, 0xB35E }, { 0xB363, 0xB364 } } },
    { { { 0x93FF, 0x93FF }, { 0xB35F, 0xB360 }, { 0xB363, 0xB364 } } },
    { { { 0x93FF, 0x93FF }, { 0xB35D, 0xB35E }, { 0xB361, 0xB362 } } },
    { { { 0x93FF, 0x93FF }, { 0xB35F, 0xB360 }, { 0xB361, 0xB362 } } },
    { { { 0x93FF, 0x93FF }, { 0xB355, 0xB356 }, { 0xB35B, 0xB35C } } },
    { { { 0x93FF, 0x93FF }, { 0xB357, 0xB358 }, { 0xB35B, 0xB35C } } },
    { { { 0x93FF, 0x93FF }, { 0xB355, 0xB356 }, { 0xB359, 0xB35A } } },
    { { { 0x93FF, 0x93FF }, { 0xB357, 0xB358 }, { 0xB359, 0xB35A } } },
    { { { 0x93FF, 0x93FF }, { 0xB36D, 0xB36E }, { 0xB36F, 0xB370 } } },
};

const u16 gFieldPlotUntilledGroundTiles[4] = {
    0x92FE, 0x92FF, 0x9300, 0x9301,
};

const u16 gFieldPlotTilledGroundTiles[4] = {
    0x9349, 0x934A, 0x934B, 0x934C,
};

const u16 gFieldPlotWateredGroundTiles[4] = {
    0x934D, 0x934E, 0x934F, 0x9350,
};

const struct FieldPlotRenderData gFieldPlotLumberRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA325, 0xA326 }, { 0xA327, 0xA328 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA325, 0xA326 }, { 0xA327, 0xA328 } } },
};

const u16 gFarmNightPalette[] = INCBIN_U16("graphics/maps/farm/night_palette.gbapal");

const struct FieldPlotRenderData gFieldPlotHugeStoneBottomLeftRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA319, 0xA31A }, { 0xA31D, 0xA31E } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA319, 0xA31A }, { 0xA31D, 0xA31E } } },
};

const struct FieldPlotRenderData gFieldPlotHugeStoneTopLeftRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA312, 0xA313 }, { 0xA315, 0xA316 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA312, 0xA313 }, { 0xA315, 0xA316 } } },
};

const struct FieldPlotRenderData gFieldPlotHugeStoneBottomRightRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA31B, 0xA31C }, { 0xA31F, 0xA320 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA31B, 0xA31C }, { 0xA31F, 0xA320 } } },
};

const struct FieldPlotRenderData gFieldPlotHugeStoneTopRightRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA314, 0x93FF }, { 0xA317, 0xA318 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA314, 0xA3FF }, { 0xA317, 0xA318 } } },
};

const struct FieldPlotRenderData gFieldPlotSeededOverlayTiles = {
    { { 0x93FF, 0x93FF }, { 0x9351, 0x9352 }, { 0x9353, 0x9354 } },
};

const struct FieldPlotRenderData gFieldPlotStoneRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA321, 0xA322 }, { 0xA323, 0xA324 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA321, 0xA322 }, { 0xA323, 0xA324 } } },
};

const struct FieldPlotRenderData gFieldPlotStumpBottomLeftRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA33D, 0xA33E }, { 0xA341, 0xA342 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA33D, 0xA33E }, { 0xA341, 0xA342 } } },
};

const struct FieldPlotRenderData gFieldPlotStumpTopLeftRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA335, 0xA336 }, { 0xA339, 0xA33A } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA335, 0xA336 }, { 0xA339, 0xA33A } } },
};

const struct FieldPlotRenderData gFieldPlotStumpBottomRightRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA33F, 0xA340 }, { 0xA343, 0xA344 } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA33F, 0xA340 }, { 0xA343, 0xA344 } } },
};

const struct FieldPlotRenderData gFieldPlotStumpTopRightRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xA337, 0xA338 }, { 0xA33B, 0xA33C } } },
    { { { 0xA3FF, 0xA3FF }, { 0xA337, 0xA338 }, { 0xA33B, 0xA33C } } },
};

const struct FieldPlotRenderData gFieldPlotWeedRenderVariants[] = {
    { { { 0x93FF, 0x93FF }, { 0xB345, 0xB346 }, { 0xB347, 0xB348 } } },
};

const u8 gFarmWinterFieldBaseTiles[] = INCBIN_U8("graphics/maps/farm/winter_field_base_tiles.4bpp");

const u16 gFarmWinterPalette[] = INCBIN_U16("graphics/maps/farm_winter/weather_palette.gbapal");

#if defined(ROM_REGION_US)
#include "graphics/maps/opening.inc"
#endif

const u8 gMapAjaWinery1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/aja_winery_1f/layouts/normal/layer_0.map.lz");

const u8 gMapAjaWinery1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/aja_winery_1f/layouts/normal/layer_1.map.lz");

const u8 gMapAjaWinery1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/aja_winery_1f/layouts/normal/layer_2.map.lz");

const u8 gMapAjaWinery2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/aja_winery_2f/layouts/normal/layer_0.map.lz");

const u8 gMapAjaWinery2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/aja_winery_2f/layouts/normal/layer_1.map.lz");

const u8 gMapAjaWinery2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/aja_winery_2f/layouts/normal/layer_2.map.lz");

const u8 gMapAjaWineryTilesLz[] = INCBIN_U8("graphics/maps/aja_winery_1f/aja_winery_tiles.4bpp.lz");

const u8 gMapAjaWineryPaletteLz[] = INCBIN_U8("graphics/maps/aja_winery_1f/aja_winery_palette.gbapal.lz");

const u8 gMapMineFloorsTilesLz[] = INCBIN_U8("graphics/maps/mine_starting_floor/mine_floors_tiles.4bpp.lz");

const u8 gMapMineFloorsPaletteLz[] = INCBIN_U8("graphics/maps/mine_starting_floor/mine_floors_palette.gbapal.lz");

const u8 gMapMineStartingFloorTilemapLayer0Lz[] = INCBIN_U8("data/maps/mine/layouts/starting_floor/layer_0.map.lz");

const u8 gMapMineStartingFloorTilemapLayer1Lz[] = INCBIN_U8("data/maps/mine/layouts/starting_floor/layer_1.map.lz");

const u8 gMapMineStartingFloorTilemapLayer2Lz[] = INCBIN_U8("data/maps/mine/layouts/starting_floor/layer_2.map.lz");

const u8 gMapMineFloorMultipleOfFiveTilemapLayer0Lz[] = INCBIN_U8("data/maps/mine/layouts/floor_multiple_of_five/layer_0.map.lz");

const u8 gMapMineFloorMultipleOfFiveTilemapLayer1Lz[] = INCBIN_U8("data/maps/mine/layouts/floor_multiple_of_five/layer_1.map.lz");

const u8 gMapMineFloorMultipleOfFiveTilemapLayer2Lz[] = INCBIN_U8("data/maps/mine/layouts/floor_multiple_of_five/layer_2.map.lz");

const u8 gMapMineFloorMultipleOfThreeTilemapLayer0Lz[] = INCBIN_U8("data/maps/mine/layouts/floor_multiple_of_three/layer_0.map.lz");

const u8 gMapMineFloorMultipleOfThreeTilemapLayer1Lz[] = INCBIN_U8("data/maps/mine/layouts/floor_multiple_of_three/layer_1.map.lz");

const u8 gMapMineFloorMultipleOfThreeTilemapLayer2Lz[] = INCBIN_U8("data/maps/mine/layouts/floor_multiple_of_three/layer_2.map.lz");

const u8 gMapMineStandardFloorTilemapLayer0Lz[] = INCBIN_U8("data/maps/mine/layouts/standard_floor/layer_0.map.lz");

const u8 gMapMineStandardFloorTilemapLayer1Lz[] = INCBIN_U8("data/maps/mine/layouts/standard_floor/layer_1.map.lz");

const u8 gMapMineStandardFloorTilemapLayer2Lz[] = INCBIN_U8("data/maps/mine/layouts/standard_floor/layer_2.map.lz");

const u8 gMapLakeMineEntranceTilemapLayer0Lz[] = INCBIN_U8("data/maps/lake_mine_entrance/layouts/normal/layer_0.map.lz");

const u8 gMapLakeMineEntranceTilemapLayer1Lz[] = INCBIN_U8("data/maps/lake_mine_entrance/layouts/normal/layer_1.map.lz");

const u8 gMapLakeMineEntranceTilemapLayer2Lz[] = INCBIN_U8("data/maps/lake_mine_entrance/layouts/normal/layer_2.map.lz");

const u16 gMineFloorSoilTilemap[] = {
    0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF, 0x03FF,
};

const u16 gMineFloorDugSoilTilemap[] = {
    0x03FF, 0x03FF, 0x60AA, 0x60AB, 0x60AC, 0x60AD,
};

const u16 gMineFloorDownLadderTilemap[] = {
    0x03FF, 0x03FF, 0x20B4, 0x20B5, 0x20B6, 0x20B7,
};

const u16 gMineFloorUpLadderTilemap[] = {
    0x03FF, 0x03FF, 0x20B0, 0x20B1, 0x20B2, 0x20B3,
};

const u16 gMineFloorRockTilemap[] = {
    0x03FF, 0x03FF, 0x70B8, 0x70B9, 0x70BA, 0x70BB,
};

const u8 gMapLakeMineUndergroundLakeTilemapLayer0Lz[] = INCBIN_U8("data/maps/mine/layouts/underground_lake/layer_0.map.lz");

const u8 gMapLakeMineUndergroundLakeTilemapLayer1Lz[] = INCBIN_U8("data/maps/mine/layouts/underground_lake/layer_1.map.lz");

const u8 gMapLakeMineUndergroundLakeTilemapLayer2Lz[] = INCBIN_U8("data/maps/mine/layouts/underground_lake/layer_2.map.lz");

const u16 gMothersHillMiddleHugeStoneTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/normal/huge_stone_tilemap.map");

const u16 gMothersHillMiddleBranchesTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/normal/branches_tilemap.map");

const u16 gMountainCottageExteriorTilemapLayer0[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior_layer_0.map");

const u16 gMountainCottageExteriorTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior_layer_1.map");

const u16 gMountainCottageExteriorTilemapLayer2[] ALIGN(4) = INCBIN_U16("data/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior_layer_2.map");

const struct gMothersHillHotSpringAnimationFramesRecord gMothersHillHotSpringAnimationFrames ALIGN(4) = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mothers_hill_middle/hot_spring_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMothersHillHotSpringAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mothers_hill_middle/hot_spring_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MOTHERS_HILL_HOT_SPRING_ANIMATION_FRAME_FILES),
};

const u16 gMapHotSpringEntranceDoorClosedTilemap[] = INCBIN_U16(DOOR_HOT_SPRING_ENTRANCE_CLOSED_MAP);

const u16 gMapHotSpringEntranceDoorOpenTilemap[] = INCBIN_U16(DOOR_HOT_SPRING_ENTRANCE_OPEN_MAP);

const u16 gMothersHillMiddleLargeStoneTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/normal/large_stone_tilemap.map");

const struct gMothersHillWaterSurfaceAnimationFramesRecord gMothersHillWaterSurfaceAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mothers_hill_middle/water_surface_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMothersHillWaterSurfaceAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mothers_hill_middle/water_surface_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MOTHERS_HILL_WATER_SURFACE_ANIMATION_FRAME_FILES),
};

const struct gMothersHillWaterfallAnimationFramesRecord gMothersHillWaterfallAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mothers_hill_middle/waterfall_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMothersHillWaterfallAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mothers_hill_middle/waterfall_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MOTHERS_HILL_WATERFALL_ANIMATION_FRAME_FILES),
};

const u16 gMothersHillMiddleStumpTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/normal/stump_tilemap.map");

const u16 gMothersHillMiddleWinterHugeStoneTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/winter/huge_stone_tilemap.map");

const u16 gMothersHillMiddleWinterBranchesTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/winter/branches_tilemap.map");

const u16 gMountainCottageExteriorWinterTilemapLayer0[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior_winter_layer_0.map");

const u16 gMountainCottageExteriorWinterTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior_winter_layer_1.map");

const u16 gMountainCottageExteriorWinterTilemapLayer2[] ALIGN(4) = INCBIN_U16("data/maps/mothers_hill_middle/scenes/cottage/mountain_cottage_exterior_winter_layer_2.map");

const struct gMothersHillHotSpringWinterAnimationFramesRecord gMothersHillHotSpringWinterAnimationFrames ALIGN(4) = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMothersHillHotSpringWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mothers_hill_middle_winter/hot_spring_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MOTHERS_HILL_HOT_SPRING_WINTER_ANIMATION_FRAME_FILES),
};

const u16 gMapHotSpringEntranceDoorWinterClosedTilemap[] = INCBIN_U16(DOOR_HOT_SPRING_ENTRANCE_WINTER_CLOSED_MAP);

const u16 gMapHotSpringEntranceDoorWinterOpenTilemap[] = INCBIN_U16(DOOR_HOT_SPRING_ENTRANCE_WINTER_OPEN_MAP);

const u16 gMothersHillMiddleWinterLargeStoneTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/winter/large_stone_tilemap.map");

const struct gMothersHillWaterSurfaceWinterAnimationFramesRecord gMothersHillWaterSurfaceWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMothersHillWaterSurfaceWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mothers_hill_middle_winter/water_surface_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MOTHERS_HILL_WATER_SURFACE_WINTER_ANIMATION_FRAME_FILES),
};

const struct gMothersHillWaterfallWinterAnimationFramesRecord gMothersHillWaterfallWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMothersHillWaterfallWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mothers_hill_middle_winter/waterfall_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MOTHERS_HILL_WATERFALL_WINTER_ANIMATION_FRAME_FILES),
};

const u16 gMothersHillMiddleWinterStumpTilemap[] = INCBIN_U16("data/maps/mothers_hill_middle/scenes/winter/stump_tilemap.map");

const u16 gMineralBeachParasolsTilemapLayer0[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/parasols_layer_0.map");

const u16 gMineralBeachParasolsTilemapLayer1[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/parasols_layer_1.map");

const u16 gMineralBeachParasolsTilemapLayer2[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/parasols_layer_2.map");

const u16 gBeachCottageExteriorTilemapLayer0[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/beach_cottage_exterior_layer_0.map");

const u16 gBeachCottageExteriorTilemapLayer1[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/beach_cottage_exterior_layer_1.map");

const u16 gMineralBeachFrisbeeCounterTilemapLayer0[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/frisbee_counter_layer_0.map");

const u16 gMineralBeachFrisbeeCounterTilemapLayer1[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/frisbee_counter_layer_1.map");

const struct gMineralBeachSurfAnimationFramesRecord gMineralBeachSurfAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mineral_beach/surf_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMineralBeachSurfAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mineral_beach/surf_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MINERAL_BEACH_SURF_ANIMATION_FRAME_FILES),
};

const u16 gBeachCottageExteriorWinterTilemapLayer0[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/beach_cottage_exterior_winter_layer_0.map");

const u16 gBeachCottageExteriorWinterTilemapLayer1[] = INCBIN_U16("data/maps/mineral_beach/scenes/beach/beach_cottage_exterior_winter_layer_1.map");

const struct gMineralBeachSurfWinterAnimationFramesRecord gMineralBeachSurfWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/mineral_beach_winter/surf_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gMineralBeachSurfWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/mineral_beach_winter/surf_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(MINERAL_BEACH_SURF_WINTER_ANIMATION_FRAME_FILES),
};

const struct gIndoorShipmentBoxDepositFramesRecord gIndoorShipmentBoxDepositFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp") / 32,
        .frame_count = sizeof(gIndoorShipmentBoxDepositFrames.tiles) / INCBIN_SIZE("graphics/maps/farmhouse/indoor_shipment_box_deposit_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(INDOOR_SHIPMENT_BOX_DEPOSIT_FRAME_FILES),
};

const struct gChurchSideWallAnimationFramesRecord gChurchSideWallAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/church/church_side_wall_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gChurchSideWallAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/church/church_side_wall_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(CHURCH_SIDE_WALL_ANIMATION_FRAME_FILES),
};

const u16 gMapChurchConfessionalDoorClosedTilemap[] = INCBIN_U16(DOOR_CHURCH_CONFESSIONAL_CLOSED_MAP);

const u16 gMapChurchConfessionalDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CHURCH_CONFESSIONAL_OPEN_MAP);

const u16 gMapChurchBackDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CHURCH_BACK_CLOSED_MAP);

const u16 gMapChurchBackDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CHURCH_BACK_OPEN_MAP);

const struct gFarmDoghouseStyleFramesRecord gFarmDoghouseStyleFrames ALIGN(4) = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm/doghouse_style_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmDoghouseStyleFrames.tiles) / INCBIN_SIZE("graphics/maps/farm/doghouse_style_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_DOGHOUSE_STYLE_FRAME_FILES),
};

const u16 gCoopLevel1PatchTilemapLayer0[] = INCBIN_U16("data/maps/chicken_coop/scenes/upgrade_1/patch_tilemap_layer_0.map");

const u16 gCoopLevel1PatchTilemapLayer1[] = INCBIN_U16("data/maps/chicken_coop/scenes/upgrade_1/patch_tilemap_layer_1.map");

const u16 gCoopLevel1PatchTilemapLayer2[] = INCBIN_U16("data/maps/chicken_coop/scenes/upgrade_1/patch_tilemap_layer_2.map");

const u16 gCoopLevel0PatchTilemapLayer0[] = INCBIN_U16("data/maps/chicken_coop/scenes/normal/patch_tilemap_layer_0.map");

const u16 gCoopLevel0PatchTilemapLayer1[] = INCBIN_U16("data/maps/chicken_coop/scenes/normal/patch_tilemap_layer_1.map");

const u16 gCoopLevel0PatchTilemapLayer2[] = INCBIN_U16("data/maps/chicken_coop/scenes/normal/patch_tilemap_layer_2.map");

const u16 gFarmHouseLevel2PatchTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_2/patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel2PatchTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_2/patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel1PatchTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_1/patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel1PatchTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_1/patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel0PatchTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel0PatchTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/patch_tilemap_layer_1.map");

const struct gFarmMailboxStyleFramesRecord gFarmMailboxStyleFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm/mailbox_style_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmMailboxStyleFrames.tiles) / INCBIN_SIZE("graphics/maps/farm/mailbox_style_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_MAILBOX_STYLE_FRAME_FILES),
};

const struct gFarmRiverAnimationFramesRecord gFarmRiverAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm/river_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmRiverAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/farm/river_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_RIVER_ANIMATION_FRAME_FILES),
};

const u16 gBarnLevel1PatchTilemapLayer0[] = INCBIN_U16("data/maps/barn/scenes/upgrade_1/patch_tilemap_layer_0.map");

const u16 gBarnLevel1PatchTilemapLayer1[] = INCBIN_U16("data/maps/barn/scenes/upgrade_1/patch_tilemap_layer_1.map");

const u16 gBarnLevel0PatchTilemapLayer0[] = INCBIN_U16("data/maps/barn/scenes/normal/patch_tilemap_layer_0.map");

const u16 gBarnLevel0PatchTilemapLayer1[] = INCBIN_U16("data/maps/barn/scenes/normal/patch_tilemap_layer_1.map");

const struct gFarmShipmentBoxDepositFramesRecord gFarmShipmentBoxDepositFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm/shipment_box_deposit_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmShipmentBoxDepositFrames.tiles) / INCBIN_SIZE("graphics/maps/farm/shipment_box_deposit_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_SHIPMENT_BOX_DEPOSIT_FRAME_FILES),
};

const struct gFarmWestRiverbankAnimationFramesRecord gFarmWestRiverbankAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm/west_riverbank_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmWestRiverbankAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/farm/west_riverbank_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_WEST_RIVERBANK_ANIMATION_FRAME_FILES),
};

const struct gFarmHouseWindowStyleFramesRecord gFarmHouseWindowStyleFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm/house_window_style_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmHouseWindowStyleFrames.tiles) / INCBIN_SIZE("graphics/maps/farm/house_window_style_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_HOUSE_WINDOW_STYLE_FRAME_FILES),
};

const struct gFarmWinterDoghouseStyleFramesRecord gFarmWinterDoghouseStyleFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm_winter/doghouse_style_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmWinterDoghouseStyleFrames.tiles) / INCBIN_SIZE("graphics/maps/farm_winter/doghouse_style_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_WINTER_DOGHOUSE_STYLE_FRAME_FILES),
};

const u16 gCoopLevel1WinterPatchTilemapLayer0[] = INCBIN_U16("data/maps/chicken_coop/scenes/upgrade_1/winter_patch_tilemap_layer_0.map");

const u16 gCoopLevel1WinterPatchTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/upgrade_1/winter_patch_tilemap_layer_1.map");

const u16 gCoopLevel1WinterPatchTilemapLayer2[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/upgrade_1/winter_patch_tilemap_layer_2.map");

const u16 gCoopLevel0WinterPatchTilemapLayer0[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/normal/winter_patch_tilemap_layer_0.map");

const u16 gCoopLevel0WinterPatchTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/normal/winter_patch_tilemap_layer_1.map");

const u16 gCoopLevel0WinterPatchTilemapLayer2[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/normal/winter_patch_tilemap_layer_2.map");

const u16 gFarmHouseLevel2WinterPatchTilemapLayer0[] ALIGN(4) = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_2/winter_patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel2WinterPatchTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_2/winter_patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel1WinterPatchTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_1/winter_patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel1WinterPatchTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/upgrade_1/winter_patch_tilemap_layer_1.map");

const u16 gFarmHouseLevel0WinterPatchTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/winter_patch_tilemap_layer_0.map");

const u16 gFarmHouseLevel0WinterPatchTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/winter_patch_tilemap_layer_1.map");

const struct gFarmWinterMailboxStyleFramesRecord gFarmWinterMailboxStyleFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm_winter/mailbox_style_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmWinterMailboxStyleFrames.tiles) / INCBIN_SIZE("graphics/maps/farm_winter/mailbox_style_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_WINTER_MAILBOX_STYLE_FRAME_FILES),
};

const struct gFarmRiverWinterAnimationFramesRecord gFarmRiverWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm_winter/river_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmRiverWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/farm_winter/river_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_RIVER_WINTER_ANIMATION_FRAME_FILES),
};

const u16 gBarnLevel1WinterPatchTilemapLayer0[] = INCBIN_U16("data/maps/barn/scenes/upgrade_1/winter_patch_tilemap_layer_0.map");

const u16 gBarnLevel1WinterPatchTilemapLayer1[] = INCBIN_U16("data/maps/barn/scenes/upgrade_1/winter_patch_tilemap_layer_1.map");

const u16 gBarnLevel0WinterPatchTilemapLayer0[] = INCBIN_U16("data/maps/barn/scenes/normal/winter_patch_tilemap_layer_0.map");

const u16 gBarnLevel0WinterPatchTilemapLayer1[] = INCBIN_U16("data/maps/barn/scenes/normal/winter_patch_tilemap_layer_1.map");

const struct gFarmShipmentBoxDepositWinterFramesRecord gFarmShipmentBoxDepositWinterFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm_winter/shipment_box_deposit_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmShipmentBoxDepositWinterFrames.tiles) / INCBIN_SIZE("graphics/maps/farm_winter/shipment_box_deposit_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_SHIPMENT_BOX_DEPOSIT_WINTER_FRAME_FILES),
};

const struct gFarmWestRiverbankWinterAnimationFramesRecord gFarmWestRiverbankWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm_winter/west_riverbank_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmWestRiverbankWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/farm_winter/west_riverbank_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_WEST_RIVERBANK_WINTER_ANIMATION_FRAME_FILES),
};

const struct gFarmWinterHouseWindowStyleFramesRecord gFarmWinterHouseWindowStyleFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farm_winter/house_window_style_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmWinterHouseWindowStyleFrames.tiles) / INCBIN_SIZE("graphics/maps/farm_winter/house_window_style_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARM_WINTER_HOUSE_WINDOW_STYLE_FRAME_FILES),
};

const u16 gForestBranchesTilemap[] = INCBIN_U16("data/maps/forest/scenes/normal/branches_tilemap.map");

const u16 gForestSpringDayPalette[] = INCBIN_U16("graphics/maps/forest/spring_day_palette.gbapal");

const u16 gForestSpringNightPalette[] = INCBIN_U16("graphics/maps/forest/spring_night_palette.gbapal");

const u16 gForestFallDayPalette[] = INCBIN_U16("graphics/maps/forest/fall_day_palette.gbapal");

const u16 gForestFallNightPalette[] = INCBIN_U16("graphics/maps/forest/fall_night_palette.gbapal");

const u16 gForestStumpTilemap[] = INCBIN_U16("data/maps/forest/scenes/normal/stump_tilemap.map");

const u16 gForestWinterBranchesTilemap[] = INCBIN_U16("data/maps/forest/scenes/winter/branches_tilemap.map");

const u16 gForestWinterStumpTilemap[] = INCBIN_U16("data/maps/forest/scenes/winter/stump_tilemap.map");

const u16 gSupermarketBlueFeatherDisplayTilemapLayer1[] = INCBIN_U16("data/maps/supermarket/scenes/displays/blue_feather_display_layer_1.map");

const u16 gMapSupermarketBackRoomDoorClosedTilemap[] = INCBIN_U16(DOOR_SUPERMARKET_BACK_ROOM_CLOSED_MAP);

const u16 gMapSupermarketBackRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_SUPERMARKET_BACK_ROOM_OPEN_MAP);

const u16 gSupermarketEmptyItemDisplayTilemap[] ALIGN(4) = INCBIN_U16("data/maps/supermarket/scenes/displays/empty_item_display_layer_1.map");

const u16 gSupermarketRucksackDisplayTilemapLayer1[] = INCBIN_U16("data/maps/supermarket/scenes/displays/rucksack_display_layer_1.map");

const u16 gSupermarketFallDisplayTilemapLayer1[] = INCBIN_U16("data/maps/supermarket/scenes/displays/fall_display_layer_1.map");

const u16 gSupermarketSpringDisplayTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/supermarket/scenes/displays/spring_display_layer_1.map");

const u16 gSupermarketSummerDisplayTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/supermarket/scenes/displays/summer_display_layer_1.map");

const u16 gCoopIncubatorTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/normal/incubator_layer_1.map");

const u16 gCoopFeedTroughTilemapLayer1[] = INCBIN_U16("data/maps/chicken_coop/scenes/normal/feed_trough_layer_1.map");

const u16 gCoopMayonnaiseMakerTilemapLayer0[] = INCBIN_U16("data/maps/chicken_coop/scenes/mayonnaise_maker/mayonnaise_maker_layer_0.map");

const u16 gCoopMayonnaiseMakerTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/chicken_coop/scenes/mayonnaise_maker/mayonnaise_maker_layer_1.map");

const u16 gMapClinicDoctorRoomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CLINIC_DOCTOR_ROOM_CLOSED_MAP);

const u16 gMapClinicDoctorRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CLINIC_DOCTOR_ROOM_OPEN_MAP);

const u16 gMapClinicElliRoomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CLINIC_ELLI_ROOM_CLOSED_MAP);

const u16 gMapClinicElliRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_CLINIC_ELLI_ROOM_OPEN_MAP);

const u16 gMapInnBackRoomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_BACK_ROOM_CLOSED_MAP);

const u16 gMapInnBackRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_BACK_ROOM_OPEN_MAP);

const u16 gMapInnAnnRoomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_ANN_ROOM_CLOSED_MAP);

const u16 gMapInnAnnRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_ANN_ROOM_OPEN_MAP);

const u16 gMapInnDougRoomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_DOUG_ROOM_CLOSED_MAP);

const u16 gMapInnDougRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_DOUG_ROOM_OPEN_MAP);

const u16 gInn2FVanCounterTilemapLayer0[] ALIGN(4) = INCBIN_U16("data/maps/inn_2f/scenes/van_counter/van_counter_layer_0.map");

const u16 gInn2FVanCounterTilemapLayer1[] = INCBIN_U16("data/maps/inn_2f/scenes/van_counter/van_counter_layer_1.map");

const u16 gMapInn2FWestDoorClosedTilemap[] = INCBIN_U16(DOOR_INN_2F_WEST_CLOSED_MAP);

const u16 gMapInn2FWestDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_2F_WEST_OPEN_MAP);

const u16 gMapInn2FEastDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_2F_EAST_CLOSED_MAP);

const u16 gMapInn2FEastDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_INN_2F_EAST_OPEN_MAP);

const u16 gMapFarmhouseBathroomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_FARMHOUSE_BATHROOM_CLOSED_MAP);

const u16 gMapFarmhouseBathroomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_FARMHOUSE_BATHROOM_OPEN_MAP);

const u16 gFarmhouseLargeBedTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/farmhouse/scenes/furniture/large_bed_layer_1.map");

const u16 gFarmhouseClockTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/clock_layer_1.map");

const u16 gFarmhouseKitchenTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/kitchen_layer_0.map");

const u16 gFarmhouseKitchenTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/kitchen_layer_1.map");

const u16 gFarmhouseMirrorTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/mirror_layer_0.map");

const u16 gFarmhouseRecordPlayerAbsentTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/record_player_absent_layer_1.map");

const u16 gFarmhouseRecordPlayerAbsentTilemapLayer2[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/record_player_absent_layer_2.map");

const u16 gFarmhouseRecordPlayerEmptyTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/record_player_empty_layer_1.map");

const u16 gFarmhouseRecordPlayerEmptyTilemapLayer2[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/record_player_empty_layer_2.map");

const u16 gFarmhouseRecordPlayerWithAlbumTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/record_player_with_album_layer_1.map");

const u16 gFarmhouseRecordPlayerWithAlbumTilemapLayer2[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/record_player_with_album_layer_2.map");

const u16 gFarmhouseCookingRestoreTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/cooking_restore_layer_0.map");

const u16 gFarmhouseCookingRestoreTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/cooking_restore_layer_1.map");

const u16 gFarmhouseCookingMenuTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/cooking_menu_layer_0.map");

const u16 gFarmhouseCookingMenuTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/cooking_menu_layer_1.map");

const u16 gFarmhouseCarpetTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/carpet_layer_0.map");

const u16 gFarmhouseRecipeRestoreTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/recipe_restore_layer_0.map");

const u16 gFarmhouseRecipeRestoreTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/recipe_restore_layer_1.map");

const u16 gFarmhouseRecipeMenuTilemapLayer0[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/recipe_menu_layer_0.map");

const u16 gFarmhouseRecipeMenuTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/recipe_menu_layer_1.map");

const struct gFarmhouseStockingFramesRecord gFarmhouseStockingFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/farmhouse/farmhouse_stocking_frame_00.4bpp") / 32,
        .frame_count = sizeof(gFarmhouseStockingFrames.tiles) / INCBIN_SIZE("graphics/maps/farmhouse/farmhouse_stocking_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(FARMHOUSE_STOCKING_FRAME_FILES),
};

const u16 gFarmhouseFireplaceTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/fireplace_layer_1.map");

const u16 gFarmhouseToolChestRestoreTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/tool_chest_restore_layer_1.map");

const u16 gFarmhouseToolChestRestoreTilemapLayer2[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/tool_chest_restore_layer_2.map");

const u16 gFarmhouseToolChestMenuTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/tool_chest_menu_layer_1.map");

const u16 gFarmhouseToolChestMenuTilemapLayer2[] = INCBIN_U16("data/maps/farmhouse/scenes/normal/tool_chest_menu_layer_2.map");

const u16 gFarmhouseVaseTilemapLayer1[] = INCBIN_U16("data/maps/farmhouse/scenes/furniture/vase_layer_1.map");

const u16 gMapAjaWineryMannaRoomDoorClosedTilemap[] = INCBIN_U16(DOOR_AJA_WINERY_MANNA_ROOM_CLOSED_MAP);

const u16 gMapAjaWineryMannaRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_AJA_WINERY_MANNA_ROOM_OPEN_MAP);

const struct gLakeMineEntranceWaterAnimationFramesRecord gLakeMineEntranceWaterAnimationFrames ALIGN(4) = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/lake_mine_entrance/water_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gLakeMineEntranceWaterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/lake_mine_entrance/water_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(LAKE_MINE_ENTRANCE_WATER_ANIMATION_FRAME_FILES),
};

const u8 gRoseSquareContestReceptionTilesLz[] = INCBIN_U8("graphics/maps/rose_square/contest_reception_tiles.4bpp.lz");

const u16 gRoseSquareContestReceptionPalette0[] = INCBIN_U16("graphics/maps/rose_square/contest_reception_palette_0.gbapal");

const u16 gRoseSquareContestReceptionTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/contest_reception_layer_0.map");

const u16 gRoseSquareContestReceptionTilemapLayer1[] = INCBIN_U16("data/maps/rose_square/scenes/normal/contest_reception_layer_1.map");

const u8 gRoseSquareCookingFestivalTilesLz[] = INCBIN_U8("graphics/maps/rose_square/cooking_festival_tiles.4bpp.lz");

const u16 gRoseSquareCookingFestivalPalette0[] = INCBIN_U16("graphics/maps/rose_square/cooking_festival_palette_0.gbapal");

const u16 gRoseSquareCookingFestivalTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/cooking_festival_layer_0.map");

const u16 gRoseSquareCookingFestivalTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/rose_square/scenes/normal/cooking_festival_layer_1.map");

const u16 gRoseSquareCookingFestivalPalette1[] ALIGN(4) = INCBIN_U16("graphics/maps/rose_square/cooking_festival_palette_1.gbapal");

const u8 gRoseSquareRiceCakeFestivalTilesLz[] = INCBIN_U8("graphics/maps/rose_square/rice_cake_festival_tiles.4bpp.lz");

const u16 gRoseSquareRiceCakeFestivalPalette0[] = INCBIN_U16("graphics/maps/rose_square/rice_cake_festival_palette_0.gbapal");

const u16 gRoseSquareRiceCakeFestivalTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/rice_cake_festival_layer_0.map");

const u16 gRoseSquareRiceCakeFestivalTilemapLayer1[] = INCBIN_U16("data/maps/rose_square/scenes/normal/rice_cake_festival_layer_1.map");

const u16 gRoseSquareRiceCakeFestivalPalette1[] = INCBIN_U16("graphics/maps/rose_square/rice_cake_festival_palette_1.gbapal");

const u8 gRoseSquareHarvestFestivalTilesLz[] = INCBIN_U8("graphics/maps/rose_square/harvest_festival_tiles.4bpp.lz");

const u16 gRoseSquareHarvestFestivalPalette0[] = INCBIN_U16("graphics/maps/rose_square/harvest_festival_palette_0.gbapal");

const u16 gRoseSquareHarvestFestivalTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/harvest_festival_layer_0.map");

const u16 gRoseSquareHarvestFestivalTilemapLayer1[] = INCBIN_U16("data/maps/rose_square/scenes/normal/harvest_festival_layer_1.map");

const struct gRoseSquareHarvestFestivalFireFramesRecord gRoseSquareHarvestFestivalFireFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/rose_square/harvest_festival_fire_frame_00.4bpp") / 32,
        .frame_count = sizeof(gRoseSquareHarvestFestivalFireFrames.tiles) / INCBIN_SIZE("graphics/maps/rose_square/harvest_festival_fire_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(ROSE_SQUARE_HARVEST_FESTIVAL_FIRE_FRAME_FILES),
};

const struct gRoseSquareHarvestFestivalSoupFramesRecord gRoseSquareHarvestFestivalSoupFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/rose_square/harvest_festival_soup_frame_00.4bpp") / 32,
        .frame_count = sizeof(gRoseSquareHarvestFestivalSoupFrames.tiles) / INCBIN_SIZE("graphics/maps/rose_square/harvest_festival_soup_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(ROSE_SQUARE_HARVEST_FESTIVAL_SOUP_FRAME_FILES),
};

const u8 gRoseSquareChickenFestivalTilesLz[] = INCBIN_U8("graphics/maps/rose_square/chicken_festival_tiles.4bpp.lz");

const u16 gRoseSquareChickenFestivalPalette0[] = INCBIN_U16("graphics/maps/rose_square/chicken_festival_palette_0.gbapal");

const u16 gRoseSquareChickenFestivalTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/chicken_festival_layer_0.map");

const u16 gRoseSquareChickenFestivalTilemapLayer1[] = INCBIN_U16("data/maps/rose_square/scenes/normal/chicken_festival_layer_1.map");

const u8 gRoseSquareHorseRaceTilesLz[] = INCBIN_U8("graphics/maps/rose_square/horse_race_tiles.4bpp.lz");

const u16 gRoseSquareHorseRacePalette0[] = INCBIN_U16("graphics/maps/rose_square/horse_race_palette_0.gbapal");

const u16 gRoseSquareHorseRaceTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/horse_race_layer_0.map");

const u16 gRoseSquareHorseRaceTilemapLayer1[] = INCBIN_U16("data/maps/rose_square/scenes/normal/horse_race_layer_1.map");

const u8 gRoseSquareNewYearsEveNoodlesTilesLz[] = INCBIN_U8("graphics/maps/rose_square/new_years_eve_noodles_tiles.4bpp.lz");

const u16 gRoseSquareNewYearsEveNoodlesPalette0[] = INCBIN_U16("graphics/maps/rose_square/new_years_eve_noodles_palette_0.gbapal");

const u16 gRoseSquareNewYearsEveNoodlesTilemapLayer0[] = INCBIN_U16("data/maps/rose_square/scenes/normal/new_years_eve_noodles_layer_0.map");

const u16 gRoseSquareNewYearsEveNoodlesTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/rose_square/scenes/normal/new_years_eve_noodles_layer_1.map");

const u16 gRoseSquareNewYearsEveNoodlesPalette1[] ALIGN(4) = INCBIN_U16("graphics/maps/rose_square/new_years_eve_noodles_palette_1.gbapal");

#include "graphics/archives/beach_house_sprites/beach_house_sprites.c"

const u16 gBarnCheeseMakerTilemapLayer0[] = INCBIN_U16("data/maps/barn/scenes/equipment/cheese_maker_layer_0.map");

const u16 gBarnCheeseMakerTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/barn/scenes/equipment/cheese_maker_layer_1.map");

const u16 gBarnFeedTroughTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/barn/scenes/normal/feed_trough_layer_1.map");

const u16 gBarnYarnMakerTilemapLayer0[] = INCBIN_U16("data/maps/barn/scenes/equipment/yarn_maker_layer_0.map");

const u16 gBarnYarnMakerTilemapLayer1[] ALIGN(4) = INCBIN_U16("data/maps/barn/scenes/equipment/yarn_maker_layer_1.map");

const u16 gMapSaibaraPrivateRoomDoorClosedTilemap[] ALIGN(4) = INCBIN_U16(DOOR_SAIBARA_PRIVATE_ROOM_CLOSED_MAP);

const u16 gMapSaibaraPrivateRoomDoorOpenTilemap[] ALIGN(4) = INCBIN_U16(DOOR_SAIBARA_PRIVATE_ROOM_OPEN_MAP);

const struct gSouthTownRiverAnimationFramesRecord gSouthTownRiverAnimationFrames ALIGN(4) = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/south_side_town/river_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gSouthTownRiverAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/south_side_town/river_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVER_ANIMATION_FRAME_FILES),
};

const u16 gTownCottageExteriorTilemapLayer0[] = INCBIN_U16("data/maps/south_side_town/scenes/cottage/town_cottage_exterior_layer_0.map");

const u16 gTownCottageExteriorTilemapLayer1[] = INCBIN_U16("data/maps/south_side_town/scenes/cottage/town_cottage_exterior_layer_1.map");

const struct gSouthTownRiversidePlatformAnimationFramesRecord gSouthTownRiversidePlatformAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/south_side_town/riverside_platform_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gSouthTownRiversidePlatformAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/south_side_town/riverside_platform_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVERSIDE_PLATFORM_ANIMATION_FRAME_FILES),
};

const struct gSouthTownRiverWinterAnimationFramesRecord gSouthTownRiverWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/south_side_town_winter/river_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gSouthTownRiverWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/south_side_town_winter/river_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVER_WINTER_ANIMATION_FRAME_FILES),
};

const u16 gTownCottageExteriorWinterTilemapLayer0[] = INCBIN_U16("data/maps/south_side_town/scenes/cottage/town_cottage_exterior_winter_layer_0.map");

const u16 gTownCottageExteriorWinterTilemapLayer1[] = INCBIN_U16("data/maps/south_side_town/scenes/cottage/town_cottage_exterior_winter_layer_1.map");

const struct gSouthTownRiversidePlatformWinterAnimationFramesRecord gSouthTownRiversidePlatformWinterAnimationFrames = {
    .header = {
        .tiles_per_frame = INCBIN_SIZE("graphics/maps/south_side_town_winter/riverside_platform_animation_frame_00.4bpp") / 32,
        .frame_count = sizeof(gSouthTownRiversidePlatformWinterAnimationFrames.tiles) / INCBIN_SIZE("graphics/maps/south_side_town_winter/riverside_platform_animation_frame_00.4bpp"),
    },
    .tiles = INCBIN_U8(SOUTH_TOWN_RIVERSIDE_PLATFORM_WINTER_ANIMATION_FRAME_FILES),
};

#include "graphics/archives/fireplace/fireplace.c"

const u8 gMapRoseSquareTilesLz[] = INCBIN_U8("graphics/maps/rose_square/rose_square_tiles.4bpp.lz");

const u8 gMapRoseSquareDayPaletteLz[] = INCBIN_U8("graphics/maps/rose_square/rose_square_day_palette.gbapal.lz");

const u8 gMapRoseSquareTilemapLayer0Lz[] = INCBIN_U8("data/maps/rose_square/layouts/normal/layer_0.map.lz");

const u8 gMapRoseSquareTilemapLayer1Lz[] = INCBIN_U8("data/maps/rose_square/layouts/normal/layer_1.map.lz");

const u8 gMapRoseSquareTilemapLayer2Lz[] = INCBIN_U8("data/maps/rose_square/layouts/normal/layer_2.map.lz");

const u8 gMapRoseSquareNightPaletteLz[] = INCBIN_U8("graphics/maps/rose_square/rose_square_night_palette.gbapal.lz");

const u8 gMapRoseSquareWinterTilesLz[] = INCBIN_U8("graphics/maps/rose_square_winter/rose_square_winter_tiles.4bpp.lz");

const u8 gMapRoseSquareWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/rose_square_winter/rose_square_winter_day_palette.gbapal.lz");

const u8 gMapRoseSquareWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/rose_square/layouts/winter/layer_0.map.lz");

const u8 gMapRoseSquareWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/rose_square/layouts/winter/layer_1.map.lz");

const u8 gMapRoseSquareWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/rose_square/layouts/winter/layer_2.map.lz");

const u8 gMapRoseSquareWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/rose_square_winter/rose_square_winter_night_palette.gbapal.lz");

const u8 gMapAjaWineryStorage1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/aja_winery_storage_1f/layouts/normal/layer_0.map.lz");

const u8 gMapAjaWineryStorage1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/aja_winery_storage_1f/layouts/normal/layer_1.map.lz");

const u8 gMapAjaWineryStorage1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/aja_winery_storage_1f/layouts/normal/layer_2.map.lz");

const u8 gMapAjaWineryStorageB1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/aja_winery_storage_b1f/layouts/normal/layer_0.map.lz");

const u8 gMapAjaWineryStorageB1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/aja_winery_storage_b1f/layouts/normal/layer_1.map.lz");

const u8 gMapAjaWineryStorageB1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/aja_winery_storage_b1f/layouts/normal/layer_2.map.lz");

const u8 gMapBeachHouseTilemapLayer0Lz[] = INCBIN_U8("data/maps/beach_house/layouts/normal/layer_0.map.lz");

const u8 gMapBeachHouseTilemapLayer1Lz[] = INCBIN_U8("data/maps/beach_house/layouts/normal/layer_1.map.lz");

const u8 gMapBeachHouseTilemapLayer2Lz[] = INCBIN_U8("data/maps/beach_house/layouts/normal/layer_2.map.lz");

const u8 gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz[] = INCBIN_U8("graphics/maps/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_tiles.4bpp.lz");

const u8 gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz[] = INCBIN_U8("graphics/maps/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_palette.gbapal.lz");

const u8 gMapKaiRestaurantTilemapLayer0Lz[] = INCBIN_U8("data/maps/kai_restaurant/layouts/normal/layer_0.map.lz");

const u8 gMapKaiRestaurantTilemapLayer1Lz[] = INCBIN_U8("data/maps/kai_restaurant/layouts/normal/layer_1.map.lz");

const u8 gMapKaiRestaurantTilemapLayer2Lz[] = INCBIN_U8("data/maps/kai_restaurant/layouts/normal/layer_2.map.lz");

const u8 gMapBarnUpgrade1TilemapLayer0Lz[] = INCBIN_U8("data/maps/barn/layouts/upgrade_1/layer_0.map.lz");

const u8 gMapBarnUpgrade1TilemapLayer1Lz[] = INCBIN_U8("data/maps/barn/layouts/upgrade_1/layer_1.map.lz");

const u8 gMapBarnUpgrade1TilemapLayer2Lz[] = INCBIN_U8("data/maps/barn/layouts/upgrade_1/layer_2.map.lz");

const u8 gMapBarnTilemapLayer0Lz[] = INCBIN_U8("data/maps/barn/layouts/normal/layer_0.map.lz");

const u8 gMapBarnTilemapLayer1Lz[] = INCBIN_U8("data/maps/barn/layouts/normal/layer_1.map.lz");

const u8 gMapBarnTilemapLayer2Lz[] = INCBIN_U8("data/maps/barn/layouts/normal/layer_2.map.lz");

const u8 gMapBlacksmithTilemapLayer0Lz[] = INCBIN_U8("data/maps/blacksmith/layouts/normal/layer_0.map.lz");

const u8 gMapBlacksmithTilemapLayer1Lz[] = INCBIN_U8("data/maps/blacksmith/layouts/normal/layer_1.map.lz");

const u8 gMapBlacksmithTilemapLayer2Lz[] = INCBIN_U8("data/maps/blacksmith/layouts/normal/layer_2.map.lz");

const u8 gMapSouthSideTownTilesLz[] = INCBIN_U8("graphics/maps/south_side_town/south_side_town_tiles.4bpp.lz");

const u8 gMapSouthSideTownDayPaletteLz[] = INCBIN_U8("graphics/maps/south_side_town/south_side_town_day_palette.gbapal.lz");

const u8 gMapSouthSideTownTilemapLayer0Lz[] = INCBIN_U8("data/maps/south_side_town/layouts/normal/layer_0.map.lz");

const u8 gMapSouthSideTownTilemapLayer1Lz[] = INCBIN_U8("data/maps/south_side_town/layouts/normal/layer_1.map.lz");

const u8 gMapSouthSideTownTilemapLayer2Lz[] = INCBIN_U8("data/maps/south_side_town/layouts/normal/layer_2.map.lz");

const u8 gMapSouthSideTownNightPaletteLz[] = INCBIN_U8("graphics/maps/south_side_town/south_side_town_night_palette.gbapal.lz");

const u8 gMapSouthSideTownWinterTilesLz[] = INCBIN_U8("graphics/maps/south_side_town_winter/south_side_town_winter_tiles.4bpp.lz");

const u8 gMapSouthSideTownWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/south_side_town_winter/south_side_town_winter_day_palette.gbapal.lz");

const u8 gMapSouthSideTownWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/south_side_town/layouts/winter/layer_0.map.lz");

const u8 gMapSouthSideTownWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/south_side_town/layouts/winter/layer_1.map.lz");

const u8 gMapSouthSideTownWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/south_side_town/layouts/winter/layer_2.map.lz");

const u8 gMapSouthSideTownWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/south_side_town_winter/south_side_town_winter_night_palette.gbapal.lz");

const u8 gMapMothersHillSummitTilesLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit/mothers_hill_summit_tiles.4bpp.lz");

const u8 gMapMothersHillSummitDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit/mothers_hill_summit_day_palette.gbapal.lz");

const u8 gMapMothersHillSummitTilemapLayer0Lz[] = INCBIN_U8("data/maps/mothers_hill_summit/layouts/normal/layer_0.map.lz");

const u8 gMapMothersHillSummitTilemapLayer1Lz[] = INCBIN_U8("data/maps/mothers_hill_summit/layouts/normal/layer_1.map.lz");

const u8 gMapMothersHillSummitTilemapLayer2Lz[] = INCBIN_U8("data/maps/mothers_hill_summit/layouts/normal/layer_2.map.lz");

const u8 gSummitBadWeatherDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit/mothers_hill_summit_bad_weather_day_palette.gbapal.lz");

const u8 gMapMothersHillSummitNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit/mothers_hill_summit_night_palette.gbapal.lz");

const u8 gSummitBadWeatherNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit/mothers_hill_summit_bad_weather_night_palette.gbapal.lz");

const u8 gSummitNewYearSunrisePaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit/mothers_hill_summit_new_year_sunrise_palette.gbapal.lz");

const u8 gMapMothersHillSummitWinterTilesLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_tiles.4bpp.lz");

const u8 gMapMothersHillSummitWinterDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_day_palette.gbapal.lz");

const u8 gMapMothersHillSummitWinterTilemapLayer0Lz[] = INCBIN_U8("data/maps/mothers_hill_summit/layouts/winter/layer_0.map.lz");

const u8 gMapMothersHillSummitWinterTilemapLayer1Lz[] = INCBIN_U8("data/maps/mothers_hill_summit/layouts/winter/layer_1.map.lz");

const u8 gMapMothersHillSummitWinterTilemapLayer2Lz[] = INCBIN_U8("data/maps/mothers_hill_summit/layouts/winter/layer_2.map.lz");

const u8 gSummitWinterBadWeatherDayPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_bad_weather_day_palette.gbapal.lz");

const u8 gMapMothersHillSummitWinterNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_night_palette.gbapal.lz");

const u8 gSummitWinterBadWeatherNightPaletteLz[] = INCBIN_U8("graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_bad_weather_night_palette.gbapal.lz");

const u8 gMapTownCottageTilemapLayer0Lz[] = INCBIN_U8("data/maps/town_cottage/layouts/normal/layer_0.map.lz");

const u8 gMapTownCottageTilemapLayer1Lz[] = INCBIN_U8("data/maps/town_cottage/layouts/normal/layer_1.map.lz");

const u8 gMapTownCottageTilemapLayer2Lz[] = INCBIN_U8("data/maps/town_cottage/layouts/normal/layer_2.map.lz");

const u8 gMapTutorialCropFieldTilemapLayer0Lz[] = INCBIN_U8("data/maps/tutorial_crop_field/layouts/normal/layer_0.map.lz");

const u8 gMapTutorialCropFieldTilemapLayer1Lz[] = INCBIN_U8("data/maps/tutorial_crop_field/layouts/normal/layer_1.map.lz");

const u8 gMapTutorialPastureTilemapLayer0Lz[] = INCBIN_U8("data/maps/tutorial_pasture/layouts/normal/layer_0.map.lz");

const u8 gMapTutorialPastureTilemapLayer1Lz[] = INCBIN_U8("data/maps/tutorial_pasture/layouts/normal/layer_1.map.lz");

const u8 gMapTutorialChickenCoopTilemapLayer0Lz[] = INCBIN_U8("data/maps/tutorial_chicken_coop/layouts/normal/layer_0.map.lz");

const u8 gMapTutorialChickenCoopTilemapLayer1Lz[] = INCBIN_U8("data/maps/tutorial_chicken_coop/layouts/normal/layer_1.map.lz");

const u8 gMapTutorialBarnTilemapLayer0Lz[] = INCBIN_U8("data/maps/tutorial_barn/layouts/normal/layer_0.map.lz");

const u8 gMapTutorialBarnTilemapLayer1Lz[] = INCBIN_U8("data/maps/tutorial_barn/layouts/normal/layer_1.map.lz");

const u8 gMapGotzHouseTilemapLayer0Lz[] = INCBIN_U8("data/maps/gotz_house/layouts/normal/layer_0.map.lz");

const u8 gMapGotzHouseTilemapLayer1Lz[] = INCBIN_U8("data/maps/gotz_house/layouts/normal/layer_1.map.lz");

const u8 gMapGotzHouseTilemapLayer2Lz[] = INCBIN_U8("data/maps/gotz_house/layouts/normal/layer_2.map.lz");

const u8 gMapBlacksmithAndGotzHouseTilesLz[] = INCBIN_U8("graphics/maps/blacksmith/blacksmith_and_gotz_house_tiles.4bpp.lz");

const u8 gMapBlacksmithAndGotzHousePaletteLz[] = INCBIN_U8("graphics/maps/blacksmith/blacksmith_and_gotz_house_palette.gbapal.lz");

const u8 gMapYodelRanchHouse1FTilemapLayer0Lz[] = INCBIN_U8("data/maps/yodel_ranch_house_1f/layouts/normal/layer_0.map.lz");

const u8 gMapYodelRanchHouse1FTilemapLayer1Lz[] = INCBIN_U8("data/maps/yodel_ranch_house_1f/layouts/normal/layer_1.map.lz");

const u8 gMapYodelRanchHouse1FTilemapLayer2Lz[] = INCBIN_U8("data/maps/yodel_ranch_house_1f/layouts/normal/layer_2.map.lz");

const u8 gMapYodelRanchHouse2FTilemapLayer0Lz[] = INCBIN_U8("data/maps/yodel_ranch_house_2f/layouts/normal/layer_0.map.lz");

const u8 gMapYodelRanchHouse2FTilemapLayer1Lz[] = INCBIN_U8("data/maps/yodel_ranch_house_2f/layouts/normal/layer_1.map.lz");

const u8 gMapYodelRanchHouse2FTilemapLayer2Lz[] = INCBIN_U8("data/maps/yodel_ranch_house_2f/layouts/normal/layer_2.map.lz");

const u8 gMapYodelRanchHouseTilesLz[] = INCBIN_U8("graphics/maps/yodel_ranch_house_1f/yodel_ranch_house_tiles.4bpp.lz");

const u8 gMapYodelRanchHousePaletteLz[] = INCBIN_U8("graphics/maps/yodel_ranch_house_1f/yodel_ranch_house_palette.gbapal.lz");
