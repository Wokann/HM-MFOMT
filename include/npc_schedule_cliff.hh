#ifndef NPC_SCHEDULE_CLIFF_HH
#define NPC_SCHEDULE_CLIFF_HH

#include "npc_schedule.hh"

extern "C" u32 SelectCliffSchedule(GameStateSaveImage const * context);

struct CliffScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[14];
    Schedule table_storage[13];
    ScheduleEntry entries_0[5];
    ScheduleEntry entries_1[9];
    ScheduleEntry entries_2[6];
    ScheduleEntry entries_3[1];
    ScheduleEntry entries_4[2];
    ScheduleEntry entries_5[5];
    ScheduleEntry entries_6[4];
    ScheduleEntry entries_7[2];
    ScheduleEntry entries_8[1];
    ScheduleEntry entries_9[2];
    ScheduleEntry entries_10[9];
    ScheduleEntry entries_11[12];
    ScheduleEntry entries_12[1];
    PathInfo payload_storage[24];
    PathPointA points_1[7];
    PathPointA points_3[5];
    PathPointA points_4[7];
    PathPointB points_5[2];
    PathPointA points_6[2];
    PathPointA points_8[8];
    PathPointA points_10[7];
    PathPointB points_12[4];
    PathPointB points_13[4];
    PathPointA points_17[2];
    PathPointA points_18[2];
    PathPointA points_19[5];
    PathPointA points_20[5];
    PathPointA points_21[1];
    PathPointA points_22[7];
    PathPointA points_23[5];
};

extern "C" CliffScheduleData const gCliffScheduleData;

#endif // NPC_SCHEDULE_CLIFF_HH
