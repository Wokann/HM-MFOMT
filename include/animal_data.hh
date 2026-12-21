#ifndef ANIMAL_DATA_HH
#define ANIMAL_DATA_HH

#include "prelude.h"
#include "actor_movement.hh"


struct PACKED FarmHouseDrawTilePosition
{
    u8 x;
    u8 y;
};

struct FarmHouseEntityPosition
{
    i16 x;
    i16 y;
};

extern FarmHouseDrawTilePosition const gFarmHouseUpgradeDrawPositions[];
extern FarmHouseEntityPosition const gFarmHouseOriginalRelocationPositions[];
extern FarmHouseEntityPosition const gFarmHouseFirstExtensionRelocationPositions[];
extern FarmHouseEntityPosition const gFarmHouseSecondExtensionRelocationPositions[];

extern u32 const gWorldSubminuteTickEntitySlots[];
extern u32 const gWorldMinuteTickEntitySlots[];
extern u8 const gHammerPowerByChargeLevel[];
extern u8 const gAxePowerByChargeLevel[];



#endif // ANIMAL_DATA_HH
