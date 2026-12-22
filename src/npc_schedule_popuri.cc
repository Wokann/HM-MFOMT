#include "constants/calendar.h"
#include "constants/weather.h"
#include "npc_schedule_popuri.hh"
#include "game_state.hh"

extern "C" u32 SelectPopuriSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.npcs.kai.GetRivalEventCount() > 4) {
        if (season != SEASON_SUMMER)
            return 0;
        if (static_cast<u8>(IsNpcScheduleDateListed(SEASON_SUMMER, day)))
            return 8;
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 10;
        return 9;
    }
    if (season == SEASON_FALL && day == DAY_30
        && save.event_state.pumpkin_festival_popuri_treat_visit_state != 2)
        return 7;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 6;
    if (save.event_state.popuri_and_kai_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_SUNDAY) {
        if (season == SEASON_SUMMER)
            return 5;
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 4;
        return 3;
    }
    if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
        return 2;
    return 1;
}

extern "C" PopuriScheduleData const gPopuriScheduleData = {
    // descriptor
    { SelectPopuriSchedule, ARRAY_COUNT(gPopuriScheduleData.table_choices), gPopuriScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gPopuriScheduleData.table_storage[0], &gPopuriScheduleData.table_storage[1], &gPopuriScheduleData.table_storage[2], &gPopuriScheduleData.table_storage[3], &gPopuriScheduleData.table_storage[4], &gPopuriScheduleData.table_storage[5], &gPopuriScheduleData.table_storage[6], &gPopuriScheduleData.table_storage[7], &gPopuriScheduleData.table_storage[8], &gPopuriScheduleData.table_storage[9],
    },
    // table_storage
    {
        { ARRAY_COUNT(gPopuriScheduleData.entries_0), gPopuriScheduleData.entries_0 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_1), gPopuriScheduleData.entries_1 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_2), gPopuriScheduleData.entries_2 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_3), gPopuriScheduleData.entries_3 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_4), gPopuriScheduleData.entries_4 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_5), gPopuriScheduleData.entries_5 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_6), gPopuriScheduleData.entries_6 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_7), gPopuriScheduleData.entries_7 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_8), gPopuriScheduleData.entries_8 },
        { ARRAY_COUNT(gPopuriScheduleData.entries_9), gPopuriScheduleData.entries_9 },
    },
    // entries_0
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },   /* 06:00 */
        { 60, &gPopuriScheduleData.payload_storage[1] },  /* 07:00 */
        { 98, &gPopuriScheduleData.payload_storage[2] },  /* 07:38 */
        { 113, &gPopuriScheduleData.payload_storage[3] }, /* 07:53 */
        { 240, &gPopuriScheduleData.payload_storage[4] }, /* 10:00 */
        { 256, &gPopuriScheduleData.payload_storage[5] }, /* 10:16 */
        { 293, &gPopuriScheduleData.payload_storage[0] }, /* 10:53 */
        { 780, &gPopuriScheduleData.payload_storage[6] }, /* 19:00 */
    },
    // entries_1
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },   /* 06:00 */
        { 780, &gPopuriScheduleData.payload_storage[6] }, /* 19:00 */
    },
    // entries_2
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },    /* 06:00 */
        { 180, &gPopuriScheduleData.payload_storage[7] },  /* 09:00 */
        { 227, &gPopuriScheduleData.payload_storage[8] },  /* 09:47 */
        { 251, &gPopuriScheduleData.payload_storage[9] },  /* 10:11 */
        { 421, &gPopuriScheduleData.payload_storage[10] }, /* 13:01 */
        { 446, &gPopuriScheduleData.payload_storage[11] }, /* 13:26 */
        { 462, &gPopuriScheduleData.payload_storage[12] }, /* 13:42 */
        { 600, &gPopuriScheduleData.payload_storage[13] }, /* 16:00 */
        { 608, &gPopuriScheduleData.payload_storage[14] }, /* 16:08 */
        { 655, &gPopuriScheduleData.payload_storage[0] },  /* 16:55 */
        { 780, &gPopuriScheduleData.payload_storage[6] },  /* 19:00 */
    },
    // entries_3
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },    /* 06:00 */
        { 180, &gPopuriScheduleData.payload_storage[7] },  /* 09:00 */
        { 227, &gPopuriScheduleData.payload_storage[8] },  /* 09:47 */
        { 251, &gPopuriScheduleData.payload_storage[9] },  /* 10:11 */
        { 600, &gPopuriScheduleData.payload_storage[10] }, /* 16:00 */
        { 625, &gPopuriScheduleData.payload_storage[14] }, /* 16:25 */
        { 672, &gPopuriScheduleData.payload_storage[0] },  /* 17:12 */
        { 780, &gPopuriScheduleData.payload_storage[6] },  /* 19:00 */
    },
    // entries_4
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },    /* 06:00 */
        { 420, &gPopuriScheduleData.payload_storage[7] },  /* 13:00 */
        { 467, &gPopuriScheduleData.payload_storage[15] }, /* 13:47 */
        { 486, &gPopuriScheduleData.payload_storage[16] }, /* 14:06 */
        { 600, &gPopuriScheduleData.payload_storage[17] }, /* 16:00 */
        { 620, &gPopuriScheduleData.payload_storage[14] }, /* 16:20 */
        { 667, &gPopuriScheduleData.payload_storage[0] },  /* 17:07 */
        { 780, &gPopuriScheduleData.payload_storage[6] },  /* 19:00 */
    },
    // entries_5
    {
        { 0, &gPopuriScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_6
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },    /* 06:00 */
        { 240, &gPopuriScheduleData.payload_storage[20] }, /* 10:00 */
        { 250, &gPopuriScheduleData.payload_storage[18] }, /* 10:10 */
        { 300, &gPopuriScheduleData.payload_storage[19] }, /* 11:00 */
        { 310, &gPopuriScheduleData.payload_storage[0] },  /* 11:10 */
    },
    // entries_7
    {
        { 0, &gPopuriScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_8
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gPopuriScheduleData.payload_storage[7] },  /* 08:00 */
        { 167, &gPopuriScheduleData.payload_storage[15] }, /* 08:47 */
        { 186, &gPopuriScheduleData.payload_storage[16] }, /* 09:06 */
        { 240, &gPopuriScheduleData.payload_storage[17] }, /* 10:00 */
        { 260, &gPopuriScheduleData.payload_storage[14] }, /* 10:20 */
        { 307, &gPopuriScheduleData.payload_storage[0] },  /* 11:07 */
        { 780, &gPopuriScheduleData.payload_storage[6] },  /* 19:00 */
    },
    // entries_9
    {
        { 0, &gPopuriScheduleData.payload_storage[0] },   /* 06:00 */
        { 780, &gPopuriScheduleData.payload_storage[6] }, /* 19:00 */
    },
    // payload_storage
    {
        { gPopuriScheduleData.points_0, ARRAY_COUNT(gPopuriScheduleData.points_0), 168, 104, 10, 0, 1 },
        { gPopuriScheduleData.points_1, ARRAY_COUNT(gPopuriScheduleData.points_1), 572, 227, 7, 0, 0 },
        { gPopuriScheduleData.points_2, ARRAY_COUNT(gPopuriScheduleData.points_2), 1200, 528, 0, 0, 0 },
        { gPopuriScheduleData.points_3, ARRAY_COUNT(gPopuriScheduleData.points_3), 984, 416, 0, 0, 1 },
        { gPopuriScheduleData.points_4, ARRAY_COUNT(gPopuriScheduleData.points_4), 984, 416, 0, 0, 0 },
        { gPopuriScheduleData.points_5, ARRAY_COUNT(gPopuriScheduleData.points_5), 812, 512, 7, 0, 0 },
        { gPopuriScheduleData.points_6, ARRAY_COUNT(gPopuriScheduleData.points_6), 168, 72, 11, 0, 1 },
        { gPopuriScheduleData.points_7, ARRAY_COUNT(gPopuriScheduleData.points_7), 572, 227, 7, 0, 0 },
        { gPopuriScheduleData.points_8, ARRAY_COUNT(gPopuriScheduleData.points_8), 1260, 704, 5, 0, 0 },
        { gPopuriScheduleData.points_9, ARRAY_COUNT(gPopuriScheduleData.points_9), 248, 88, 12, 0, 1 },
        { gPopuriScheduleData.points_10, ARRAY_COUNT(gPopuriScheduleData.points_10), 1232, 156, 5, 0, 0 },
        { gPopuriScheduleData.points_11, ARRAY_COUNT(gPopuriScheduleData.points_11), 220, 0, 6, 0, 0 },
        { gPopuriScheduleData.points_12, ARRAY_COUNT(gPopuriScheduleData.points_12), 280, 352, 6, 0, 1 },
        { gPopuriScheduleData.points_13, ARRAY_COUNT(gPopuriScheduleData.points_13), 280, 352, 6, 0, 0 },
        { gPopuriScheduleData.points_14, ARRAY_COUNT(gPopuriScheduleData.points_14), 1272, 0, 7, 0, 0 },
        { gPopuriScheduleData.points_15, ARRAY_COUNT(gPopuriScheduleData.points_15), 0, 280, 1, 0, 0 },
        { nullptr, 0, 256, 232, 1, 3, 0 },
        { gPopuriScheduleData.points_17, ARRAY_COUNT(gPopuriScheduleData.points_17), 256, 232, 1, 0, 0 },
        { nullptr, 0, 228, 145, 2, 1, 0 },
        { gPopuriScheduleData.points_19, ARRAY_COUNT(gPopuriScheduleData.points_19), 228, 145, 2, 0, 0 },
        { gPopuriScheduleData.points_20, ARRAY_COUNT(gPopuriScheduleData.points_20), 340, 0, 2, 0, 0 },
    },
    // points_0
    {
        { 224, 2, 120, 3, 0 },
        { 168, 2, 120, 2, 0 },
    },
    // points_1
    {
        { 1, 248, 1 }, { 5, 472, 0 }, { 9, 152, 1 }, { 23, 812, 0 }, { 38, 544, 1 },
    },
    // points_2
    {
        { 1, 1176, 0 },
        { 2, 512, 1 },
        { 3, 1160, 0 },
        { 4, 496, 1 },
        { 5, 1144, 0 },
        { 6, 480, 1 },
        { 12, 984, 0 },
        { 15, 416, 1 },
    },
    // points_3
    {
        { 944, 2, 0, 0, 0 }, { 374, 2, 120, 3, 1 }, { 416, 2, 0, 0, 1 }, { 984, 2, 120, 1, 0 },
    },
    // points_4
    {
        { 3, 480, 1 },
        { 9, 1144, 0 },
        { 10, 496, 1 },
        { 11, 1160, 0 },
        { 12, 512, 1 },
        { 13, 1176, 0 },
        { 14, 528, 1 },
        { 16, 1216, 0 },
    },
    // points_5
    {
        { 14, 152, 1 }, { 28, 472, 0 }, { 32, 248, 1 }, { 36, 572, 0 }, { 37, 227, 1 },
    },
    // points_6
    {
        { 138, 2, 120, 1, 1 },
        { 72, 2, 120, 0, 1 },
    },
    // points_7
    {
        { 1, 248, 1 }, { 5, 472, 0 }, { 9, 152, 1 }, { 40, 1248, 0 }, { 41, 128, 1 }, { 42, 1272, 0 }, { 47, 0, 1 },
    },
    // points_8
    {
        { 19, 240, 1 }, { 20, 1248, 0 }, { 21, 216, 1 }, { 22, 1232, 0 }, { 24, 156, 1 },
    },
    // points_9
    {
        { 280, 2, 120, 3, 0 },
        { 248, 2, 120, 2, 0 },
    },
    // points_10
    {
        { 2, 216, 1 }, { 3, 1248, 0 }, { 4, 240, 1 }, { 5, 1260, 0 }, { 25, 736, 1 },
    },
    // points_11
    {
        { 14, 352, 1 },
        { 16, 280, 0 },
    },
    // points_12
    {
        { 344, 2, 120, 3, 0 },
        { 280, 2, 120, 2, 0 },
    },
    // points_13
    {
        { 3, 220, 0 },
        { 8, 480, 1 },
    },
    // points_14
    {
        { 5, 128, 1 }, { 6, 1248, 0 }, { 7, 152, 1 }, { 38, 472, 0 }, { 42, 248, 1 }, { 46, 572, 0 }, { 47, 227, 1 },
    },
    // points_15
    {
        { 3, 64, 0 }, { 6, 360, 1 }, { 8, 104, 0 }, { 13, 232, 1 }, { 19, 256, 0 },
    },
    // points_17
    {
        { 6, 104, 0 }, { 11, 360, 1 }, { 13, 64, 0 }, { 16, 280, 1 }, { 20, -16, 0 },
    },
    // points_19
    {
        { 4, 340, 0 },
        { 10, 0, 1 },
    },
    // points_20
    {
        { 6, 145, 1 },
        { 10, 228, 0 },
    },
};
