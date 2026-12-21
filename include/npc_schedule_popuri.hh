#ifndef NPC_SCHEDULE_POPURI_HH
#define NPC_SCHEDULE_POPURI_HH

#include "npc_schedule.hh"

extern "C" u32 SelectPopuriSchedule(GameStateSaveImage const * context);

struct PopuriScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[11];
    Schedule table_storage[10];
    ScheduleEntry entries_0[8];
    ScheduleEntry entries_1[2];
    ScheduleEntry entries_2[11];
    ScheduleEntry entries_3[8];
    ScheduleEntry entries_4[8];
    ScheduleEntry entries_5[1];
    ScheduleEntry entries_6[5];
    ScheduleEntry entries_7[1];
    ScheduleEntry entries_8[8];
    ScheduleEntry entries_9[2];
    PathInfo payload_storage[21];
    PathPointB points_0[2];
    PathPointA points_1[5];
    PathPointA points_2[8];
    PathPointB points_3[4];
    PathPointA points_4[8];
    PathPointA points_5[5];
    PathPointB points_6[2];
    PathPointA points_7[7];
    PathPointA points_8[5];
    PathPointB points_9[2];
    PathPointA points_10[5];
    PathPointA points_11[2];
    PathPointB points_12[2];
    PathPointA points_13[2];
    PathPointA points_14[7];
    PathPointA points_15[5];
    PathPointA points_17[5];
    PathPointA points_19[2];
    PathPointA points_20[2];
};

extern "C" PopuriScheduleData const gPopuriScheduleData;

#endif // NPC_SCHEDULE_POPURI_HH
