#ifndef MAP_TERRAIN_HH
#define MAP_TERRAIN_HH

#include "prelude.h"

// Rectangle patches copy all four bytes. The low bits mark obstacles
// and water, followed by separate scripts for stepping and interaction.
union FieldRenderTileAttributes
{
    struct Fields {
        bool blocks_movement : 1;
        bool water : 1;
        u32 step_script_id : 15;
        u16 interaction_script_id : 15;
    };

    enum { STEP_SCRIPT_MASK = ((1u << 15) - 1) << 2 };

    Fields fields;
    u32 bits;
};

extern "C" {

extern FieldRenderTileAttributes const gMapMothersHillMiddleTerrainAttributes[];
extern u8 const gMapMothersHillMiddleTerrainGrid[][150];
extern FieldRenderTileAttributes const gMapHorseStableTerrainAttributes[];
extern u8 const gMapHorseStableTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineralBeachTerrainAttributes[];
extern u8 const gMapMineralBeachTerrainGrid[][64];
extern FieldRenderTileAttributes const gMapPoultryFarmHouse1FTerrainAttributes[];
extern u8 const gMapPoultryFarmHouse1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapPoultryFarmHouse2FTerrainAttributes[];
extern u8 const gMapPoultryFarmHouse2FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapChurchTerrainAttributes[];
extern u8 const gMapChurchTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapZackHouseTerrainAttributes[];
extern u8 const gMapZackHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapFarmTerrainAttributes[];
extern u8 const gMapFarmTerrainGrid[][128];
extern FieldRenderTileAttributes const gMapForestTerrainAttributes[];
extern u8 const gMapForestTerrainGrid[][128];
extern FieldRenderTileAttributes const gMapEllenHouseTerrainAttributes[];
extern u8 const gMapEllenHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapSupermarketBackRoomTerrainAttributes[];
extern u8 const gMapSupermarketBackRoomTerrainGrid[][36];
extern FieldRenderTileAttributes const gMapSupermarketTerrainAttributes[];
extern u8 const gMapSupermarketTerrainGrid[][36];
extern FieldRenderTileAttributes const gMapChickenCoopUpgrade1TerrainAttributes[];
extern u8 const gMapChickenCoopUpgrade1TerrainGrid[][42];
extern FieldRenderTileAttributes const gMapChickenCoopTerrainAttributes[];
extern u8 const gMapChickenCoopTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMountainCottageTerrainAttributes[];
extern u8 const gMapMountainCottageTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineralClinic1FTerrainAttributes[];
extern u8 const gMapMineralClinic1FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapMineralClinic2FTerrainAttributes[];
extern u8 const gMapMineralClinic2FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapInn1FTerrainAttributes[];
extern u8 const gMapInn1FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapInnBackRoomTerrainAttributes[];
extern u8 const gMapInnBackRoomTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapInn2FTerrainAttributes[];
extern u8 const gMapInn2FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapBasilHouse1FTerrainAttributes[];
extern u8 const gMapBasilHouse1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapBasilHouse2FTerrainAttributes[];
extern u8 const gMapBasilHouse2FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapLibrary1FTerrainAttributes[];
extern u8 const gMapLibrary1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapLibrary2FTerrainAttributes[];
extern u8 const gMapLibrary2FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapHarvestSpritesHutTerrainAttributes[];
extern u8 const gMapHarvestSpritesHutTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMayorHouseTerrainAttributes[];
extern u8 const gMapMayorHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapFarmhouseUpgrade2TerrainAttributes[];
extern u8 const gMapFarmhouseUpgrade2TerrainGrid[][59];
extern FieldRenderTileAttributes const gMapFarmhouseUpgrade1TerrainAttributes[];
extern u8 const gMapFarmhouseUpgrade1TerrainGrid[][45];
extern FieldRenderTileAttributes const gMapFarmhouseTerrainAttributes[];
extern u8 const gMapFarmhouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapBehindChurchTerrainAttributes[];
extern u8 const gMapBehindChurchTerrainGrid[][64];
extern FieldRenderTileAttributes const gMapNorthSideTownTerrainAttributes[];
extern u8 const gMapNorthSideTownTerrainGrid[][176];
extern FieldRenderTileAttributes const gMapAjaWinery1FTerrainAttributes[];
extern u8 const gMapAjaWinery1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapAjaWinery2FTerrainAttributes[];
extern u8 const gMapAjaWinery2FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineStartingFloorTerrainAttributes[];
extern u8 const gMapMineStartingFloorTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineFloorMultipleOfFiveTerrainAttributes[];
extern u8 const gMapMineFloorMultipleOfFiveTerrainGrid[][60];
extern FieldRenderTileAttributes const gMapMineFloorMultipleOfThreeTerrainAttributes[];
extern u8 const gMapMineFloorMultipleOfThreeTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineStandardFloorTerrainAttributes[];
extern u8 const gMapMineStandardFloorTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapLakeMineEntranceTerrainAttributes[];
extern u8 const gMapLakeMineEntranceTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapLakeMineUndergroundLakeTerrainAttributes[];
extern u8 const gMapLakeMineUndergroundLakeTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapRoseSquareTerrainAttributes[];
extern u8 const gMapRoseSquareTerrainGrid[][60];
extern FieldRenderTileAttributes const gMapAjaWineryStorage1FTerrainAttributes[];
extern u8 const gMapAjaWineryStorage1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapAjaWineryStorageB1FTerrainAttributes[];
extern u8 const gMapAjaWineryStorageB1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapBeachHouseTerrainAttributes[];
extern u8 const gMapBeachHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapKaiRestaurantTerrainAttributes[];
extern u8 const gMapKaiRestaurantTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapBarnUpgrade1TerrainAttributes[];
extern u8 const gMapBarnUpgrade1TerrainGrid[][76];
extern FieldRenderTileAttributes const gMapBarnTerrainAttributes[];
extern u8 const gMapBarnTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapBlacksmithTerrainAttributes[];
extern u8 const gMapBlacksmithTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapSouthSideTownTerrainAttributes[];
extern u8 const gMapSouthSideTownTerrainGrid[][173];
extern FieldRenderTileAttributes const gMapMothersHillSummitTerrainAttributes[];
extern u8 const gMapMothersHillSummitTerrainGrid[][60];
extern FieldRenderTileAttributes const gMapTownCottageTerrainAttributes[];
extern u8 const gMapTownCottageTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapTutorialCropFieldTerrainAttributes[];
extern u8 const gMapTutorialCropFieldTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapGotzHouseTerrainAttributes[];
extern u8 const gMapGotzHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapYodelRanchHouse1FTerrainAttributes[];
extern u8 const gMapYodelRanchHouse1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapYodelRanchHouse2FTerrainAttributes[];
extern u8 const gMapYodelRanchHouse2FTerrainGrid[][30];

}

#endif // MAP_TERRAIN_HH
