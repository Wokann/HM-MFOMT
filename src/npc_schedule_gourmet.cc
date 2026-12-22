#include "constants/calendar.h"
#include "constants/entities.h"
#include "npc_schedule_gourmet.hh"
#include "game_state.hh"

extern "C" u32 SelectGourmetSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (season == SEASON_SPRING && day == DAY_22)
        return 1;
    if (spouse == ENTITY_GOURMET && (day == DAY_10 || day == DAY_20 || day == DAY_30))
        return 2;
    return 0;
}

extern "C" GourmetScheduleData const gGourmetScheduleData = {
    // descriptor
    { SelectGourmetSchedule, ARRAY_COUNT(gGourmetScheduleData.table_choices), gGourmetScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gGourmetScheduleData.table_storage[0], &gGourmetScheduleData.table_storage[1],
    },
    // table_storage
    {
        { ARRAY_COUNT(gGourmetScheduleData.entries_0), gGourmetScheduleData.entries_0 },
        { ARRAY_COUNT(gGourmetScheduleData.entries_1), gGourmetScheduleData.entries_1 },
    },
    // entries_0
    {
        { 0, &gGourmetScheduleData.payload_storage[3] },   /* 06:00 */
        { 720, &gGourmetScheduleData.payload_storage[0] }, /* 18:00 */
        { 840, &gGourmetScheduleData.payload_storage[3] }, /* 20:00 */
    },
    // entries_1
    {
        { 0, &gGourmetScheduleData.payload_storage[1] },   /* 06:00 */
        { 900, &gGourmetScheduleData.payload_storage[2] }, /* 21:00 */
    },
    // payload_storage
    {
        { nullptr, 0, 353, 68, 6, 0, 0 },
        { gGourmetScheduleData.points_1, ARRAY_COUNT(gGourmetScheduleData.points_1), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
    },
    // points_1
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
};
