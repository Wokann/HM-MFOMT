#include "npc_schedule_van.hh"

extern char const gVanScheduleBadAlloc[] = "bad_alloc";

extern "C" VanScheduleData const gVanScheduleData = {
    // descriptor
    {
        IsVanWednesdayScheduleActive,
        ARRAY_COUNT(gVanScheduleData.table_choices),
        gVanScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gVanScheduleData.table_storage[0],
    },
    // table_storage
    {
        { ARRAY_COUNT(gVanScheduleData.entries_0), gVanScheduleData.entries_0 },
    },
    // entries_0
    {
        { 0x00000000, &gVanScheduleData.payload_storage[0] },
    },
    // payload_storage
    {
        { nullptr, 0, 352, 248, 23, 2, false },
    },
};
