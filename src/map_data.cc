#include "map_data.hh"
#include "map_terrain.hh"

extern "C" {

// Shared fields reference the same physical payload, not copied assets.
extern u8 const gMapFarmAndTutorialTilesLz[];
extern u8 const gMapFarmDayAndTutorialPaletteLz[];
extern u8 const gMapFarmNightPaletteLz[];
extern u8 const gMapFarmTilemapLayer0Lz[];
extern u8 const gMapFarmTilemapLayer1Lz[];
extern u8 const gMapFarmTilemapLayer2Lz[];
extern u8 const gMapFarmWinterTilesLz[];
extern u8 const gMapFarmWinterDayPaletteLz[];
extern u8 const gMapFarmWinterNightPaletteLz[];
extern u8 const gMapFarmWinterTilemapLayer0Lz[];
extern u8 const gMapFarmWinterTilemapLayer1Lz[];
extern u8 const gMapFarmWinterTilemapLayer2Lz[];
extern u8 const gMapRoseSquareNightPaletteLz[];
extern u8 const gMapRoseSquareTilemapLayer1Lz[];
extern u8 const gMapRoseSquareTilemapLayer2Lz[];
extern u8 const gMapRoseSquareWinterTilesLz[];
extern u8 const gMapRoseSquareWinterDayPaletteLz[];
extern u8 const gMapRoseSquareWinterNightPaletteLz[];
extern u8 const gMapRoseSquareWinterTilemapLayer0Lz[];
extern u8 const gMapRoseSquareWinterTilemapLayer1Lz[];
extern u8 const gMapRoseSquareWinterTilemapLayer2Lz[];
extern u8 const gMapNorthSideTownTilesLz[];
extern u8 const gMapNorthSideTownDayPaletteLz[];
extern u8 const gMapNorthSideTownNightPaletteLz[];
extern u8 const gMapNorthSideTownTilemapLayer0Lz[];
extern u8 const gMapNorthSideTownTilemapLayer1Lz[];
extern u8 const gMapNorthSideTownTilemapLayer2Lz[];
extern u8 const gMapNorthSideTownWinterTilesLz[];
extern u8 const gMapNorthSideTownWinterDayPaletteLz[];
extern u8 const gMapNorthSideTownWinterNightPaletteLz[];
extern u8 const gMapNorthSideTownWinterTilemapLayer0Lz[];
extern u8 const gMapNorthSideTownWinterTilemapLayer1Lz[];
extern u8 const gMapNorthSideTownWinterTilemapLayer2Lz[];
extern u8 const gMapSouthSideTownTilesLz[];
extern u8 const gMapSouthSideTownDayPaletteLz[];
extern u8 const gMapSouthSideTownNightPaletteLz[];
extern u8 const gMapSouthSideTownTilemapLayer0Lz[];
extern u8 const gMapSouthSideTownTilemapLayer1Lz[];
extern u8 const gMapSouthSideTownTilemapLayer2Lz[];
extern u8 const gMapSouthSideTownWinterTilesLz[];
extern u8 const gMapSouthSideTownWinterDayPaletteLz[];
extern u8 const gMapSouthSideTownWinterNightPaletteLz[];
extern u8 const gMapSouthSideTownWinterTilemapLayer0Lz[];
extern u8 const gMapSouthSideTownWinterTilemapLayer1Lz[];
extern u8 const gMapSouthSideTownWinterTilemapLayer2Lz[];
extern u8 const gMapMineralBeachTilesLz[];
extern u8 const gMapMineralBeachDayPaletteLz[];
extern u8 const gMapMineralBeachNightPaletteLz[];
extern u8 const gMapMineralBeachTilemapLayer0Lz[];
extern u8 const gMapMineralBeachTilemapLayer1Lz[];
extern u8 const gMapMineralBeachTilemapLayer2Lz[];
extern u8 const gMapMineralBeachWinterTilesLz[];
extern u8 const gMapMineralBeachWinterDayPaletteLz[];
extern u8 const gMapMineralBeachWinterNightPaletteLz[];
extern u8 const gMapMineralBeachWinterTilemapLayer0Lz[];
extern u8 const gMapMineralBeachWinterTilemapLayer1Lz[];
extern u8 const gMapMineralBeachWinterTilemapLayer2Lz[];
extern u8 const gMapBehindChurchAndForestTilesLz[];
extern u8 const gMapBehindChurchAndForestDayPaletteLz[];
extern u8 const gMapBehindChurchAndForestNightPaletteLz[];
extern u8 const gMapBehindChurchTilemapLayer0Lz[];
extern u8 const gMapBehindChurchTilemapLayer1Lz[];
extern u8 const gMapBehindChurchTilemapLayer2Lz[];
extern u8 const gMapBehindChurchAndForestWinterTilesLz[];
extern u8 const gMapBehindChurchAndForestWinterDayPaletteLz[];
extern u8 const gMapBehindChurchAndForestWinterNightPaletteLz[];
extern u8 const gMapBehindChurchWinterTilemapLayer0Lz[];
extern u8 const gMapBehindChurchWinterTilemapLayer1Lz[];
extern u8 const gMapBehindChurchWinterTilemapLayer2Lz[];
extern u8 const gMapForestTilemapLayer0Lz[];
extern u8 const gMapForestTilemapLayer1Lz[];
extern u8 const gMapForestTilemapLayer2Lz[];
extern u8 const gMapForestWinterTilemapLayer0Lz[];
extern u8 const gMapForestWinterTilemapLayer1Lz[];
extern u8 const gMapForestWinterTilemapLayer2Lz[];
extern u8 const gMapMothersHillMiddleTilesLz[];
extern u8 const gMapMothersHillMiddleDayPaletteLz[];
extern u8 const gMapMothersHillMiddleNightPaletteLz[];
extern u8 const gMapMothersHillMiddleTilemapLayer0Lz[];
extern u8 const gMapMothersHillMiddleTilemapLayer1Lz[];
extern u8 const gMapMothersHillMiddleTilemapLayer2Lz[];
extern u8 const gMapMothersHillMiddleWinterTilesLz[];
extern u8 const gMapMothersHillMiddleWinterDayPaletteLz[];
extern u8 const gMapMothersHillMiddleWinterNightPaletteLz[];
extern u8 const gMapMothersHillMiddleWinterTilemapLayer0Lz[];
extern u8 const gMapMothersHillMiddleWinterTilemapLayer1Lz[];
extern u8 const gMapMothersHillMiddleWinterTilemapLayer2Lz[];
extern u8 const gMapMothersHillSummitTilesLz[];
extern u8 const gMapMothersHillSummitDayPaletteLz[];
extern u8 const gMapMothersHillSummitNightPaletteLz[];
extern u8 const gMapMothersHillSummitTilemapLayer0Lz[];
extern u8 const gMapMothersHillSummitTilemapLayer1Lz[];
extern u8 const gMapMothersHillSummitTilemapLayer2Lz[];
extern u8 const gMapMothersHillSummitWinterTilesLz[];
extern u8 const gMapMothersHillSummitWinterDayPaletteLz[];
extern u8 const gMapMothersHillSummitWinterNightPaletteLz[];
extern u8 const gMapMothersHillSummitWinterTilemapLayer0Lz[];
extern u8 const gMapMothersHillSummitWinterTilemapLayer1Lz[];
extern u8 const gMapMothersHillSummitWinterTilemapLayer2Lz[];
extern u8 const gMapAjaWineryTilesLz[];
extern u8 const gMapAjaWineryPaletteLz[];
extern u8 const gMapAjaWinery1FTilemapLayer0Lz[];
extern u8 const gMapAjaWinery1FTilemapLayer1Lz[];
extern u8 const gMapAjaWinery1FTilemapLayer2Lz[];
extern u8 const gMapAjaWinery2FTilemapLayer0Lz[];
extern u8 const gMapAjaWinery2FTilemapLayer1Lz[];
extern u8 const gMapAjaWinery2FTilemapLayer2Lz[];
extern u8 const gMapAjaWineryStorage1FTilemapLayer0Lz[];
extern u8 const gMapAjaWineryStorage1FTilemapLayer1Lz[];
extern u8 const gMapAjaWineryStorage1FTilemapLayer2Lz[];
extern u8 const gMapAjaWineryStorageB1FTilemapLayer0Lz[];
extern u8 const gMapAjaWineryStorageB1FTilemapLayer1Lz[];
extern u8 const gMapAjaWineryStorageB1FTilemapLayer2Lz[];
extern u8 const gMapInnTilesLz[];
extern u8 const gMapInnPaletteLz[];
extern u8 const gMapInn1FTilemapLayer0Lz[];
extern u8 const gMapInn1FTilemapLayer1Lz[];
extern u8 const gMapInn1FTilemapLayer2Lz[];
extern u8 const gMapInnBackRoomTilemapLayer0Lz[];
extern u8 const gMapInnBackRoomTilemapLayer1Lz[];
extern u8 const gMapInnBackRoomTilemapLayer2Lz[];
extern u8 const gMapInn2FTilemapLayer0Lz[];
extern u8 const gMapInn2FTilemapLayer1Lz[];
extern u8 const gMapInn2FTilemapLayer2Lz[];
extern u8 const gMapSupermarketTilesLz[];
extern u8 const gMapSupermarketPaletteLz[];
extern u8 const gMapSupermarketTilemapLayer0Lz[];
extern u8 const gMapSupermarketTilemapLayer1Lz[];
extern u8 const gMapSupermarketTilemapLayer2Lz[];
extern u8 const gMapSupermarketBackRoomKaiRestaurantAndZackHouseTilesLz[];
extern u8 const gMapSupermarketBackRoomKaiRestaurantAndZackHousePaletteLz[];
extern u8 const gMapSupermarketBackRoomTilemapLayer0Lz[];
extern u8 const gMapSupermarketBackRoomTilemapLayer1Lz[];
extern u8 const gMapSupermarketBackRoomTilemapLayer2Lz[];
extern u8 const gMapKaiRestaurantTilemapLayer0Lz[];
extern u8 const gMapKaiRestaurantTilemapLayer1Lz[];
extern u8 const gMapKaiRestaurantTilemapLayer2Lz[];
extern u8 const gMapZackHouseTilemapLayer0Lz[];
extern u8 const gMapZackHouseTilemapLayer1Lz[];
extern u8 const gMapZackHouseTilemapLayer2Lz[];
extern u8 const gMapClinicAndChurchTilesLz[];
extern u8 const gMapClinicAndChurchPaletteLz[];
extern u8 const gMapMineralClinic1FTilemapLayer0Lz[];
extern u8 const gMapMineralClinic1FTilemapLayer1Lz[];
extern u8 const gMapMineralClinic1FTilemapLayer2Lz[];
extern u8 const gMapMineralClinic2FTilemapLayer0Lz[];
extern u8 const gMapMineralClinic2FTilemapLayer1Lz[];
extern u8 const gMapMineralClinic2FTilemapLayer2Lz[];
extern u8 const gMapChurchTilemapLayer0Lz[];
extern u8 const gMapChurchTilemapLayer1Lz[];
extern u8 const gMapChurchTilemapLayer2Lz[];
extern u8 const gMapLibraryAndBasilHouseTilesLz[];
extern u8 const gMapLibraryAndBasilHousePaletteLz[];
extern u8 const gMapLibrary1FTilemapLayer0Lz[];
extern u8 const gMapLibrary1FTilemapLayer1Lz[];
extern u8 const gMapLibrary1FTilemapLayer2Lz[];
extern u8 const gMapLibrary2FTilemapLayer0Lz[];
extern u8 const gMapLibrary2FTilemapLayer1Lz[];
extern u8 const gMapLibrary2FTilemapLayer2Lz[];
extern u8 const gMapBasilHouse1FTilemapLayer0Lz[];
extern u8 const gMapBasilHouse1FTilemapLayer1Lz[];
extern u8 const gMapBasilHouse1FTilemapLayer2Lz[];
extern u8 const gMapBasilHouse2FTilemapLayer0Lz[];
extern u8 const gMapBasilHouse2FTilemapLayer1Lz[];
extern u8 const gMapBasilHouse2FTilemapLayer2Lz[];
extern u8 const gMapFarmAnimalBuildingsTilesLz[];
extern u8 const gMapFarmAnimalBuildingsPaletteLz[];
extern u8 const gMapChickenCoopTilemapLayer0Lz[];
extern u8 const gMapChickenCoopTilemapLayer1Lz[];
extern u8 const gMapChickenCoopTilemapLayer2Lz[];
extern u8 const gMapChickenCoopUpgrade1TilemapLayer0Lz[];
extern u8 const gMapChickenCoopUpgrade1TilemapLayer1Lz[];
extern u8 const gMapChickenCoopUpgrade1TilemapLayer2Lz[];
extern u8 const gMapBarnTilemapLayer0Lz[];
extern u8 const gMapBarnTilemapLayer1Lz[];
extern u8 const gMapBarnTilemapLayer2Lz[];
extern u8 const gMapBarnUpgrade1TilemapLayer0Lz[];
extern u8 const gMapBarnUpgrade1TilemapLayer1Lz[];
extern u8 const gMapBarnUpgrade1TilemapLayer2Lz[];
extern u8 const gMapHorseStableTilemapLayer0Lz[];
extern u8 const gMapHorseStableTilemapLayer1Lz[];
extern u8 const gMapHorseStableTilemapLayer2Lz[];
extern u8 const gMapFarmhouseTilesLz[];
extern u8 const gMapFarmhousePaletteLz[];
extern u8 const gMapFarmhouseTilemapLayer0Lz[];
extern u8 const gMapFarmhouseTilemapLayer1Lz[];
extern u8 const gMapFarmhouseTilemapLayer2Lz[];
extern u8 const gMapFarmhouseUpgrade1TilemapLayer0Lz[];
extern u8 const gMapFarmhouseUpgrade1TilemapLayer1Lz[];
extern u8 const gMapFarmhouseUpgrade1TilemapLayer2Lz[];
extern u8 const gMapFarmhouseUpgrade2TilemapLayer0Lz[];
extern u8 const gMapFarmhouseUpgrade2TilemapLayer1Lz[];
extern u8 const gMapFarmhouseUpgrade2TilemapLayer2Lz[];
extern u8 const gMapPoultryFarmHouseTilesLz[];
extern u8 const gMapPoultryFarmHousePaletteLz[];
extern u8 const gMapPoultryFarmHouse1FTilemapLayer0Lz[];
extern u8 const gMapPoultryFarmHouse1FTilemapLayer1Lz[];
extern u8 const gMapPoultryFarmHouse1FTilemapLayer2Lz[];
extern u8 const gMapPoultryFarmHouse2FTilemapLayer0Lz[];
extern u8 const gMapPoultryFarmHouse2FTilemapLayer1Lz[];
extern u8 const gMapPoultryFarmHouse2FTilemapLayer2Lz[];
extern u8 const gMapYodelRanchHouseTilesLz[];
extern u8 const gMapYodelRanchHousePaletteLz[];
extern u8 const gMapYodelRanchHouse1FTilemapLayer0Lz[];
extern u8 const gMapYodelRanchHouse1FTilemapLayer1Lz[];
extern u8 const gMapYodelRanchHouse1FTilemapLayer2Lz[];
extern u8 const gMapYodelRanchHouse2FTilemapLayer0Lz[];
extern u8 const gMapYodelRanchHouse2FTilemapLayer1Lz[];
extern u8 const gMapYodelRanchHouse2FTilemapLayer2Lz[];
extern u8 const gMapBlacksmithAndGotzHouseTilesLz[];
extern u8 const gMapBlacksmithAndGotzHousePaletteLz[];
extern u8 const gMapBlacksmithTilemapLayer0Lz[];
extern u8 const gMapBlacksmithTilemapLayer1Lz[];
extern u8 const gMapBlacksmithTilemapLayer2Lz[];
extern u8 const gMapGotzHouseTilemapLayer0Lz[];
extern u8 const gMapGotzHouseTilemapLayer1Lz[];
extern u8 const gMapGotzHouseTilemapLayer2Lz[];
extern u8 const gMapMayorAndEllenHousesTilesLz[];
extern u8 const gMapMayorAndEllenHousesPaletteLz[];
extern u8 const gMapMayorHouseTilemapLayer0Lz[];
extern u8 const gMapMayorHouseTilemapLayer1Lz[];
extern u8 const gMapMayorHouseTilemapLayer2Lz[];
extern u8 const gMapEllenHouseTilemapLayer0Lz[];
extern u8 const gMapEllenHouseTilemapLayer1Lz[];
extern u8 const gMapEllenHouseTilemapLayer2Lz[];
extern u8 const gMapHarvestSpritesHutTilesLz[];
extern u8 const gMapHarvestSpritesHutPaletteLz[];
extern u8 const gMapHarvestSpritesHutTilemapLayer0Lz[];
extern u8 const gMapHarvestSpritesHutTilemapLayer1Lz[];
extern u8 const gMapHarvestSpritesHutTilemapLayer2Lz[];
extern u8 const gMapCottagesTilesLz[];
extern u8 const gMapCottagesPaletteLz[];
extern u8 const gMapMountainCottageTilemapLayer0Lz[];
extern u8 const gMapMountainCottageTilemapLayer1Lz[];
extern u8 const gMapMountainCottageTilemapLayer2Lz[];
extern u8 const gMapBeachHouseTilemapLayer0Lz[];
extern u8 const gMapBeachHouseTilemapLayer1Lz[];
extern u8 const gMapBeachHouseTilemapLayer2Lz[];
extern u8 const gMapTownCottageTilemapLayer0Lz[];
extern u8 const gMapTownCottageTilemapLayer1Lz[];
extern u8 const gMapTownCottageTilemapLayer2Lz[];
extern u8 const gMapMineFloorsTilesLz[];
extern u8 const gMapMineFloorsPaletteLz[];
extern u8 const gMapMineStartingFloorTilemapLayer0Lz[];
extern u8 const gMapMineStartingFloorTilemapLayer1Lz[];
extern u8 const gMapMineStartingFloorTilemapLayer2Lz[];
extern u8 const gMapMineFloorMultipleOfFiveTilemapLayer0Lz[];
extern u8 const gMapMineFloorMultipleOfFiveTilemapLayer1Lz[];
extern u8 const gMapMineFloorMultipleOfFiveTilemapLayer2Lz[];
extern u8 const gMapMineFloorMultipleOfThreeTilemapLayer0Lz[];
extern u8 const gMapMineFloorMultipleOfThreeTilemapLayer1Lz[];
extern u8 const gMapMineFloorMultipleOfThreeTilemapLayer2Lz[];
extern u8 const gMapMineStandardFloorTilemapLayer0Lz[];
extern u8 const gMapMineStandardFloorTilemapLayer1Lz[];
extern u8 const gMapMineStandardFloorTilemapLayer2Lz[];
extern u8 const gMapLakeMineEntranceTilemapLayer0Lz[];
extern u8 const gMapLakeMineEntranceTilemapLayer1Lz[];
extern u8 const gMapLakeMineEntranceTilemapLayer2Lz[];
extern u8 const gMapLakeMineUndergroundLakeTilemapLayer0Lz[];
extern u8 const gMapLakeMineUndergroundLakeTilemapLayer1Lz[];
extern u8 const gMapLakeMineUndergroundLakeTilemapLayer2Lz[];
extern u8 const gMapTutorialCropFieldTilemapLayer0Lz[];
extern u8 const gMapTutorialCropFieldTilemapLayer1Lz[];
extern u8 const gMapTutorialPastureTilemapLayer0Lz[];
extern u8 const gMapTutorialPastureTilemapLayer1Lz[];
extern u8 const gMapTutorialChickenCoopTilemapLayer0Lz[];
extern u8 const gMapTutorialChickenCoopTilemapLayer1Lz[];
extern u8 const gMapTutorialBarnTilemapLayer0Lz[];
extern u8 const gMapTutorialBarnTilemapLayer1Lz[];
extern u8 const gMapOpeningTilesLz[];
extern u8 const gMapOpeningPaletteLz[];
extern u8 const gMapOpeningPlayerHomeTilemapLayer0Lz[];
extern u8 const gMapOpeningPlayerHomeTilemapLayer1Lz[];
extern u8 const gMapOpeningAdvertisementMontage1TilemapLayer0Lz[];
extern u8 const gMapOpeningAdvertisementMontage1TilemapLayer1Lz[];
extern u8 const gMapOpeningAdvertisementMontage2TilemapLayer0Lz[];
extern u8 const gMapOpeningAdvertisementMontage2TilemapLayer1Lz[];
extern u8 const gMapOpeningAdvertisementMontage3TilemapLayer0Lz[];
extern u8 const gMapOpeningAdvertisementMontage3TilemapLayer1Lz[];
extern u8 const gMapOpeningAdvertisementMontage4TilemapLayer0Lz[];
extern u8 const gMapOpeningAdvertisementMontage4TilemapLayer1Lz[];
extern u8 const gMapOpeningPhoneCallSceneTilemapLayer0Lz[];
extern u8 const gMapOpeningPhoneCallSceneTilemapLayer1Lz[];

MapData const gMapData[MAP_DATA_COUNT] = {
#include "data/maps/farm/layout.inc"
#include "data/maps/farm_winter/layout.inc"
#include "data/maps/rose_square/layout.inc"
#include "data/maps/rose_square_winter/layout.inc"
#include "data/maps/north_side_town/layout.inc"
#include "data/maps/north_side_town_winter/layout.inc"
#include "data/maps/south_side_town/layout.inc"
#include "data/maps/south_side_town_winter/layout.inc"
#include "data/maps/mineral_beach/layout.inc"
#include "data/maps/mineral_beach_winter/layout.inc"
#include "data/maps/behind_church/layout.inc"
#include "data/maps/behind_church_winter/layout.inc"
#include "data/maps/forest/layout.inc"
#include "data/maps/forest_winter/layout.inc"
#include "data/maps/mothers_hill_middle/layout.inc"
#include "data/maps/mothers_hill_middle_winter/layout.inc"
#include "data/maps/mothers_hill_summit/layout.inc"
#include "data/maps/mothers_hill_summit_winter/layout.inc"
#include "data/maps/aja_winery_1f/layout.inc"
#include "data/maps/aja_winery_2f/layout.inc"
#include "data/maps/aja_winery_storage_1f/layout.inc"
#include "data/maps/aja_winery_storage_b1f/layout.inc"
#include "data/maps/inn_1f/layout.inc"
#include "data/maps/inn_back_room/layout.inc"
#include "data/maps/inn_2f/layout.inc"
#include "data/maps/supermarket/layout.inc"
#include "data/maps/supermarket_back_room/layout.inc"
#include "data/maps/kai_restaurant/layout.inc"
#include "data/maps/zack_house/layout.inc"
#include "data/maps/mineral_clinic_1f/layout.inc"
#include "data/maps/mineral_clinic_2f/layout.inc"
#include "data/maps/church/layout.inc"
#include "data/maps/library_1f/layout.inc"
#include "data/maps/library_2f/layout.inc"
#include "data/maps/basil_house_1f/layout.inc"
#include "data/maps/basil_house_2f/layout.inc"
#include "data/maps/chicken_coop/layout.inc"
#include "data/maps/chicken_coop_upgrade_1/layout.inc"
#include "data/maps/barn/layout.inc"
#include "data/maps/barn_upgrade_1/layout.inc"
#include "data/maps/horse_stable/layout.inc"
#include "data/maps/farmhouse/layout.inc"
#include "data/maps/farmhouse_upgrade_1/layout.inc"
#include "data/maps/farmhouse_upgrade_2/layout.inc"
#include "data/maps/poultry_farm_house_1f/layout.inc"
#include "data/maps/poultry_farm_house_2f/layout.inc"
#include "data/maps/yodel_ranch_house_1f/layout.inc"
#include "data/maps/yodel_ranch_house_2f/layout.inc"
#include "data/maps/blacksmith/layout.inc"
#include "data/maps/gotz_house/layout.inc"
#include "data/maps/mayor_house/layout.inc"
#include "data/maps/ellen_house/layout.inc"
#include "data/maps/harvest_sprites_hut/layout.inc"
#include "data/maps/mountain_cottage/layout.inc"
#include "data/maps/beach_house/layout.inc"
#include "data/maps/town_cottage/layout.inc"
#include "data/maps/mine_starting_floor/layout.inc"
#include "data/maps/mine_floor_multiple_of_five/layout.inc"
#include "data/maps/mine_floor_multiple_of_three/layout.inc"
#include "data/maps/mine_standard_floor/layout.inc"
#include "data/maps/lake_mine_entrance/layout.inc"
#include "data/maps/lake_mine_underground_lake/layout.inc"
#include "data/maps/tutorial_crop_field/layout.inc"
#include "data/maps/tutorial_pasture/layout.inc"
#include "data/maps/tutorial_chicken_coop/layout.inc"
#include "data/maps/tutorial_barn/layout.inc"
#include "data/maps/opening_player_home/layout.inc"
#include "data/maps/opening_advertisement_montage_1/layout.inc"
#include "data/maps/opening_advertisement_montage_2/layout.inc"
#include "data/maps/opening_advertisement_montage_3/layout.inc"
#include "data/maps/opening_advertisement_montage_4/layout.inc"
#include "data/maps/opening_phone_call_scene/layout.inc"
};

}

extern "C" MapData const * GetMapData(u32 map_id)
{
    return gMapData + map_id;
}
