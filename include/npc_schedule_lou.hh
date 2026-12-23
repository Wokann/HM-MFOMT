#ifndef NPC_SCHEDULE_LOU_HH
#define NPC_SCHEDULE_LOU_HH

#include "npc_schedule.hh"

extern "C" u32 IsLouSundayScheduleActive(GameStateSaveImage const * context);

struct LouScheduleData
{
#include "generated/npcs/lou.hh"
};

extern "C" LouScheduleData const gLouScheduleData;

#endif // NPC_SCHEDULE_LOU_HH
