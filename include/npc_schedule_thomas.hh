#ifndef NPC_SCHEDULE_THOMAS_HH
#define NPC_SCHEDULE_THOMAS_HH

#include "npc_schedule.hh"

extern "C" u32 SelectThomasSchedule(GameStateSaveImage const * context);

struct ThomasScheduleData
{
#include "generated/npcs/thomas.hh"
};

extern "C" ThomasScheduleData const gThomasScheduleData;

#endif // NPC_SCHEDULE_THOMAS_HH
