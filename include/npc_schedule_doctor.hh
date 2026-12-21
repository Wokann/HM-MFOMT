#ifndef NPC_SCHEDULE_DOCTOR_HH
#define NPC_SCHEDULE_DOCTOR_HH

#include "npc_schedule.hh"

extern "C" u32 SelectDoctorSchedule(GameStateSaveImage const * context);

struct DoctorScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[14];
    Schedule table_storage[13];
    ScheduleEntry entries_0[5];
    ScheduleEntry entries_1[4];
    ScheduleEntry entries_2[2];
    ScheduleEntry entries_3[1];
    ScheduleEntry entries_4[2];
    ScheduleEntry entries_5[1];
    ScheduleEntry entries_6[2];
    ScheduleEntry entries_7[11];
    ScheduleEntry entries_8[12];
    ScheduleEntry entries_9[8];
    ScheduleEntry entries_10[10];
    ScheduleEntry entries_11[12];
    ScheduleEntry entries_12[3];
    PathInfo payload_storage[25];
    PathPointB points_0[4];
    PathPointA points_2[5];
    PathPointA points_3[16];
    PathPointB points_4[4];
    PathPointA points_5[16];
    PathPointA points_6[5];
    PathPointA points_7[3];
    PathPointA points_9[3];
    PathPointA points_10[3];
    PathPointA points_12[3];
    PathPointB points_13[4];
    PathPointB points_14[4];
    PathPointA points_18[2];
    PathPointA points_19[5];
    PathPointA points_20[5];
    PathPointA points_21[1];
    PathPointA points_22[1];
    PathPointA points_23[5];
    PathPointA points_24[5];
};

extern "C" DoctorScheduleData const gDoctorScheduleData;

#endif // NPC_SCHEDULE_DOCTOR_HH
