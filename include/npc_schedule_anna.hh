#ifndef NPC_SCHEDULE_ANNA_HH
#define NPC_SCHEDULE_ANNA_HH

#include "npc_schedule.hh"

extern "C" u32 SelectAnnaSchedule(GameStateSaveImage const * context);

struct AnnaScheduleData
{
#include "generated/npcs/anna.hh"
};

extern "C" AnnaScheduleData const gAnnaScheduleData;

#endif // NPC_SCHEDULE_ANNA_HH
