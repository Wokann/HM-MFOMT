#ifndef NPC_SCHEDULE_SAIBARA_HH
#define NPC_SCHEDULE_SAIBARA_HH

#include "npc_schedule.hh"

extern "C" u32 SelectSaibaraSchedule(GameStateSaveImage const * context);

struct SaibaraScheduleData
{
#include "generated/npcs/saibara.hh"
};

extern "C" SaibaraScheduleData const gSaibaraScheduleData;

#endif // NPC_SCHEDULE_SAIBARA_HH
