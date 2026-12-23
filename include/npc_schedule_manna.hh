#ifndef NPC_SCHEDULE_MANNA_HH
#define NPC_SCHEDULE_MANNA_HH

#include "npc_schedule.hh"

extern "C" u32 SelectMannaSchedule(GameStateSaveImage const * context);

struct MannaScheduleData
{
#include "generated/npcs/manna.hh"
};

extern "C" MannaScheduleData const gMannaScheduleData;

#endif // NPC_SCHEDULE_MANNA_HH
