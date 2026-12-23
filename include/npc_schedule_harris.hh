#ifndef NPC_SCHEDULE_HARRIS_HH
#define NPC_SCHEDULE_HARRIS_HH

#include "npc_schedule.hh"

extern "C" u32 SelectHarrisSchedule(GameStateSaveImage const * context);

struct HarrisScheduleData
{
#include "generated/npcs/harris.hh"
};

extern "C" HarrisScheduleData const gHarrisScheduleData;

#endif // NPC_SCHEDULE_HARRIS_HH
