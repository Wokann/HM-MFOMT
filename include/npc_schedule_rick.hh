#ifndef NPC_SCHEDULE_RICK_HH
#define NPC_SCHEDULE_RICK_HH

#include "npc_schedule.hh"

extern "C" u32 SelectRickSchedule(GameStateSaveImage const * context);

struct RickScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[15];
    Schedule table_storage[14];
    ScheduleEntry entries_0[17];
    ScheduleEntry entries_1[9];
    ScheduleEntry entries_2[17];
    ScheduleEntry entries_3[1];
    ScheduleEntry entries_4[5];
    ScheduleEntry entries_5[4];
    ScheduleEntry entries_6[2];
    ScheduleEntry entries_7[12];
    ScheduleEntry entries_8[1];
    ScheduleEntry entries_9[2];
    ScheduleEntry entries_10[2];
    ScheduleEntry entries_11[16];
    ScheduleEntry entries_12[9];
    ScheduleEntry entries_13[14];
    PathInfo payload_storage[33];
    PathPointA points_2[5];
    PathPointA points_4[5];
    PathPointA points_5[5];
    PathPointA points_6[7];
    PathPointA points_7[3];
    PathPointA points_9[3];
    PathPointA points_10[7];
    PathPointA points_11[2];
    PathPointB points_12[2];
    PathPointA points_13[2];
    PathPointA points_14[7];
    PathPointA points_15[5];
    PathPointA points_17[5];
    PathPointA points_18[3];
    PathPointB points_19[4];
    PathPointA points_20[3];
    PathPointA points_21[5];
    PathPointA points_22[7];
    PathPointB points_23[4];
    PathPointB points_24[4];
    PathPointA points_28[1];
    PathPointA points_29[2];
    PathPointA points_30[2];
    PathPointA points_31[3];
    PathPointA points_32[5];
};

extern "C" RickScheduleData const gRickScheduleData;

#endif // NPC_SCHEDULE_RICK_HH
