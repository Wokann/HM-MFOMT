#ifndef NPC_SCHEDULE_CARTER_HH
#define NPC_SCHEDULE_CARTER_HH

#include "npc_schedule.hh"

extern "C" u32 SelectCarterSchedule(GameStateSaveImage const * context);

struct CarterScheduleData
{
#include "generated/npcs/carter.hh"
};

extern "C" CarterScheduleData const gCarterScheduleData;

#endif // NPC_SCHEDULE_CARTER_HH
