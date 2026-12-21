#include "field_render_rect_descriptors.hh"
#include "field_render_resource_data.hh"
#include "map_terrain.hh"

// Field initialization and rendering paths consume these fixed-size records.
// The layers store unpacked 16-bit tilemap entries.
extern u16 const gFarmHouseLevel0PatchTilemapLayer0[];
extern u16 const gFarmHouseLevel0PatchTilemapLayer1[];
extern u16 const gFarmHouseLevel0WinterPatchTilemapLayer0[];
extern u16 const gFarmHouseLevel0WinterPatchTilemapLayer1[];
extern u16 const gFarmHouseLevel1PatchTilemapLayer0[];
extern u16 const gFarmHouseLevel1PatchTilemapLayer1[];
extern u16 const gFarmHouseLevel1WinterPatchTilemapLayer0[];
extern u16 const gFarmHouseLevel1WinterPatchTilemapLayer1[];
extern u16 const gFarmHouseLevel2PatchTilemapLayer0[];
extern u16 const gFarmHouseLevel2PatchTilemapLayer1[];
extern u16 const gFarmHouseLevel2WinterPatchTilemapLayer0[];
extern u16 const gFarmHouseLevel2WinterPatchTilemapLayer1[];
extern u16 const gBarnLevel0PatchTilemapLayer0[];
extern u16 const gBarnLevel0PatchTilemapLayer1[];
extern u16 const gBarnLevel0WinterPatchTilemapLayer0[];
extern u16 const gBarnLevel0WinterPatchTilemapLayer1[];
extern u16 const gBarnLevel1PatchTilemapLayer0[];
extern u16 const gBarnLevel1PatchTilemapLayer1[];
extern u16 const gBarnLevel1WinterPatchTilemapLayer0[];
extern u16 const gBarnLevel1WinterPatchTilemapLayer1[];
extern u16 const gCoopLevel0PatchTilemapLayer0[];
extern u16 const gCoopLevel0PatchTilemapLayer1[];
extern u16 const gCoopLevel0PatchTilemapLayer2[];
extern u16 const gCoopLevel0WinterPatchTilemapLayer0[];
extern u16 const gCoopLevel0WinterPatchTilemapLayer1[];
extern u16 const gCoopLevel0WinterPatchTilemapLayer2[];
extern u16 const gCoopLevel1PatchTilemapLayer0[];
extern u16 const gCoopLevel1PatchTilemapLayer1[];
extern u16 const gCoopLevel1PatchTilemapLayer2[];
extern u16 const gCoopLevel1WinterPatchTilemapLayer0[];
extern u16 const gCoopLevel1WinterPatchTilemapLayer1[];
extern u16 const gCoopLevel1WinterPatchTilemapLayer2[];
extern u16 const gFarmhouseClockMenuTilemapLayer1[];
extern u16 const gFarmhouseClockMenuTilemapLayer2[];
extern u16 const gFarmhouseClockRestoreTilemapLayer1[];
extern u16 const gFarmhouseClockRestoreTilemapLayer2[];
extern u16 const gFarmhouseCookingMenuTilemapLayer0[];
extern u16 const gFarmhouseCookingMenuTilemapLayer1[];
extern u16 const gFarmhouseCookingRestoreTilemapLayer0[];
extern u16 const gFarmhouseCookingRestoreTilemapLayer1[];
extern u16 const gFarmhouseRecipeMenuTilemapLayer0[];
extern u16 const gFarmhouseRecipeMenuTilemapLayer1[];
extern u16 const gFarmhouseRecipeRestoreTilemapLayer0[];
extern u16 const gFarmhouseRecipeRestoreTilemapLayer1[];
extern u16 const gFarmhouseRecordPlayerAbsentTilemapLayer1[];
extern u16 const gFarmhouseRecordPlayerAbsentTilemapLayer2[];
extern u16 const gFarmhouseRecordPlayerWithAlbumTilemapLayer1[];
extern u16 const gFarmhouseRecordPlayerWithAlbumTilemapLayer2[];
extern u16 const gFarmhouseRecordPlayerEmptyTilemapLayer1[];
extern u16 const gFarmhouseRecordPlayerEmptyTilemapLayer2[];
extern u16 const gFarmhouseKitchenTilemapLayer0[];
extern u16 const gFarmhouseKitchenTilemapLayer1[];
extern u16 const gFarmhouseFireplaceTilemapLayer1[];
extern u16 const gFarmhouseLargeBedTilemapLayer1[];
extern u16 const gFarmhouseCarpetTilemapLayer0[];
extern u16 const gFarmhouseVaseTilemapLayer1[];
extern u16 const gFarmhouseMirrorTilemapLayer0[];
extern u16 const gFarmhouseClockTilemapLayer1[];
extern u16 const gMapFarmhouseBathroomDoorOpenTilemap[];
extern u16 const gMapFarmhouseBathroomDoorClosedTilemap[];
extern u16 const gCoopMayonnaiseMakerTilemapLayer0[];
extern u16 const gCoopMayonnaiseMakerTilemapLayer1[];
extern u16 const gBarnYarnMakerTilemapLayer0[];
extern u16 const gBarnYarnMakerTilemapLayer1[];
extern u16 const gBarnCheeseMakerTilemapLayer0[];
extern u16 const gBarnCheeseMakerTilemapLayer1[];
extern u16 const gBarnFeedTroughTilemapLayer1[];
extern u16 const gCoopFeedTroughTilemapLayer1[];
extern u16 const gTownCottageExteriorTilemapLayer0[];
extern u16 const gTownCottageExteriorTilemapLayer1[];
extern u16 const gTownCottageExteriorWinterTilemapLayer0[];
extern u16 const gTownCottageExteriorWinterTilemapLayer1[];
extern u16 const gBeachCottageExteriorTilemapLayer0[];
extern u16 const gBeachCottageExteriorTilemapLayer1[];
extern u16 const gBeachCottageExteriorWinterTilemapLayer0[];
extern u16 const gBeachCottageExteriorWinterTilemapLayer1[];
extern u16 const gMineralBeachParasolsTilemapLayer0[];
extern u16 const gMineralBeachParasolsTilemapLayer1[];
extern u16 const gMineralBeachParasolsTilemapLayer2[];
extern u16 const gMineralBeachFrisbeeCounterTilemapLayer0[];
extern u16 const gMineralBeachFrisbeeCounterTilemapLayer1[];
extern u16 const gMountainCottageExteriorTilemapLayer0[];
extern u16 const gMountainCottageExteriorTilemapLayer1[];
extern u16 const gMountainCottageExteriorTilemapLayer2[];
extern u16 const gMountainCottageExteriorWinterTilemapLayer0[];
extern u16 const gMountainCottageExteriorWinterTilemapLayer1[];
extern u16 const gMountainCottageExteriorWinterTilemapLayer2[];
extern u16 const gSupermarketRucksackDisplayTilemapLayer1[];
extern u16 const gSupermarketBlueFeatherDisplayTilemapLayer1[];
extern u16 const gSupermarketEmptyItemDisplayTilemap[];
extern u16 const gSupermarketSpringDisplayTilemapLayer1[];
extern u16 const gSupermarketSummerDisplayTilemapLayer1[];
extern u16 const gSupermarketFallDisplayTilemapLayer1[];
extern u16 const gInn2FVanCounterTilemapLayer0[];
extern u16 const gInn2FVanCounterTilemapLayer1[];
extern u16 const gMapAjaWineryMannaRoomDoorClosedTilemap[];
extern u16 const gMapAjaWineryMannaRoomDoorOpenTilemap[];
extern u16 const gMapInnBackRoomDoorClosedTilemap[];
extern u16 const gMapInnBackRoomDoorOpenTilemap[];
extern u16 const gMapInnDougRoomDoorClosedTilemap[];
extern u16 const gMapInnDougRoomDoorOpenTilemap[];
extern u16 const gMapInnAnnRoomDoorClosedTilemap[];
extern u16 const gMapInnAnnRoomDoorOpenTilemap[];
extern u16 const gMapInn2FEastDoorClosedTilemap[];
extern u16 const gMapInn2FEastDoorOpenTilemap[];
extern u16 const gMapInn2FWestDoorClosedTilemap[];
extern u16 const gMapInn2FWestDoorOpenTilemap[];
extern u16 const gMapClinicElliRoomDoorClosedTilemap[];
extern u16 const gMapClinicElliRoomDoorOpenTilemap[];
extern u16 const gMapClinicDoctorRoomDoorClosedTilemap[];
extern u16 const gMapClinicDoctorRoomDoorOpenTilemap[];
extern u16 const gMapChurchBackDoorClosedTilemap[];
extern u16 const gMapChurchBackDoorOpenTilemap[];
extern u16 const gMapChurchConfessionalDoorClosedTilemap[];
extern u16 const gMapChurchConfessionalDoorOpenTilemap[];
extern u16 const gMapSaibaraPrivateRoomDoorClosedTilemap[];
extern u16 const gMapSaibaraPrivateRoomDoorOpenTilemap[];
extern u16 const gMapSupermarketBackRoomDoorClosedTilemap[];
extern u16 const gMapSupermarketBackRoomDoorOpenTilemap[];
extern u16 const gMapHotSpringEntranceDoorClosedTilemap[];
extern u16 const gMapHotSpringEntranceDoorOpenTilemap[];
extern u16 const gMapHotSpringEntranceDoorWinterClosedTilemap[];
extern u16 const gMapHotSpringEntranceDoorWinterOpenTilemap[];
extern u16 const gCoopIncubatorTilemapLayer1[];


