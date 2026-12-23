#ifndef NPC_SCHEDULE_KAREN_HH
#define NPC_SCHEDULE_KAREN_HH

#include "npc_schedule.hh"

extern "C" u32 SelectKarenSchedule(GameStateSaveImage const * context);

struct KarenScheduleData
{
#include "generated/npcs/karen.hh"
};

extern "C" KarenScheduleData const gKarenScheduleData;

#endif // NPC_SCHEDULE_KAREN_HH
