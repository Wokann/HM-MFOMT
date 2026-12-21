#ifndef NPC_SCHEDULE_GOURMET_HH
#define NPC_SCHEDULE_GOURMET_HH

#include "npc_schedule.hh"

extern "C" u32 SelectGourmetSchedule(GameStateSaveImage const * context);

struct GourmetScheduleData
{
    ScheduleInfo descriptor;
    Schedule const * const table_choices[3];
    Schedule table_storage[2];
    ScheduleEntry entries_0[3];
    ScheduleEntry entries_1[2];
    PathInfo payload_storage[4];
    PathPointB points_1[4];
};

extern "C" GourmetScheduleData const gGourmetScheduleData;

#endif // NPC_SCHEDULE_GOURMET_HH
