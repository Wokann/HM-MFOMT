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


// A direct tile grid or an indexed view of a table of tile attributes.
// This is a borrowed view; it does not own either input buffer.
struct MapTerrainView
{
    MapTerrainView() {}

    MapTerrainView(FieldRenderTileAttributes const * attributes, u32 width, u32 height)
        : attributes(attributes), indices(nullptr), width(width), height(height) {}

    MapTerrainView(FieldRenderTileAttributes const * attributes, u8 const * indices,
        u32 width, u32 height)
        : attributes(attributes), indices(indices), width(width), height(height) {}

    FieldRenderTileAttributes const * attributes;
    u8 const * indices;
    u16 width;
    u16 height;
};


struct Box;

extern "C" {

// Clip only the requested pixel-distance limits; null directions are not scanned.
// Stop at the first blocked tile or map edge before an existing limit.
// As in the original, callers supply a valid terrain view and collision box.
void ClipMapTerrainMovement(MapTerrainView const & map, Box const & box,
    i32 * down, i32 * up, i32 * left, i32 * right);
// The alternate scan ignores water and stops on solid terrain.
void ClipMapTerrainMovementIgnoringWater(MapTerrainView const & map, Box const & box,
    i32 * down, i32 * up, i32 * left, i32 * right);
bool IsMapTerrainBoxBlocked(MapTerrainView const & map, Box const & box);
// Require water on every tile intersecting the inclusive 12x12-pixel
// footprint [x-6,x+5] by [y-8,y+3]. Invalid/null views return false.
bool IsMapTerrainFootprintOnWater(MapTerrainView const & map, i32 x, i32 y);


// Terrain dictionaries and row-major index grids in physical ROM order.
// Descriptor widths/heights remain format constraints; some seasonal patches
// intentionally read one fewer row from a shared grid.
extern FieldRenderTileAttributes const gMountainCottageExteriorTerrainAttributes[];
extern u8 const gMountainCottageExteriorTerrainGrid[][17];
extern FieldRenderTileAttributes const gMapMothersHillMiddleTerrainAttributes[];
extern u8 const gMapMothersHillMiddleTerrainGrid[][150];
extern FieldRenderTileAttributes const gMothersHillFrozenLakeTerrainAttributes[];
extern u8 const gMothersHillFrozenLakeTerrainGrid[][42];
extern FieldRenderTileAttributes const gMapHorseStableTerrainAttributes[];
extern u8 const gMapHorseStableTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineralBeachTerrainAttributes[];
extern u8 const gMapMineralBeachTerrainGrid[][64];
extern FieldRenderTileAttributes const gMineralBeachParasolsTerrainAttributes[];
extern u8 const gMineralBeachParasolsTerrainGrid[][22];
extern FieldRenderTileAttributes const gBeachCottageExteriorTerrainAttributes[];
extern u8 const gBeachCottageExteriorTerrainGrid[][17];
extern FieldRenderTileAttributes const gMineralBeachFrisbeeCounterTerrainAttributes[];
extern u8 const gMineralBeachFrisbeeCounterTerrainGrid[][6];
extern FieldRenderTileAttributes const gMapPoultryFarmHouse1FTerrainAttributes[];
extern u8 const gMapPoultryFarmHouse1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapPoultryFarmHouse2FTerrainAttributes[];
extern u8 const gMapPoultryFarmHouse2FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapChurchConfessionalDoorClosedTerrainAttributes[];
extern u8 const gMapChurchConfessionalDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapChurchBackDoorClosedTerrainAttributes[];
extern u8 const gMapChurchBackDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapChurchTerrainAttributes[];
extern u8 const gMapChurchTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapZackHouseTerrainAttributes[];
extern u8 const gMapZackHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gCoopLevel1PatchTerrainAttributes[];
extern u8 const gCoopLevel1PatchTerrainGrid[][17];
extern FieldRenderTileAttributes const gCoopLevel0PatchTerrainAttributes[];
extern u8 const gCoopLevel0PatchTerrainGrid[][9];
extern FieldRenderTileAttributes const gMapFarmTerrainAttributes[];
extern u8 const gMapFarmTerrainGrid[][128];
extern FieldRenderTileAttributes const gFarmHouseLevel2PatchTerrainAttributes[];
extern u8 const gFarmHouseLevel2PatchTerrainGrid[][24];
extern FieldRenderTileAttributes const gFarmHouseLevel1PatchTerrainAttributes[];
extern u8 const gFarmHouseLevel1PatchTerrainGrid[][16];
extern FieldRenderTileAttributes const gFarmHouseLevel0PatchTerrainAttributes[];
extern u8 const gFarmHouseLevel0PatchTerrainGrid[][8];
extern FieldRenderTileAttributes const gBarnLevel1PatchTerrainAttributes[];
extern u8 const gBarnLevel1PatchTerrainGrid[][22];
extern FieldRenderTileAttributes const gBarnLevel0PatchTerrainAttributes[];
extern u8 const gBarnLevel0PatchTerrainGrid[][12];
extern FieldRenderTileAttributes const gMapForestTerrainAttributes[];
extern u8 const gMapForestTerrainGrid[][128];
extern FieldRenderTileAttributes const gMapEllenHouseTerrainAttributes[];
extern u8 const gMapEllenHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapSupermarketBackRoomTerrainAttributes[];
extern u8 const gMapSupermarketBackRoomTerrainGrid[][36];
extern FieldRenderTileAttributes const gSupermarketBlueFeatherDisplayTerrainAttributes[];
extern u8 const gSupermarketBlueFeatherDisplayTerrainGrid[][2];
extern FieldRenderTileAttributes const gMapSupermarketBackRoomDoorClosedTerrainAttributes[];
extern u8 const gMapSupermarketBackRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapSupermarketTerrainAttributes[];
extern u8 const gMapSupermarketTerrainGrid[][36];
extern FieldRenderTileAttributes const gSupermarketRucksackDisplayTerrainAttributes[];
extern u8 const gSupermarketRucksackDisplayTerrainGrid[][2];
extern FieldRenderTileAttributes const gSupermarketFallDisplayTerrainAttributes[];
extern u8 const gSupermarketFallDisplayTerrainGrid[][9];
extern FieldRenderTileAttributes const gSupermarketSpringDisplayTerrainAttributes[];
extern u8 const gSupermarketSpringDisplayTerrainGrid[][9];
extern FieldRenderTileAttributes const gSupermarketSummerDisplayTerrainAttributes[];
extern u8 const gSupermarketSummerDisplayTerrainGrid[][9];
extern FieldRenderTileAttributes const gCoopMayonnaiseMakerTerrainAttributes[];
extern u8 const gCoopMayonnaiseMakerTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapChickenCoopUpgrade1TerrainAttributes[];
extern u8 const gMapChickenCoopUpgrade1TerrainGrid[][42];
extern FieldRenderTileAttributes const gMapChickenCoopTerrainAttributes[];
extern u8 const gMapChickenCoopTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMountainCottageTerrainAttributes[];
extern u8 const gMapMountainCottageTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapMineralClinic1FTerrainAttributes[];
extern u8 const gMapMineralClinic1FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapClinicDoctorRoomDoorClosedTerrainAttributes[];
extern u8 const gMapClinicDoctorRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapClinicElliRoomDoorClosedTerrainAttributes[];
extern u8 const gMapClinicElliRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapMineralClinic2FTerrainAttributes[];
extern u8 const gMapMineralClinic2FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapInnBackRoomDoorClosedTerrainAttributes[];
extern u8 const gMapInnBackRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapInn1FTerrainAttributes[];
extern u8 const gMapInn1FTerrainGrid[][46];
extern FieldRenderTileAttributes const gMapInnAnnRoomDoorClosedTerrainAttributes[];
extern u8 const gMapInnAnnRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapInnDougRoomDoorClosedTerrainAttributes[];
extern u8 const gMapInnDougRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapInnBackRoomTerrainAttributes[];
extern u8 const gMapInnBackRoomTerrainGrid[][46];
extern FieldRenderTileAttributes const gInn2FVanCounterTerrainAttributes[];
extern u8 const gInn2FVanCounterTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapInn2FWestDoorClosedTerrainAttributes[];
extern u8 const gMapInn2FWestDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapInn2FEastDoorClosedTerrainAttributes[];
extern u8 const gMapInn2FEastDoorClosedTerrainGrid[][3];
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
extern FieldRenderTileAttributes const gMapFarmhouseBathroomDoorClosedTerrainAttributes[];
extern u8 const gMapFarmhouseBathroomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gFarmhouseLargeBedTerrainAttributes[];
extern u8 const gFarmhouseLargeBedTerrainGrid[][6];
extern FieldRenderTileAttributes const gFarmhouseClockTerrainAttributes[];
extern u8 const gFarmhouseClockTerrainGrid[][3];
extern FieldRenderTileAttributes const gFarmhouseKitchenTerrainAttributes[];
extern u8 const gFarmhouseKitchenTerrainGrid[][10];
extern FieldRenderTileAttributes const gMapFarmhouseUpgrade2TerrainAttributes[];
extern u8 const gMapFarmhouseUpgrade2TerrainGrid[][59];
extern FieldRenderTileAttributes const gFarmhouseMirrorTerrainAttributes[];
extern u8 const gFarmhouseMirrorTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapFarmhouseUpgrade1TerrainAttributes[];
extern u8 const gMapFarmhouseUpgrade1TerrainGrid[][45];
extern FieldRenderTileAttributes const gFarmhouseRecordPlayerAbsentTerrainAttributes[];
extern u8 const gFarmhouseRecordPlayerAbsentTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseRecordPlayerEmptyTerrainAttributes[];
extern u8 const gFarmhouseRecordPlayerEmptyTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseRecordPlayerWithAlbumTerrainAttributes[];
extern u8 const gFarmhouseRecordPlayerWithAlbumTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseCookingRestoreTerrainAttributes[];
extern u8 const gFarmhouseCookingRestoreTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseCookingMenuTerrainAttributes[];
extern u8 const gFarmhouseCookingMenuTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseRecipeRestoreTerrainAttributes[];
extern u8 const gFarmhouseRecipeRestoreTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseRecipeMenuTerrainAttributes[];
extern u8 const gFarmhouseRecipeMenuTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseFireplaceTerrainAttributes[];
extern u8 const gFarmhouseFireplaceTerrainGrid[][6];
extern FieldRenderTileAttributes const gMapFarmhouseTerrainAttributes[];
extern u8 const gMapFarmhouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gFarmhouseClockRestoreTerrainAttributes[];
extern u8 const gFarmhouseClockRestoreTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseClockMenuTerrainAttributes[];
extern u8 const gFarmhouseClockMenuTerrainGrid[][4];
extern FieldRenderTileAttributes const gFarmhouseVaseTerrainAttributes[];
extern u8 const gFarmhouseVaseTerrainGrid[][2];
extern FieldRenderTileAttributes const gMapBehindChurchTerrainAttributes[];
extern u8 const gMapBehindChurchTerrainGrid[][64];
extern FieldRenderTileAttributes const gMapNorthSideTownTerrainAttributes[];
extern u8 const gMapNorthSideTownTerrainGrid[][176];
extern FieldRenderTileAttributes const gMapAjaWinery1FTerrainAttributes[];
extern u8 const gMapAjaWinery1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapAjaWineryMannaRoomDoorClosedTerrainAttributes[];
extern u8 const gMapAjaWineryMannaRoomDoorClosedTerrainGrid[][3];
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
extern FieldRenderTileAttributes const gRoseSquareContestReceptionTerrainAttributes[];
extern u8 const gRoseSquareContestReceptionTerrainGrid[][6];
extern FieldRenderTileAttributes const gMapRoseSquareTerrainAttributes[];
extern u8 const gMapRoseSquareTerrainGrid[][60];
extern FieldRenderTileAttributes const gRoseSquareFestivalCounterTerrainAttributes[];
extern u8 const gRoseSquareFestivalCounterTerrainGrid[][21];
extern FieldRenderTileAttributes const gRoseSquareRiceCakeFestivalTerrainAttributes[];
extern u8 const gRoseSquareRiceCakeFestivalTerrainGrid[][4];
extern FieldRenderTileAttributes const gRoseSquareHarvestFestivalTerrainAttributes[];
extern u8 const gRoseSquareHarvestFestivalTerrainGrid[][12];
extern FieldRenderTileAttributes const gRoseSquareChickenFestivalTerrainAttributes[];
extern u8 const gRoseSquareChickenFestivalTerrainGrid[][13];
extern FieldRenderTileAttributes const gRoseSquareHorseRaceTerrainAttributes[];
extern u8 const gRoseSquareHorseRaceTerrainGrid[][24];
extern FieldRenderTileAttributes const gMapAjaWineryStorage1FTerrainAttributes[];
extern u8 const gMapAjaWineryStorage1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapAjaWineryStorageB1FTerrainAttributes[];
extern u8 const gMapAjaWineryStorageB1FTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapBeachHouseTerrainAttributes[];
extern u8 const gMapBeachHouseTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapKaiRestaurantTerrainAttributes[];
extern u8 const gMapKaiRestaurantTerrainGrid[][30];
extern FieldRenderTileAttributes const gBarnCheeseMakerTerrainAttributes[];
extern u8 const gBarnCheeseMakerTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapBarnUpgrade1TerrainAttributes[];
extern u8 const gMapBarnUpgrade1TerrainGrid[][76];
extern FieldRenderTileAttributes const gMapBarnTerrainAttributes[];
extern u8 const gMapBarnTerrainGrid[][46];
extern FieldRenderTileAttributes const gBarnYarnMakerTerrainAttributes[];
extern u8 const gBarnYarnMakerTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapSaibaraPrivateRoomDoorClosedTerrainAttributes[];
extern u8 const gMapSaibaraPrivateRoomDoorClosedTerrainGrid[][3];
extern FieldRenderTileAttributes const gMapBlacksmithTerrainAttributes[];
extern u8 const gMapBlacksmithTerrainGrid[][30];
extern FieldRenderTileAttributes const gMapSouthSideTownTerrainAttributes[];
extern u8 const gMapSouthSideTownTerrainGrid[][173];
extern FieldRenderTileAttributes const gTownCottageExteriorTerrainAttributes[];
extern u8 const gTownCottageExteriorTerrainGrid[][14];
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
