#ifndef NPC_SCHEDULE_BASIL_HH
#define NPC_SCHEDULE_BASIL_HH

#include "npc_schedule.hh"

extern "C" u32 SelectBasilSchedule(GameStateSaveImage const * context);

struct BasilScheduleData
{
#include "generated/npcs/basil.hh"
};

extern "C" BasilScheduleData const gBasilScheduleData;

#endif // NPC_SCHEDULE_BASIL_HH
