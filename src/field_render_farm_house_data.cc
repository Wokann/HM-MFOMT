#include "field_render_farm_house_data.hh"
#include "map_terrain.hh"

#include "graphics/maps/tile_patch_frames.h"

extern u16 const gRoseSquareContestReceptionTilemapLayer0[];
extern u16 const gRoseSquareContestReceptionTilemapLayer1[];
extern u8 const gRoseSquareContestReceptionTilesLz[];
extern u16 const gRoseSquareContestReceptionPalette0[];
extern u16 const gRoseSquareCookingFestivalTilemapLayer0[];
extern u16 const gRoseSquareCookingFestivalTilemapLayer1[];
extern u8 const gRoseSquareCookingFestivalTilesLz[];
extern u16 const gRoseSquareCookingFestivalPalette0[];
extern u16 const gRoseSquareCookingFestivalPalette1[];
extern u16 const gRoseSquareNewYearsEveNoodlesTilemapLayer0[];
extern u16 const gRoseSquareNewYearsEveNoodlesTilemapLayer1[];
extern u8 const gRoseSquareNewYearsEveNoodlesTilesLz[];
extern u16 const gRoseSquareNewYearsEveNoodlesPalette0[];
extern u16 const gRoseSquareNewYearsEveNoodlesPalette1[];
extern u16 const gRoseSquareChickenFestivalTilemapLayer0[];
extern u16 const gRoseSquareChickenFestivalTilemapLayer1[];
extern u8 const gRoseSquareChickenFestivalTilesLz[];
extern u16 const gRoseSquareChickenFestivalPalette0[];
extern u16 const gRoseSquareHorseRaceTilemapLayer0[];
extern u16 const gRoseSquareHorseRaceTilemapLayer1[];
extern u8 const gRoseSquareHorseRaceTilesLz[];
extern u16 const gRoseSquareHorseRacePalette0[];
extern u16 const gRoseSquareRiceCakeFestivalTilemapLayer0[];
extern u16 const gRoseSquareRiceCakeFestivalTilemapLayer1[];
extern u8 const gRoseSquareRiceCakeFestivalTilesLz[];
extern u16 const gRoseSquareRiceCakeFestivalPalette0[];
extern u16 const gRoseSquareRiceCakeFestivalPalette1[];
extern u16 const gRoseSquareHarvestFestivalTilemapLayer0[];
extern u16 const gRoseSquareHarvestFestivalTilemapLayer1[];
extern u8 const gRoseSquareHarvestFestivalTilesLz[];
extern u16 const gRoseSquareHarvestFestivalPalette0[];

FarmHouseTilePatchDescriptor const gFarmMailboxStyleTilePatch = {
    0x0099, &gFarmMailboxStyleFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmWinterMailboxStyleTilePatch = {
    0x0099, &gFarmWinterMailboxStyleFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmDoghouseStyleTilePatch = {
    0x009F, &gFarmDoghouseStyleFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmWinterDoghouseStyleTilePatch = {
    0x009F, &gFarmWinterDoghouseStyleFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmHouseWindowStyleTilePatch = {
    0x00AB, &gFarmHouseWindowStyleFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmWinterHouseWindowStyleTilePatch = {
    0x00AB, &gFarmWinterHouseWindowStyleFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmhouseStockingTilePatch = {
    0x0000, &gFarmhouseStockingFrames.header,
};

FarmHouseTilePatchAnimationDescriptor const gFarmRiverTileAnimation = {
    { 0x003D, &gFarmRiverAnimationFrames.header }, 16,
};

FarmHouseTilePatchAnimationDescriptor const gFarmRiverWinterTileAnimation = {
    { 0x003D, &gFarmRiverWinterAnimationFrames.header }, 16,
};

FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankTileAnimation = {
    { 0x002F, &gFarmWestRiverbankAnimationFrames.header }, 8,
};

FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankWinterTileAnimation = {
    { 0x002F, &gFarmWestRiverbankWinterAnimationFrames.header }, 8,
};

FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositTilePatch = {
    0x0090, &gFarmShipmentBoxDepositFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositWinterTilePatch = {
    0x0090, &gFarmShipmentBoxDepositWinterFrames.header,
};

FarmHouseTilePatchDescriptor const gIndoorShipmentBoxDepositTilePatch = {
    0x0000, &gIndoorShipmentBoxDepositFrames.header,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverTileAnimation = {
    { 0x0000, &gSouthTownRiverAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformTileAnimation = {
    { 0x0010, &gSouthTownRiversidePlatformAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverWinterTileAnimation = {
    { 0x0000, &gSouthTownRiverWinterAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformWinterTileAnimation = {
    { 0x0010, &gSouthTownRiversidePlatformWinterAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceTileAnimation = {
    { 0x0025, &gMothersHillWaterSurfaceAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallTileAnimation = {
    { 0x0010, &gMothersHillWaterfallAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringTileAnimation = {
    { 0x0039, &gMothersHillHotSpringAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceWinterTileAnimation = {
    { 0x0025, &gMothersHillWaterSurfaceWinterAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallWinterTileAnimation = {
    { 0x0010, &gMothersHillWaterfallWinterAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringWinterTileAnimation = {
    { 0x0039, &gMothersHillHotSpringWinterAnimationFrames.header }, 10,
};

FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfTileAnimation = {
    { 0x0000, &gMineralBeachSurfAnimationFrames.header }, 30,
};

FarmHouseTilePatchAnimationDescriptor const gChurchSideWallTileAnimation = {
    { 0x001E, &gChurchSideWallAnimationFrames.header }, 7,
};

FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfWinterTileAnimation = {
    { 0x0000, &gMineralBeachSurfWinterAnimationFrames.header }, 30,
};

FarmHouseTilePatchAnimationDescriptor const gLakeMineEntranceWaterTileAnimation = {
    { 0x0000, &gLakeMineEntranceWaterAnimationFrames.header }, 10,
};

#include "generated/maps/rose_square/scenes/festivals.inc"

FarmHouseTilePatchAnimationDescriptor const gRoseSquareHarvestFestivalSoupAnimation = {
    { 0x0200, &gRoseSquareHarvestFestivalSoupFrames.header }, 12,
};

FarmHouseTilePatchAnimationDescriptor const gRoseSquareHarvestFestivalFireAnimation = {
    { 0x0212, &gRoseSquareHarvestFestivalFireFrames.header }, 8,
};
