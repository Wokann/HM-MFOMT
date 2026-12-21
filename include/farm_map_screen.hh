#ifndef FARM_MAP_SCREEN_HH
#define FARM_MAP_SCREEN_HH

#include "prelude.h"

struct FarmMapScreenIndoorMarkerOrigin
{
    u16 x;
    u16 y;
};

struct FarmMapScreenBuildingPreview
{
    u16 const * tilemaps[2]; // Regular and winter previews.
    u16 x;
    u16 y;
    u8 width;
    u8 height;
    u16 unused;
};

extern u16 const gFarmMapCoopLevel1PrimaryTilemap[];
extern u16 const gFarmMapCoopLevel0PrimaryTilemap[];
extern u16 const gFarmMapHouseLevel2PrimaryTilemap[];
extern u16 const gFarmMapHouseLevel1PrimaryTilemap[];
extern u16 const gFarmMapHouseLevel0PrimaryTilemap[];
extern u16 const gFarmMapBarnLevel1PrimaryTilemap[];
extern u16 const gFarmMapBarnLevel0PrimaryTilemap[];
extern u16 const gFarmMapCoopLevel1AlternateTilemap[];
extern u16 const gFarmMapCoopLevel0AlternateTilemap[];
extern u16 const gFarmMapHouseLevel2AlternateTilemap[];
extern u16 const gFarmMapHouseLevel1AlternateTilemap[];
extern u16 const gFarmMapHouseLevel0AlternateTilemap[];
extern u16 const gFarmMapBarnLevel1AlternateTilemap[];
extern u16 const gFarmMapBarnLevel0AlternateTilemap[];

extern FarmMapScreenIndoorMarkerOrigin const gFarmMapScreenIndoorMarkerOrigins[];
extern u16 const gFarmMapScreenTileLookup[];
extern FarmMapScreenBuildingPreview const gFarmMapScreenFarmHousePreviews[];
extern FarmMapScreenBuildingPreview const gFarmMapScreenCoopPreviews[];
extern FarmMapScreenBuildingPreview const gFarmMapScreenBarnPreviews[];

#endif // FARM_MAP_SCREEN_HH
