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

#include "generated/maps/farm/animations.inc"

FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositTilePatch = {
    0x0090, &gFarmShipmentBoxDepositFrames.header,
};

FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositWinterTilePatch = {
    0x0090, &gFarmShipmentBoxDepositWinterFrames.header,
};

FarmHouseTilePatchDescriptor const gIndoorShipmentBoxDepositTilePatch = {
    0x0000, &gIndoorShipmentBoxDepositFrames.header,
};

#include "generated/maps/animations.inc"

#include "generated/maps/rose_square/scenes/festivals.inc"

#include "generated/maps/rose_square/animations.inc"
