#include "npc_schedule_child.hh"
#include "game_state.hh"

extern "C" u32 SelectChildSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    Child const * child = save.npcs.GetChild();
    if (child != nullptr) {
        if (child->GetAgeDays() <= 59)
            return 1;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 3;
        return 2;
    }
    return 0;
}

extern "C" ChildScheduleData const gChildScheduleData = {
    // descriptor
    { SelectChildSchedule, ARRAY_COUNT(gChildScheduleData.table_choices), gChildScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gChildScheduleData.table_storage[0], &gChildScheduleData.table_storage[1], &gChildScheduleData.table_storage[2],
    },
    // table_storage
    {
        { ARRAY_COUNT(gChildScheduleData.entries_0), gChildScheduleData.entries_0 },
        { ARRAY_COUNT(gChildScheduleData.entries_1), gChildScheduleData.entries_1 },
        { ARRAY_COUNT(gChildScheduleData.entries_2), gChildScheduleData.entries_2 },
    },
    // entries_0
    {
        { 0, &gChildScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_1
    {
        { 0, &gChildScheduleData.payload_storage[1] },   /* 06:00 */
        { 300, &gChildScheduleData.payload_storage[2] }, /* 11:00 */
        { 720, &gChildScheduleData.payload_storage[0] }, /* 18:00 */
    },
    // entries_2
    {
        { 0, &gChildScheduleData.payload_storage[1] },   /* 06:00 */
        { 180, &gChildScheduleData.payload_storage[0] }, /* 09:00 */
    },
    // payload_storage
    {
        { nullptr, 0, 416, -48, 29, 0, 0 },
        { gChildScheduleData.points_1, ARRAY_COUNT(gChildScheduleData.points_1), 352, 128, 29, 0, 1 },
        { gChildScheduleData.points_2, ARRAY_COUNT(gChildScheduleData.points_2), 56, 128, 29, 0, 1 },
    },
    // points_1
    {
        { 408, 2, 120, 3, 0 }, { 160, 2, 120, 0, 1 }, { 352, 2, 120, 2, 0 }, { 128, 2, 120, 1, 1 },
    },
    // points_2
    {
        { 160, 2, 120, 0, 1 }, { 104, 2, 120, 3, 0 }, { 128, 2, 120, 1, 1 }, { 56, 2, 120, 2, 0 },
    },
};
