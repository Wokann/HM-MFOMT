#ifndef NPC_SCHEDULE_KAI_HH
#define NPC_SCHEDULE_KAI_HH

#include "npc_schedule.hh"

extern "C" u32 SelectKaiSchedule(GameStateSaveImage const * context);

struct KaiScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[12];
    Schedule table_storage[11];
    ScheduleEntry entries_0[13];
    ScheduleEntry entries_1[7];
    ScheduleEntry entries_2[1];
    ScheduleEntry entries_3[1];
    ScheduleEntry entries_4[4];
    ScheduleEntry entries_5[1];
    ScheduleEntry entries_6[2];
    ScheduleEntry entries_7[2];
    ScheduleEntry entries_8[2];
    ScheduleEntry entries_9[8];
    ScheduleEntry entries_10[14];
    PathInfo payload_storage[18];
    PathPointA points_1[3];
    PathPointA points_2[6];
    PathPointA points_4[3];
    PathPointA points_6[3];
    PathPointA points_7[6];
    PathPointA points_8[3];
    PathPointA points_9[5];
    PathPointA points_11[5];
    PathPointB points_12[4];
    PathPointB points_13[4];
    PathPointA points_16[5];
    PathPointA points_17[5];
};

extern "C" KaiScheduleData const gKaiScheduleData;

#endif // NPC_SCHEDULE_KAI_HH
