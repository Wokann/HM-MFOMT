#ifndef NPC_SCHEDULE_CHILD_HH
#define NPC_SCHEDULE_CHILD_HH

#include "npc_schedule.hh"

extern "C" u32 SelectChildSchedule(GameStateSaveImage const * context);

struct ChildScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[4];
    Schedule table_storage[3];
    ScheduleEntry entries_0[1];
    ScheduleEntry entries_1[3];
    ScheduleEntry entries_2[2];
    PathInfo payload_storage[3];
    PathPointB points_1[4];
    PathPointB points_2[4];
};

extern "C" ChildScheduleData const gChildScheduleData;

#endif // NPC_SCHEDULE_CHILD_HH
