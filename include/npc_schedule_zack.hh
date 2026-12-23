#ifndef NPC_SCHEDULE_ZACK_HH
#define NPC_SCHEDULE_ZACK_HH

#include "npc_schedule.hh"

extern "C" u32 SelectZackSchedule(GameStateSaveImage const * context);

struct ZackScheduleData
{
#include "generated/npcs/zack.hh"
};

extern "C" ZackScheduleData const gZackScheduleData;

#endif // NPC_SCHEDULE_ZACK_HH
