#ifndef NPC_SCHEDULE_ELLI_HH
#define NPC_SCHEDULE_ELLI_HH

#include "npc_schedule.hh"

extern "C" u32 SelectElliSchedule(GameStateSaveImage const * context);

struct ElliScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[4];
    Schedule table_storage[3];
    ScheduleEntry entries_0[3];
    ScheduleEntry entries_1[9];
    ScheduleEntry entries_2[1];
    PathInfo payload_storage[8];
    PathPointB points_0[2];
    PathPointA points_2[3];
    PathPointB points_3[2];
    PathPointA points_4[3];
    PathPointA points_6[3];
    PathPointA points_7[3];
};

extern "C" ElliScheduleData const gElliScheduleData;

#endif // NPC_SCHEDULE_ELLI_HH
