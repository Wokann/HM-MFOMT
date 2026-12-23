#ifndef NPC_SCHEDULE_GOTZ_HH
#define NPC_SCHEDULE_GOTZ_HH

#include "npc_schedule.hh"

extern "C" u32 SelectGotzSchedule(GameStateSaveImage const * context);

struct GotzScheduleData
{
#include "generated/npcs/gotz.hh"
};

extern "C" GotzScheduleData const gGotzScheduleData;

#endif // NPC_SCHEDULE_GOTZ_HH
