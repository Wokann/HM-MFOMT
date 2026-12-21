#include "farm_map_screen.hh"

extern u8 const gFarmMapScreenDoghouseStylePalettes[3];
extern u8 const gFarmMapScreenMailboxStylePalettes[9];

extern char const gFarmMapScreenBadAlloc[] = "bad_alloc";

FarmMapScreenIndoorMarkerOrigin const gFarmMapScreenIndoorMarkerOrigins[] = {
    { 0x0078, 0x0010 },
    { 0x0048, 0x00D8 },
    { 0x00F8, 0x0010 },
    { 0x0178, 0x0010 },
};

u16 const gFarmMapScreenTileLookup[] = {
    0xF1E0, 0xF1E1, 0xE1E2, 0xC1E3, 0xE1E4, 0xC200, 0xF201,
    0xD204, 0xC202, 0xF203, 0xE220, 0xD223, 0xD221, 0xE224,
    0xE222, 0xF1E5, 0xE205, 0xC225, 0xC226, 0xF1E6, 0xB188,
    0xB185, 0xA180, 0xA184, 0xA181, 0xA182, 0xA183, 0xA1A4,
    0xA1A5, 0xA1C4, 0xA1C5, 0xA1A0, 0xA1A1, 0xA1C0, 0xA1C1,
    0xA1A2, 0xA1A3, 0xA1C2, 0xA1C3, 0x0000,
};

FarmMapScreenBuildingPreview const gFarmMapScreenFarmHousePreviews[] = {
    // The original ROM stores separate primary and alternate tiles even when their contents match.
    { { gFarmMapHouseLevel0PrimaryTilemap, gFarmMapHouseLevel0AlternateTilemap }, 0x000D, 0x0001, 0x04, 0x06, 0x0000 },
    { { gFarmMapHouseLevel1PrimaryTilemap, gFarmMapHouseLevel1AlternateTilemap }, 0x0009, 0x0001, 0x08, 0x06, 0x0000 },
    { { gFarmMapHouseLevel2PrimaryTilemap, gFarmMapHouseLevel2AlternateTilemap }, 0x0005, 0x0001, 0x0C, 0x07, 0x0000 },
};

FarmMapScreenBuildingPreview const gFarmMapScreenCoopPreviews[] = {
    { { gFarmMapCoopLevel0PrimaryTilemap, gFarmMapCoopLevel0AlternateTilemap }, 0x0007, 0x001A, 0x04, 0x06, 0x0000 },
    { { gFarmMapCoopLevel1PrimaryTilemap, gFarmMapCoopLevel1AlternateTilemap }, 0x0007, 0x001A, 0x08, 0x06, 0x0000 },
};

FarmMapScreenBuildingPreview const gFarmMapScreenBarnPreviews[] = {
    { { gFarmMapBarnLevel0PrimaryTilemap, gFarmMapBarnLevel0AlternateTilemap }, 0x001D, 0x0001, 0x06, 0x07, 0x0000 },
    { { gFarmMapBarnLevel1PrimaryTilemap, gFarmMapBarnLevel1AlternateTilemap }, 0x001D, 0x0001, 0x0B, 0x07, 0x0000 },
};

u8 const gFarmMapScreenDoghouseStylePalettes[] ALIGN(1) = {
    0x05, 0x06, 0x05,
};

u8 const gFarmMapScreenMailboxStylePalettes[] ALIGN(1) = {
    0x05, 0x06, 0x08,
    0x05, 0x01, 0x01,
    0x00, 0x00, 0x00,
};

extern char const gRecordsScreenBadAlloc[] = "bad_alloc";