// Building variants are independent objects, not indexed runtime IDs.
FieldRenderRectDescriptor const gFarmHouseLevel0Patch = {
    0x08, 0x0D,
    { gFarmHouseLevel0PatchTilemapLayer0, gFarmHouseLevel0PatchTilemapLayer1, nullptr },
    gFarmHouseLevel0PatchTerrainAttributes,
    gFarmHouseLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel0WinterPatch = {
    0x08, 0x0C,
    { gFarmHouseLevel0WinterPatchTilemapLayer0, gFarmHouseLevel0WinterPatchTilemapLayer1, nullptr },
    gFarmHouseLevel0PatchTerrainAttributes,
    gFarmHouseLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel1Patch = {
    0x10, 0x0D,
    { gFarmHouseLevel1PatchTilemapLayer0, gFarmHouseLevel1PatchTilemapLayer1, nullptr },
    gFarmHouseLevel1PatchTerrainAttributes,
    gFarmHouseLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel1WinterPatch = {
    0x10, 0x0C,
    { gFarmHouseLevel1WinterPatchTilemapLayer0, gFarmHouseLevel1WinterPatchTilemapLayer1, nullptr },
    gFarmHouseLevel1PatchTerrainAttributes,
    gFarmHouseLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel2Patch = {
    0x18, 0x0D,
    { gFarmHouseLevel2PatchTilemapLayer0, gFarmHouseLevel2PatchTilemapLayer1, nullptr },
    gFarmHouseLevel2PatchTerrainAttributes,
    gFarmHouseLevel2PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gFarmHouseLevel2WinterPatch = {
    0x18, 0x0D,
    { gFarmHouseLevel2WinterPatchTilemapLayer0, gFarmHouseLevel2WinterPatchTilemapLayer1, nullptr },
    gFarmHouseLevel2PatchTerrainAttributes,
    gFarmHouseLevel2PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel0Patch = {
    0x0C, 0x0E,
    { gBarnLevel0PatchTilemapLayer0, gBarnLevel0PatchTilemapLayer1, nullptr },
    gBarnLevel0PatchTerrainAttributes,
    gBarnLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel0WinterPatch = {
    0x0C, 0x0D,
    { gBarnLevel0WinterPatchTilemapLayer0, gBarnLevel0WinterPatchTilemapLayer1, nullptr },
    gBarnLevel0PatchTerrainAttributes,
    gBarnLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel1Patch = {
    0x16, 0x0E,
    { gBarnLevel1PatchTilemapLayer0, gBarnLevel1PatchTilemapLayer1, nullptr },
    gBarnLevel1PatchTerrainAttributes,
    gBarnLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gBarnLevel1WinterPatch = {
    0x16, 0x0D,
    { gBarnLevel1WinterPatchTilemapLayer0, gBarnLevel1WinterPatchTilemapLayer1, nullptr },
    gBarnLevel1PatchTerrainAttributes,
    gBarnLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel0Patch = {
    0x09, 0x0E,
    { gCoopLevel0PatchTilemapLayer0, gCoopLevel0PatchTilemapLayer1, gCoopLevel0PatchTilemapLayer2 },
    gCoopLevel0PatchTerrainAttributes,
    gCoopLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel0WinterPatch = {
    0x09, 0x0D,
    { gCoopLevel0WinterPatchTilemapLayer0, gCoopLevel0WinterPatchTilemapLayer1, gCoopLevel0WinterPatchTilemapLayer2 },
    gCoopLevel0PatchTerrainAttributes,
    gCoopLevel0PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel1Patch = {
    0x11, 0x0E,
    { gCoopLevel1PatchTilemapLayer0, gCoopLevel1PatchTilemapLayer1, gCoopLevel1PatchTilemapLayer2 },
    gCoopLevel1PatchTerrainAttributes,
    gCoopLevel1PatchTerrainGrid[0],
};

FieldRenderRectDescriptor const gCoopLevel1WinterPatch = {
    0x11, 0x0D,
    { gCoopLevel1WinterPatchTilemapLayer0, gCoopLevel1WinterPatchTilemapLayer1, gCoopLevel1WinterPatchTilemapLayer2 },
    gCoopLevel1PatchTerrainAttributes,
    gCoopLevel1PatchTerrainGrid[0],
};

#include "data/maps/farmhouse/patches.inc"
#include "data/maps/chicken_coop/mayonnaise_maker_patch.inc"
#include "data/maps/barn/patches.inc"
#include "data/maps/chicken_coop/feed_trough_patch.inc"
#include "data/maps/mothers_hill_middle/frozen_lake_patch.inc"
#include "data/maps/south_side_town/cottage_patches.inc"
#include "data/maps/mineral_beach/patches.inc"
#include "data/maps/mothers_hill_middle/cottage_patches.inc"
#include "data/maps/supermarket/patches.inc"
#include "data/maps/inn_2f/van_counter_patch.inc"
#include "data/maps/aja_winery_2f/door_patches.inc"
#include "data/maps/inn_1f/door_patches.inc"
#include "data/maps/inn_back_room/door_patches.inc"
#include "data/maps/inn_2f/door_patches.inc"
#include "data/maps/mineral_clinic_2f/door_patches.inc"
#include "data/maps/church/door_patches.inc"
#include "data/maps/blacksmith/door_patches.inc"
#include "data/maps/supermarket/door_patches.inc"
#include "data/maps/mothers_hill_middle/hot_spring_door_patches.inc"
#include "data/maps/chicken_coop/incubator_patch.inc"
