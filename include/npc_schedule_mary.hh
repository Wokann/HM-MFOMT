#ifndef NPC_SCHEDULE_MARY_HH
#define NPC_SCHEDULE_MARY_HH

#include "npc_schedule.hh"

extern "C" u32 SelectMarySchedule(GameStateSaveImage const * context);

struct MaryScheduleData
{
#include "generated/npcs/mary.hh"
};

extern "C" MaryScheduleData const gMaryScheduleData;

#endif // NPC_SCHEDULE_MARY_HH
