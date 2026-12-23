#ifndef NPC_SCHEDULE_CHILD_HH
#define NPC_SCHEDULE_CHILD_HH

#include "npc_schedule.hh"

extern "C" u32 SelectChildSchedule(GameStateSaveImage const * context);

struct ChildScheduleData
{
#include "generated/npcs/child.hh"
};

extern "C" ChildScheduleData const gChildScheduleData;

#endif // NPC_SCHEDULE_CHILD_HH
