#ifndef NPC_SCHEDULE_SASHA_HH
#define NPC_SCHEDULE_SASHA_HH

#include "npc_schedule.hh"

extern "C" u32 SelectSashaSchedule(GameStateSaveImage const * context);

struct SashaScheduleData
{
#include "generated/npcs/sasha.hh"
};

extern "C" SashaScheduleData const gSashaScheduleData;

#endif // NPC_SCHEDULE_SASHA_HH
