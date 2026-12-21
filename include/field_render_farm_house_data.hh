#ifndef FIELD_RENDER_FARM_HOUSE_DATA_HH
#define FIELD_RENDER_FARM_HOUSE_DATA_HH

#include "field_render_rect_descriptors.hh"
#include "map_tile_patch_frame_header.h"

// QueueMapTilePatch reads the destination tile and source pointer from these
// records.  The two bytes after destination_tile are compiler alignment for
// the pointer, not an independently meaningful ROM field.
struct FarmHouseTilePatchDescriptor
{
    u16 destination_tile;
    MapTilePatchFrameHeader const * frames;
};

// Native timers compare elapsed updates against frame_duration at +0x08.
// The animation frame count comes from the frame header.
// Pointer alignment and tail alignment are natural structure padding.
struct FarmHouseTilePatchAnimationDescriptor
{
    FarmHouseTilePatchDescriptor patch;
    u16 frame_duration;
};


// Farm exterior style frames use the mailbox, doghouse and window style indices.
extern FarmHouseTilePatchDescriptor const gFarmMailboxStyleTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmWinterMailboxStyleTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmDoghouseStyleTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmWinterDoghouseStyleTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmHouseWindowStyleTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmWinterHouseWindowStyleTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmhouseStockingTilePatch;
extern FarmHouseTilePatchAnimationDescriptor const gFarmRiverTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gFarmRiverWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gFarmWestRiverbankWinterTileAnimation;
extern FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositTilePatch;
extern FarmHouseTilePatchDescriptor const gFarmShipmentBoxDepositWinterTilePatch;
extern FarmHouseTilePatchDescriptor const gIndoorShipmentBoxDepositTilePatch;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiverWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gSouthTownRiversidePlatformWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterSurfaceWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillWaterfallWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMothersHillHotSpringWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gChurchSideWallTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gMineralBeachSurfWinterTileAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gLakeMineEntranceWaterTileAnimation;

// The Harvest Festival updates the soup and fire tiles independently.
extern FarmHouseTilePatchAnimationDescriptor const gRoseSquareHarvestFestivalSoupAnimation;
extern FarmHouseTilePatchAnimationDescriptor const gRoseSquareHarvestFestivalFireAnimation;

// The map loader applies the rectangle, unpacks its background tiles, and
// copies palette banks for the selected background palette buffer.
struct FestivalMapVisual
{
    FieldRenderRectDescriptor tile_patch;
    u8 const * tiles_lz;
    u32 destination_tile;
    u16 const * palettes[2];
    u8 first_palette_bank; // One-based BG palette bank.
    u8 palette_bank_count;
};

extern FestivalMapVisual const gRoseSquareContestReceptionVisual;
extern FestivalMapVisual const gRoseSquareCookingFestivalVisual;
extern FestivalMapVisual const gRoseSquareNewYearsEveNoodlesVisual;
extern FestivalMapVisual const gRoseSquareChickenFestivalVisual;
extern FestivalMapVisual const gRoseSquareHorseRaceVisual;
extern FestivalMapVisual const gRoseSquareRiceCakeFestivalVisual;
extern FestivalMapVisual const gRoseSquareHarvestFestivalVisual;

#endif // FIELD_RENDER_FARM_HOUSE_DATA_HH
