#ifndef NPC_SCHEDULE_WON_HH
#define NPC_SCHEDULE_WON_HH

#include "npc_schedule.hh"

extern "C" u32 SelectWonSchedule(GameStateSaveImage const * context);

struct WonScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[6];
    Schedule table_storage[5];
    ScheduleEntry entries_0[2];
    ScheduleEntry entries_1[2];
    ScheduleEntry entries_2[5];
    ScheduleEntry entries_3[2];
    ScheduleEntry entries_4[4];
    PathInfo payload_storage[7];
    PathPointB points_1[4];
    PathPointB points_2[4];
    PathPointA points_5[6];
    PathPointA points_6[5];
};

extern "C" WonScheduleData const gWonScheduleData;

#endif // NPC_SCHEDULE_WON_HH
