#ifndef NPC_SCHEDULE_ELLI_HH
#define NPC_SCHEDULE_ELLI_HH

#include "npc_schedule.hh"

extern "C" u32 SelectElliSchedule(GameStateSaveImage const * context);

struct ElliScheduleData
{
#include "generated/npcs/elli.hh"
};

extern "C" ElliScheduleData const gElliScheduleData;

#endif // NPC_SCHEDULE_ELLI_HH
