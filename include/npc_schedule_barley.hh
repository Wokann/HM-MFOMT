#ifndef NPC_SCHEDULE_BARLEY_HH
#define NPC_SCHEDULE_BARLEY_HH

#include "npc_schedule.hh"

extern "C" u32 SelectBarleySchedule(GameStateSaveImage const * context);

struct BarleyScheduleData
{
#include "generated/npcs/barley.hh"
};

extern "C" BarleyScheduleData const gBarleyScheduleData;

#endif // NPC_SCHEDULE_BARLEY_HH
