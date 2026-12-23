#ifndef NPC_SCHEDULE_GRAY_HH
#define NPC_SCHEDULE_GRAY_HH

#include "npc_schedule.hh"

extern "C" u32 SelectGraySchedule(GameStateSaveImage const * context);

struct GrayScheduleData
{
#include "generated/npcs/gray.hh"
};

extern "C" GrayScheduleData const gGrayScheduleData;

#endif // NPC_SCHEDULE_GRAY_HH
