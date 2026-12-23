#ifndef NPC_SCHEDULE_ELLEN_HH
#define NPC_SCHEDULE_ELLEN_HH

#include "npc_schedule.hh"

extern "C" u32 SelectEllenSchedule(GameStateSaveImage const * context);

struct EllenScheduleData
{
#include "generated/npcs/ellen.hh"
};

extern "C" EllenScheduleData const gEllenScheduleData;

#endif // NPC_SCHEDULE_ELLEN_HH
