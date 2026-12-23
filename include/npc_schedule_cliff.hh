#ifndef NPC_SCHEDULE_CLIFF_HH
#define NPC_SCHEDULE_CLIFF_HH

#include "npc_schedule.hh"

extern "C" u32 SelectCliffSchedule(GameStateSaveImage const * context);

struct CliffScheduleData
{
#include "generated/npcs/cliff.hh"
};

extern "C" CliffScheduleData const gCliffScheduleData;

#endif // NPC_SCHEDULE_CLIFF_HH
