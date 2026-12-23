#ifndef NPC_SCHEDULE_VAN_HH
#define NPC_SCHEDULE_VAN_HH

#include "npc_schedule.hh"

extern "C" u32 IsVanWednesdayScheduleActive(GameStateSaveImage const * context);

struct VanScheduleData
{
#include "generated/npcs/van.hh"
};

extern "C" VanScheduleData const gVanScheduleData;

#endif // NPC_SCHEDULE_VAN_HH
