#ifndef NPC_SCHEDULE_GOURMET_HH
#define NPC_SCHEDULE_GOURMET_HH

#include "npc_schedule.hh"

extern "C" u32 SelectGourmetSchedule(GameStateSaveImage const * context);

struct GourmetScheduleData
{
#include "generated/npcs/gourmet.hh"
};

extern "C" GourmetScheduleData const gGourmetScheduleData;

#endif // NPC_SCHEDULE_GOURMET_HH
