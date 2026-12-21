#ifndef NPC_SCHEDULE_ANN_HH
#define NPC_SCHEDULE_ANN_HH

#include "npc_schedule.hh"

extern "C" u32 SelectAnnSchedule(GameStateSaveImage const * context);

struct AnnScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[7];
    Schedule table_storage[6];
    ScheduleEntry entries_0[11];
    ScheduleEntry entries_1[6];
    ScheduleEntry entries_2[11];
    ScheduleEntry entries_3[6];
    ScheduleEntry entries_4[3];
    ScheduleEntry entries_5[1];
    PathInfo payload_storage[8];
    PathPointB points_0[5];
    PathPointB points_1[2];
    PathPointB points_2[2];
    PathPointA points_3[3];
    PathPointA points_4[8];
    PathPointA points_6[8];
    PathPointA points_7[3];
};

extern "C" AnnScheduleData const gAnnScheduleData;

#endif // NPC_SCHEDULE_ANN_HH
