#ifndef NPC_SCHEDULE_RICK_HH
#define NPC_SCHEDULE_RICK_HH

#include "npc_schedule.hh"

extern "C" u32 SelectRickSchedule(GameStateSaveImage const * context);

struct RickScheduleData
{
#include "generated/npcs/rick.hh"
};

extern "C" RickScheduleData const gRickScheduleData;

#endif // NPC_SCHEDULE_RICK_HH
