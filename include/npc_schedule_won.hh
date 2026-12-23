#ifndef NPC_SCHEDULE_WON_HH
#define NPC_SCHEDULE_WON_HH

#include "npc_schedule.hh"

extern "C" u32 SelectWonSchedule(GameStateSaveImage const * context);

struct WonScheduleData
{
#include "generated/npcs/won.hh"
};

extern "C" WonScheduleData const gWonScheduleData;

#endif // NPC_SCHEDULE_WON_HH
