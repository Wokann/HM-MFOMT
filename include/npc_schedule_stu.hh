#ifndef NPC_SCHEDULE_STU_HH
#define NPC_SCHEDULE_STU_HH

#include "npc_schedule.hh"

extern "C" u32 SelectStuSchedule(GameStateSaveImage const * context);

struct StuScheduleData
{
#include "generated/npcs/stu.hh"
};

extern "C" StuScheduleData const gStuScheduleData;

#endif // NPC_SCHEDULE_STU_HH
