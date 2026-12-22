#include "constants/calendar.h"
#include "constants/weather.h"
#include "npc_schedule_ann.hh"
#include "game_state.hh"

extern "C" u32 SelectAnnSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 6;
    if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
        return 0;
    if (season == SEASON_FALL && day == DAY_05)
        return 5;
    if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
        return 2;
    return 1;
}

extern "C" AnnScheduleData const gAnnScheduleData = {
    // descriptor
    { SelectAnnSchedule, ARRAY_COUNT(gAnnScheduleData.table_choices), gAnnScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gAnnScheduleData.table_storage[0], &gAnnScheduleData.table_storage[1], &gAnnScheduleData.table_storage[2], &gAnnScheduleData.table_storage[3], &gAnnScheduleData.table_storage[4], &gAnnScheduleData.table_storage[5],
    },
    // table_storage
    {
        { ARRAY_COUNT(gAnnScheduleData.entries_0), gAnnScheduleData.entries_0 },
        { ARRAY_COUNT(gAnnScheduleData.entries_1), gAnnScheduleData.entries_1 },
        { ARRAY_COUNT(gAnnScheduleData.entries_2), gAnnScheduleData.entries_2 },
        { ARRAY_COUNT(gAnnScheduleData.entries_3), gAnnScheduleData.entries_3 },
        { ARRAY_COUNT(gAnnScheduleData.entries_4), gAnnScheduleData.entries_4 },
        { ARRAY_COUNT(gAnnScheduleData.entries_5), gAnnScheduleData.entries_5 },
    },
    // entries_0
    {
        { 0, &gAnnScheduleData.payload_storage[1] },   /* 06:00 */
        { 60, &gAnnScheduleData.payload_storage[3] },  /* 07:00 */
        { 95, &gAnnScheduleData.payload_storage[4] },  /* 07:35 */
        { 107, &gAnnScheduleData.payload_storage[5] }, /* 07:47 */
        { 240, &gAnnScheduleData.payload_storage[6] }, /* 10:00 */
        { 253, &gAnnScheduleData.payload_storage[7] }, /* 10:13 */
        { 287, &gAnnScheduleData.payload_storage[2] }, /* 10:47 */
        { 420, &gAnnScheduleData.payload_storage[0] }, /* 13:00 */
        { 600, &gAnnScheduleData.payload_storage[2] }, /* 16:00 */
        { 780, &gAnnScheduleData.payload_storage[0] }, /* 19:00 */
        { 960, &gAnnScheduleData.payload_storage[1] }, /* 22:00 */
    },
    // entries_1
    {
        { 0, &gAnnScheduleData.payload_storage[1] },   /* 06:00 */
        { 240, &gAnnScheduleData.payload_storage[2] }, /* 10:00 */
        { 420, &gAnnScheduleData.payload_storage[0] }, /* 13:00 */
        { 600, &gAnnScheduleData.payload_storage[2] }, /* 16:00 */
        { 780, &gAnnScheduleData.payload_storage[0] }, /* 19:00 */
        { 960, &gAnnScheduleData.payload_storage[1] }, /* 22:00 */
    },
    // entries_2
    {
        { 0, &gAnnScheduleData.payload_storage[1] },   /* 06:00 */
        { 60, &gAnnScheduleData.payload_storage[3] },  /* 07:00 */
        { 95, &gAnnScheduleData.payload_storage[4] },  /* 07:35 */
        { 107, &gAnnScheduleData.payload_storage[5] }, /* 07:47 */
        { 240, &gAnnScheduleData.payload_storage[6] }, /* 10:00 */
        { 253, &gAnnScheduleData.payload_storage[7] }, /* 10:13 */
        { 287, &gAnnScheduleData.payload_storage[2] }, /* 10:47 */
        { 420, &gAnnScheduleData.payload_storage[0] }, /* 13:00 */
        { 600, &gAnnScheduleData.payload_storage[2] }, /* 16:00 */
        { 780, &gAnnScheduleData.payload_storage[0] }, /* 19:00 */
        { 960, &gAnnScheduleData.payload_storage[1] }, /* 22:00 */
    },
    // entries_3
    {
        { 0, &gAnnScheduleData.payload_storage[1] },   /* 06:00 */
        { 240, &gAnnScheduleData.payload_storage[2] }, /* 10:00 */
        { 420, &gAnnScheduleData.payload_storage[0] }, /* 13:00 */
        { 600, &gAnnScheduleData.payload_storage[2] }, /* 16:00 */
        { 780, &gAnnScheduleData.payload_storage[0] }, /* 19:00 */
        { 960, &gAnnScheduleData.payload_storage[1] }, /* 22:00 */
    },
    // entries_4
    {
        { 0, &gAnnScheduleData.payload_storage[1] },   /* 06:00 */
        { 240, &gAnnScheduleData.payload_storage[0] }, /* 10:00 */
        { 660, &gAnnScheduleData.payload_storage[1] }, /* 17:00 */
    },
    // entries_5
    {
        { 0, &gAnnScheduleData.payload_storage[1] }, /* 06:00 */
    },
    // payload_storage
    {
        { gAnnScheduleData.points_0, ARRAY_COUNT(gAnnScheduleData.points_0), 200, 83, 21, 0, 1 },
        { gAnnScheduleData.points_1, ARRAY_COUNT(gAnnScheduleData.points_1), 135, 96, 22, 0, 1 },
        { gAnnScheduleData.points_2, ARRAY_COUNT(gAnnScheduleData.points_2), 80, 88, 23, 0, 1 },
        { gAnnScheduleData.points_3, ARRAY_COUNT(gAnnScheduleData.points_3), 632, 488, 5, 0, 0 },
        { gAnnScheduleData.points_4, ARRAY_COUNT(gAnnScheduleData.points_4), 1200, 528, 0, 0, 0 },
        { nullptr, 0, 1032, 432, 0, 1, 0 },
        { gAnnScheduleData.points_6, ARRAY_COUNT(gAnnScheduleData.points_6), 1032, 432, 0, 0, 0 },
        { gAnnScheduleData.points_7, ARRAY_COUNT(gAnnScheduleData.points_7), 1260, 704, 5, 0, 0 },
    },
    // points_0
    {
        { 128, 2, 120, 2, 0 }, { 160, 2, 120, 0, 1 }, { 96, 2, 120, 2, 0 }, { 83, 2, 120, 1, 1 }, { 200, 2, 120, 3, 0 },
    },
    // points_1
    {
        { 200, 2, 120, 3, 0 },
        { 135, 2, 120, 2, 0 },
    },
    // points_2
    {
        { 176, 2, 120, 0, 1 },
        { 88, 2, 120, 1, 1 },
    },
    // points_3
    {
        { 2, 536, 1 },
        { 27, 1260, 0 },
        { 35, 736, 1 },
    },
    // points_4
    {
        { 1, 1176, 0 },
        { 2, 512, 1 },
        { 3, 1160, 0 },
        { 4, 496, 1 },
        { 5, 1144, 0 },
        { 6, 480, 1 },
        { 10, 1032, 0 },
        { 12, 432, 1 },
    },
    // points_6
    {
        { 2, 480, 1 },
        { 6, 1144, 0 },
        { 7, 496, 1 },
        { 8, 1160, 0 },
        { 9, 512, 1 },
        { 10, 1176, 0 },
        { 11, 528, 1 },
        { 13, 1216, 0 },
    },
    // points_7
    {
        { 7, 536, 1 },
        { 32, 632, 0 },
        { 34, 488, 1 },
    },
};
