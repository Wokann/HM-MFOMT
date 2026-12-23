#ifndef NPC_SCHEDULE_MAY_HH
#define NPC_SCHEDULE_MAY_HH

#include "npc_schedule.hh"

extern "C" u32 SelectMaySchedule(GameStateSaveImage const * context);

struct MayScheduleData
{
#include "generated/npcs/may.hh"
};

extern "C" MayScheduleData const gMayScheduleData;

#endif // NPC_SCHEDULE_MAY_HH
