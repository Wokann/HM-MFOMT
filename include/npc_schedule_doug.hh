#ifndef NPC_SCHEDULE_DOUG_HH
#define NPC_SCHEDULE_DOUG_HH

#include "npc_schedule.hh"

extern "C" u32 SelectDougSchedule(GameStateSaveImage const * context);

struct DougScheduleData
{
#include "generated/npcs/doug.hh"
};

extern "C" DougScheduleData const gDougScheduleData;

#endif // NPC_SCHEDULE_DOUG_HH
