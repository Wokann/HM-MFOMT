#ifndef NPC_SCHEDULE_LILLIA_HH
#define NPC_SCHEDULE_LILLIA_HH

#include "npc_schedule.hh"

extern "C" u32 SelectLilliaSchedule(GameStateSaveImage const * context);

struct LilliaScheduleData
{
#include "generated/npcs/lillia.hh"
};

extern "C" LilliaScheduleData const gLilliaScheduleData;

#endif // NPC_SCHEDULE_LILLIA_HH
