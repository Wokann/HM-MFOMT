#ifndef NPC_SCHEDULE_ANN_HH
#define NPC_SCHEDULE_ANN_HH

#include "npc_schedule.hh"

extern "C" u32 SelectAnnSchedule(GameStateSaveImage const * context);

struct AnnScheduleData
{
#include "generated/npcs/ann.hh"
};

extern "C" AnnScheduleData const gAnnScheduleData;

#endif // NPC_SCHEDULE_ANN_HH
