#ifndef NPC_SCHEDULE_POPURI_HH
#define NPC_SCHEDULE_POPURI_HH

#include "npc_schedule.hh"

extern "C" u32 SelectPopuriSchedule(GameStateSaveImage const * context);

struct PopuriScheduleData
{
#include "generated/npcs/popuri.hh"
};

extern "C" PopuriScheduleData const gPopuriScheduleData;

#endif // NPC_SCHEDULE_POPURI_HH
