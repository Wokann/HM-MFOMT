#include "records_screen.hh"

#include FOMT_TEXT_INCLUDE(records_screen.cc)

// Records-screen callers select entries from this two-word resource table.
// Every row points to a raw 16x16 4bpp icon and its immediately associated
// sixteen-colour BGR555 palette.  The physical resource order remains in ROM
// order; this table is the runtime presentation order.
RecordsScreenTaskResourcePair const gRecordsScreenMinigameTaskResources[] = {
    { gRecordsMinigameTask00Tiles, gRecordsMinigameTask00Palette },
    { gRecordsMinigameTask02Tiles, gRecordsMinigameTask02Palette },
    { gRecordsMinigameTask03Tiles, gRecordsMinigameTask03Palette },
    { gRecordsMinigameTask04Tiles, gRecordsMinigameTask04Palette },
    { gRecordsMinigameTask05Tiles, gRecordsMinigameTask05Palette },
    { gRecordsMinigameTask06Tiles, gRecordsMinigameTask06Palette },
    { gRecordsMinigameTask01Tiles, gRecordsMinigameTask01Palette },
};
