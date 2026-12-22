#include "constants/calendar.h"
#include "constants/weather.h"
#include "npc_schedule_thomas.hh"
#include "game_state.hh"

extern "C" u32 SelectThomasSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if (season == SEASON_WINTER && day == DAY_02
        && save.event_state.thomas_random_item_request_event_state == 2
        && (u32)save.event_state.thomas_random_item_request_choice == 0)
    {
        if (save.event_state.thomas_random_item_request_delivery_state != 2)
            return 7;
        return 0;
    }
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 6;
    if (weekday == DAY_OF_WEEK_SATURDAY)
    {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 2;
        else
            return 3;
    }
    if (weekday == DAY_OF_WEEK_SUNDAY)
    {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 4;
        else
            return 5;
    }
    return 1;
}

extern "C" ThomasScheduleData const gThomasScheduleData = {
    // descriptor
    { SelectThomasSchedule, ARRAY_COUNT(gThomasScheduleData.table_choices), gThomasScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gThomasScheduleData.table_storage[0], &gThomasScheduleData.table_storage[1], &gThomasScheduleData.table_storage[2], &gThomasScheduleData.table_storage[3], &gThomasScheduleData.table_storage[4], &gThomasScheduleData.table_storage[5], &gThomasScheduleData.table_storage[6],
    },
    // table_storage
    {
        { ARRAY_COUNT(gThomasScheduleData.entries_0), gThomasScheduleData.entries_0 },
        { ARRAY_COUNT(gThomasScheduleData.entries_1), gThomasScheduleData.entries_1 },
        { ARRAY_COUNT(gThomasScheduleData.entries_2), gThomasScheduleData.entries_2 },
        { ARRAY_COUNT(gThomasScheduleData.entries_3), gThomasScheduleData.entries_3 },
        { ARRAY_COUNT(gThomasScheduleData.entries_4), gThomasScheduleData.entries_4 },
        { ARRAY_COUNT(gThomasScheduleData.entries_5), gThomasScheduleData.entries_5 },
        { ARRAY_COUNT(gThomasScheduleData.entries_6), gThomasScheduleData.entries_6 },
    },
    // entries_0
    {
        { 0, &gThomasScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_1
    {
        { 0, &gThomasScheduleData.payload_storage[0] },   /* 06:00 */
        { 63, &gThomasScheduleData.payload_storage[1] },  /* 07:03 */
        { 76, &gThomasScheduleData.payload_storage[2] },  /* 07:16 */
        { 246, &gThomasScheduleData.payload_storage[3] }, /* 10:06 */
        { 262, &gThomasScheduleData.payload_storage[4] }, /* 10:22 */
        { 425, &gThomasScheduleData.payload_storage[5] }, /* 13:05 */
        { 483, &gThomasScheduleData.payload_storage[6] }, /* 14:03 */
        { 489, &gThomasScheduleData.payload_storage[7] }, /* 14:09 */
        { 608, &gThomasScheduleData.payload_storage[8] }, /* 16:08 */
        { 614, &gThomasScheduleData.payload_storage[9] }, /* 16:14 */
        { 668, &gThomasScheduleData.payload_storage[0] }, /* 17:08 */
    },
    // entries_2
    {
        { 0, &gThomasScheduleData.payload_storage[0] },    /* 06:00 */
        { 63, &gThomasScheduleData.payload_storage[1] },   /* 07:03 */
        { 76, &gThomasScheduleData.payload_storage[2] },   /* 07:16 */
        { 244, &gThomasScheduleData.payload_storage[3] },  /* 10:04 */
        { 260, &gThomasScheduleData.payload_storage[4] },  /* 10:20 */
        { 420, &gThomasScheduleData.payload_storage[10] }, /* 13:00 */
        { 460, &gThomasScheduleData.payload_storage[11] }, /* 13:40 */
        { 605, &gThomasScheduleData.payload_storage[12] }, /* 16:05 */
        { 642, &gThomasScheduleData.payload_storage[0] },  /* 16:42 */
    },
    // entries_3
    {
        { 0, &gThomasScheduleData.payload_storage[0] },    /* 06:00 */
        { 240, &gThomasScheduleData.payload_storage[13] }, /* 10:00 */
        { 247, &gThomasScheduleData.payload_storage[4] },  /* 10:07 */
        { 422, &gThomasScheduleData.payload_storage[5] },  /* 13:02 */
        { 480, &gThomasScheduleData.payload_storage[6] },  /* 14:00 */
        { 486, &gThomasScheduleData.payload_storage[7] },  /* 14:06 */
        { 608, &gThomasScheduleData.payload_storage[8] },  /* 16:08 */
        { 614, &gThomasScheduleData.payload_storage[9] },  /* 16:14 */
        { 668, &gThomasScheduleData.payload_storage[0] },  /* 17:08 */
    },
    // entries_4
    {
        { 0, &gThomasScheduleData.payload_storage[0] },    /* 06:00 */
        { 240, &gThomasScheduleData.payload_storage[13] }, /* 10:00 */
        { 247, &gThomasScheduleData.payload_storage[4] },  /* 10:07 */
        { 420, &gThomasScheduleData.payload_storage[10] }, /* 13:00 */
        { 460, &gThomasScheduleData.payload_storage[11] }, /* 13:40 */
        { 602, &gThomasScheduleData.payload_storage[12] }, /* 16:02 */
        { 639, &gThomasScheduleData.payload_storage[0] },  /* 16:39 */
    },
    // entries_5
    {
        { 0, &gThomasScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_6
    {
        { 0, &gThomasScheduleData.payload_storage[17] },   /* 06:00 */
        { 780, &gThomasScheduleData.payload_storage[14] }, /* 19:00 */
        { 790, &gThomasScheduleData.payload_storage[15] }, /* 19:10 */
        { 840, &gThomasScheduleData.payload_storage[16] }, /* 20:00 */
        { 850, &gThomasScheduleData.payload_storage[17] }, /* 20:10 */
    },
    // payload_storage
    {
        { nullptr, 0, 120, 104, 30, 0, 0 },
        { gThomasScheduleData.points_1, ARRAY_COUNT(gThomasScheduleData.points_1), 480, 160, 5, 0, 0 },
        { nullptr, 0, 88, 216, 15, 0, 0 },
        { gThomasScheduleData.points_3, ARRAY_COUNT(gThomasScheduleData.points_3), 688, 160, 5, 0, 0 },
        { nullptr, 0, 128, 136, 14, 1, 0 },
        { gThomasScheduleData.points_5, ARRAY_COUNT(gThomasScheduleData.points_5), 400, 160, 5, 0, 0 },
        { gThomasScheduleData.points_6, ARRAY_COUNT(gThomasScheduleData.points_6), 220, 0, 6, 0, 0 },
        { nullptr, 0, 148, 80, 6, 1, 0 },
        { gThomasScheduleData.points_8, ARRAY_COUNT(gThomasScheduleData.points_8), 148, 80, 6, 0, 0 },
        { gThomasScheduleData.points_9, ARRAY_COUNT(gThomasScheduleData.points_9), 1260, 704, 5, 0, 0 },
        { gThomasScheduleData.points_10, ARRAY_COUNT(gThomasScheduleData.points_10), 400, 160, 5, 0, 0 },
        { nullptr, 0, 81, 235, 21, 3, 0 },
        { gThomasScheduleData.points_12, ARRAY_COUNT(gThomasScheduleData.points_12), 632, 488, 5, 0, 0 },
        { gThomasScheduleData.points_13, ARRAY_COUNT(gThomasScheduleData.points_13), 480, 160, 5, 0, 0 },
        { gThomasScheduleData.points_14, ARRAY_COUNT(gThomasScheduleData.points_14), 340, 0, 2, 0, 0 },
        { nullptr, 0, 228, 145, 2, 1, 0 },
        { gThomasScheduleData.points_16, ARRAY_COUNT(gThomasScheduleData.points_16), 228, 145, 2, 0, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
    },
    // points_1
    {
        { 2, 216, 1 },
        { 11, 688, 0 },
        { 13, 160, 1 },
    },
    // points_3
    {
        { 2, 216, 1 },
        { 14, 400, 0 },
        { 16, 160, 1 },
    },
    // points_5
    {
        { 2, 216, 1 }, { 36, 1248, 0 }, { 37, 240, 1 }, { 38, 1260, 0 }, { 58, 736, 1 },
    },
    // points_6
    {
        { 3, 80, 1 },
        { 6, 148, 0 },
    },
    // points_8
    {
        { 3, 220, 0 },
        { 6, 0, 1 },
    },
    // points_9
    {
        { 19, 240, 1 }, { 20, 1248, 0 }, { 21, 216, 1 }, { 52, 480, 0 }, { 54, 160, 1 },
    },
    // points_10
    {
        { 2, 216, 1 }, { 18, 808, 0 }, { 31, 536, 1 }, { 38, 632, 0 }, { 40, 488, 1 },
    },
    // points_12
    {
        { 2, 536, 1 }, { 9, 808, 0 }, { 22, 216, 1 }, { 35, 480, 0 }, { 37, 160, 1 },
    },
    // points_13
    {
        { 2, 216, 1 },
        { 5, 400, 0 },
        { 7, 160, 1 },
    },
    // points_14
    {
        { 6, 145, 1 },
        { 10, 228, 0 },
    },
    // points_16
    {
        { 4, 340, 0 },
        { 10, 0, 1 },
    },
};
