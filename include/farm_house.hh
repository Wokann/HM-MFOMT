#ifndef FARM_HOUSE_HH
#define FARM_HOUSE_HH

#include "constants/calendar.h"
#include "prelude.h"

struct FarmHouse
{
    FarmHouse();
    void DayUpdate(Season season);

    u32 unk_0000[0x22C / sizeof(u32)];
};

// PlacePlayerAtFarmhouseBed indexes this by the current house upgrade level.
extern u16 const gFarmHouseBedXPositions[3];

#endif // FARM_HOUSE_HH
