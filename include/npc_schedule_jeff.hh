#ifndef NPC_SCHEDULE_JEFF_HH
#define NPC_SCHEDULE_JEFF_HH

#include "npc_schedule.hh"

extern "C" u32 SelectJeffSchedule(GameStateSaveImage const * context);

struct JeffScheduleData
{
#include "generated/npcs/jeff.hh"
};

extern "C" JeffScheduleData const gJeffScheduleData;

#endif // NPC_SCHEDULE_JEFF_HH
