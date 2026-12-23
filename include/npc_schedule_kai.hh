#ifndef NPC_SCHEDULE_KAI_HH
#define NPC_SCHEDULE_KAI_HH

#include "npc_schedule.hh"

extern "C" u32 SelectKaiSchedule(GameStateSaveImage const * context);

struct KaiScheduleData
{
#include "generated/npcs/kai.hh"
};

extern "C" KaiScheduleData const gKaiScheduleData;

#endif // NPC_SCHEDULE_KAI_HH
