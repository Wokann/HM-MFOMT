#ifndef NPC_SCHEDULE_MARY_HH
#define NPC_SCHEDULE_MARY_HH

#include "npc_schedule.hh"

extern "C" u32 SelectMarySchedule(GameStateSaveImage const * context);

struct MaryScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[9];
    Schedule table_storage[8];
    ScheduleEntry entries_0[7];
    ScheduleEntry entries_1[12];
    ScheduleEntry entries_2[7];
    ScheduleEntry entries_3[7];
    ScheduleEntry entries_4[9];
    ScheduleEntry entries_5[9];
    ScheduleEntry entries_6[1];
    ScheduleEntry entries_7[1];
    PathInfo payload_storage[19];
    PathPointB points_0[2];
    PathPointB points_1[2];
    PathPointA points_2[3];
    PathPointA points_4[3];
    PathPointA points_5[5];
    PathPointA points_6[20];
    PathPointB points_7[2];
    PathPointA points_8[20];
    PathPointA points_9[5];
    PathPointA points_10[3];
    PathPointA points_12[3];
    PathPointA points_13[3];
    PathPointA points_15[3];
    PathPointA points_16[2];
    PathPointA points_18[2];
};

extern "C" MaryScheduleData const gMaryScheduleData;

#endif // NPC_SCHEDULE_MARY_HH
