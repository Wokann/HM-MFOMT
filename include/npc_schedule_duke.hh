#ifndef NPC_SCHEDULE_DUKE_HH
#define NPC_SCHEDULE_DUKE_HH

#include "npc_schedule.hh"

extern "C" u32 SelectDukeSchedule(GameStateSaveImage const * context);

struct DukeScheduleData
{
#include "generated/npcs/duke.hh"
};

extern "C" DukeScheduleData const gDukeScheduleData;

#endif // NPC_SCHEDULE_DUKE_HH
