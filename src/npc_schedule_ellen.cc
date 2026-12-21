#include "npc_schedule_ellen.hh"

extern char const gEllenScheduleBadAlloc[] = "bad_alloc";

extern "C" EllenScheduleData const gEllenScheduleData = {
    { SelectEllenSchedule, ARRAY_COUNT(gEllenScheduleData.table_choices), gEllenScheduleData.table_choices },
    {
            nullptr,
            &gEllenScheduleData.table_storage[0],
            &gEllenScheduleData.table_storage[1],
        },
    {
        { ARRAY_COUNT(gEllenScheduleData.entries_0), gEllenScheduleData.entries_0 },
        { ARRAY_COUNT(gEllenScheduleData.entries_1), gEllenScheduleData.entries_1 },
    },
    { { 0, &gEllenScheduleData.payload } },
    { { 0, &gEllenScheduleData.payload } },
    { nullptr, 0, 128, 96, 14, 0, false },
};
