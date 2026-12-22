#include "constants/calendar.h"
#include "constants/weather.h"
#include "npc_schedule_mary.hh"
#include "game_state.hh"

extern "C" u32 SelectMarySchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.npcs.gray.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 8;
        if (weekday == DAY_OF_WEEK_THURSDAY) {
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 6;
            return 5;
        }
        return 4;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 7;
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_MONDAY) {
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 3;
        return 2;
    }
    return 1;
}

extern "C" MaryScheduleData const gMaryScheduleData = {
    // descriptor
    { SelectMarySchedule, ARRAY_COUNT(gMaryScheduleData.table_choices), gMaryScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gMaryScheduleData.table_storage[0], &gMaryScheduleData.table_storage[1], &gMaryScheduleData.table_storage[2], &gMaryScheduleData.table_storage[3], &gMaryScheduleData.table_storage[4], &gMaryScheduleData.table_storage[5], &gMaryScheduleData.table_storage[6], &gMaryScheduleData.table_storage[7],
    },
    // table_storage
    {
        { ARRAY_COUNT(gMaryScheduleData.entries_0), gMaryScheduleData.entries_0 },
        { ARRAY_COUNT(gMaryScheduleData.entries_1), gMaryScheduleData.entries_1 },
        { ARRAY_COUNT(gMaryScheduleData.entries_2), gMaryScheduleData.entries_2 },
        { ARRAY_COUNT(gMaryScheduleData.entries_3), gMaryScheduleData.entries_3 },
        { ARRAY_COUNT(gMaryScheduleData.entries_4), gMaryScheduleData.entries_4 },
        { ARRAY_COUNT(gMaryScheduleData.entries_5), gMaryScheduleData.entries_5 },
        { ARRAY_COUNT(gMaryScheduleData.entries_6), gMaryScheduleData.entries_6 },
        { ARRAY_COUNT(gMaryScheduleData.entries_7), gMaryScheduleData.entries_7 },
    },
    // entries_0
    {
        { 0, &gMaryScheduleData.payload_storage[0] },   /* 06:00 */
        { 60, &gMaryScheduleData.payload_storage[1] },  /* 07:00 */
        { 240, &gMaryScheduleData.payload_storage[2] }, /* 10:00 */
        { 247, &gMaryScheduleData.payload_storage[3] }, /* 10:07 */
        { 720, &gMaryScheduleData.payload_storage[4] }, /* 18:00 */
        { 727, &gMaryScheduleData.payload_storage[1] }, /* 18:07 */
        { 960, &gMaryScheduleData.payload_storage[0] }, /* 22:00 */
    },
    // entries_1
    {
        { 0, &gMaryScheduleData.payload_storage[0] },    /* 06:00 */
        { 63, &gMaryScheduleData.payload_storage[5] },   /* 07:03 */
        { 90, &gMaryScheduleData.payload_storage[6] },   /* 07:30 */
        { 148, &gMaryScheduleData.payload_storage[7] },  /* 08:28 */
        { 240, &gMaryScheduleData.payload_storage[8] },  /* 10:00 */
        { 298, &gMaryScheduleData.payload_storage[9] },  /* 10:58 */
        { 324, &gMaryScheduleData.payload_storage[1] },  /* 11:24 */
        { 420, &gMaryScheduleData.payload_storage[10] }, /* 13:00 */
        { 444, &gMaryScheduleData.payload_storage[11] }, /* 13:24 */
        { 603, &gMaryScheduleData.payload_storage[12] }, /* 16:03 */
        { 627, &gMaryScheduleData.payload_storage[1] },  /* 16:27 */
        { 960, &gMaryScheduleData.payload_storage[0] },  /* 22:00 */
    },
    // entries_2
    {
        { 0, &gMaryScheduleData.payload_storage[0] },    /* 06:00 */
        { 60, &gMaryScheduleData.payload_storage[1] },   /* 07:00 */
        { 420, &gMaryScheduleData.payload_storage[10] }, /* 13:00 */
        { 444, &gMaryScheduleData.payload_storage[11] }, /* 13:24 */
        { 603, &gMaryScheduleData.payload_storage[12] }, /* 16:03 */
        { 627, &gMaryScheduleData.payload_storage[1] },  /* 16:27 */
        { 960, &gMaryScheduleData.payload_storage[0] },  /* 22:00 */
    },
    // entries_3
    {
        { 0, &gMaryScheduleData.payload_storage[0] },   /* 06:00 */
        { 60, &gMaryScheduleData.payload_storage[1] },  /* 07:00 */
        { 240, &gMaryScheduleData.payload_storage[2] }, /* 10:00 */
        { 247, &gMaryScheduleData.payload_storage[3] }, /* 10:07 */
        { 720, &gMaryScheduleData.payload_storage[4] }, /* 18:00 */
        { 727, &gMaryScheduleData.payload_storage[1] }, /* 18:07 */
        { 960, &gMaryScheduleData.payload_storage[0] }, /* 22:00 */
    },
    // entries_4
    {
        { 0, &gMaryScheduleData.payload_storage[0] },    /* 06:00 */
        { 60, &gMaryScheduleData.payload_storage[1] },   /* 07:00 */
        { 426, &gMaryScheduleData.payload_storage[5] },  /* 13:06 */
        { 453, &gMaryScheduleData.payload_storage[16] }, /* 13:33 */
        { 462, &gMaryScheduleData.payload_storage[17] }, /* 13:42 */
        { 600, &gMaryScheduleData.payload_storage[18] }, /* 16:00 */
        { 610, &gMaryScheduleData.payload_storage[9] },  /* 16:10 */
        { 636, &gMaryScheduleData.payload_storage[1] },  /* 16:36 */
        { 960, &gMaryScheduleData.payload_storage[0] },  /* 22:00 */
    },
    // entries_5
    {
        { 0, &gMaryScheduleData.payload_storage[0] },    /* 06:00 */
        { 60, &gMaryScheduleData.payload_storage[1] },   /* 07:00 */
        { 420, &gMaryScheduleData.payload_storage[5] },  /* 13:00 */
        { 447, &gMaryScheduleData.payload_storage[13] }, /* 13:27 */
        { 463, &gMaryScheduleData.payload_storage[14] }, /* 13:43 */
        { 600, &gMaryScheduleData.payload_storage[15] }, /* 16:00 */
        { 616, &gMaryScheduleData.payload_storage[9] },  /* 16:16 */
        { 642, &gMaryScheduleData.payload_storage[1] },  /* 16:42 */
        { 960, &gMaryScheduleData.payload_storage[0] },  /* 22:00 */
    },
    // entries_6
    {
        { 0, &gMaryScheduleData.payload_storage[1] }, /* 06:00 */
    },
    // entries_7
    {
        { 0, &gMaryScheduleData.payload_storage[1] }, /* 06:00 */
    },
    // payload_storage
    {
        { gMaryScheduleData.points_0, ARRAY_COUNT(gMaryScheduleData.points_0), 176, 120, 27, 0, 1 },
        { gMaryScheduleData.points_1, ARRAY_COUNT(gMaryScheduleData.points_1), 176, 160, 26, 0, 1 },
        { gMaryScheduleData.points_2, ARRAY_COUNT(gMaryScheduleData.points_2), 200, 160, 5, 0, 0 },
        { nullptr, 0, 172, 115, 24, 0, 0 },
        { gMaryScheduleData.points_4, ARRAY_COUNT(gMaryScheduleData.points_4), 276, 168, 5, 0, 0 },
        { gMaryScheduleData.points_5, ARRAY_COUNT(gMaryScheduleData.points_5), 200, 160, 5, 0, 0 },
        { gMaryScheduleData.points_6, ARRAY_COUNT(gMaryScheduleData.points_6), 1200, 752, 0, 0, 0 },
        { gMaryScheduleData.points_7, ARRAY_COUNT(gMaryScheduleData.points_7), 344, 208, 0, 0, 1 },
        { gMaryScheduleData.points_8, ARRAY_COUNT(gMaryScheduleData.points_8), 344, 208, 0, 0, 0 },
        { gMaryScheduleData.points_9, ARRAY_COUNT(gMaryScheduleData.points_9), 104, 704, 5, 0, 0 },
        { gMaryScheduleData.points_10, ARRAY_COUNT(gMaryScheduleData.points_10), 200, 160, 5, 0, 0 },
        { nullptr, 0, 120, 138, 15, 0, 0 },
        { gMaryScheduleData.points_12, ARRAY_COUNT(gMaryScheduleData.points_12), 688, 160, 5, 0, 0 },
        { gMaryScheduleData.points_13, ARRAY_COUNT(gMaryScheduleData.points_13), 104, 0, 7, 0, 0 },
        { nullptr, 0, 48, 88, 38, 0, 0 },
        { gMaryScheduleData.points_15, ARRAY_COUNT(gMaryScheduleData.points_15), 296, 116, 7, 0, 0 },
        { gMaryScheduleData.points_16, ARRAY_COUNT(gMaryScheduleData.points_16), 240, 480, 8, 0, 0 },
        { nullptr, 0, 256, 272, 8, 1, 0 },
        { gMaryScheduleData.points_18, ARRAY_COUNT(gMaryScheduleData.points_18), 256, 272, 8, 0, 0 },
    },
    // points_0
    {
        { 72, 2, 120, 2, 0 },
        { 176, 2, 120, 3, 0 },
    },
    // points_1
    {
        { 88, 2, 120, 1, 1 },
        { 160, 2, 120, 0, 1 },
    },
    // points_2
    {
        { 2, 216, 1 },
        { 5, 276, 0 },
        { 7, 168, 1 },
    },
    // points_4
    {
        { 2, 216, 1 },
        { 5, 200, 0 },
        { 7, 160, 1 },
    },
    // points_5
    {
        { 2, 216, 1 }, { 4, 144, 0 }, { 5, 240, 1 }, { 7, 104, 0 }, { 27, 734, 1 },
    },
    // points_6
    {
        { 12, 912, 0 },
        { 13, 728, 1 },
        { 15, 856, 0 },
        { 16, 704, 1 },
        { 17, 832, 0 },
        { 18, 680, 1 },
        { 19, 808, 0 },
        { 20, 656, 1 },
        { 21, 776, 0 },
        { 22, 624, 1 },
        { 23, 752, 0 },
        { 24, 592, 1 },
        { 25, 720, 0 },
        { 26, 568, 1 },
        { 27, 692, 0 },
        { 37, 328, 1 },
        { 38, 656, 0 },
        { 44, 168, 1 },
        { 56, 344, 0 },
        { 58, 208, 1 },
    },
    // points_7
    {
        { 392, 2, 120, 3, 0 },
        { 344, 2, 120, 2, 0 },
    },
    // points_8
    {
        { 2, 168, 1 },
        { 14, 656, 0 },
        { 20, 328, 1 },
        { 21, 692, 0 },
        { 31, 568, 1 },
        { 32, 720, 0 },
        { 33, 592, 1 },
        { 34, 752, 0 },
        { 35, 624, 1 },
        { 36, 776, 0 },
        { 37, 656, 1 },
        { 38, 808, 0 },
        { 39, 680, 1 },
        { 40, 832, 0 },
        { 41, 704, 1 },
        { 42, 856, 0 },
        { 43, 728, 1 },
        { 45, 912, 0 },
        { 46, 752, 1 },
        { 58, 1216, 0 },
    },
    // points_9
    {
        { 19, 240, 1 }, { 21, 144, 0 }, { 22, 216, 1 }, { 24, 200, 0 }, { 26, 160, 1 },
    },
    // points_10
    {
        { 2, 216, 1 },
        { 22, 688, 0 },
        { 24, 160, 1 },
    },
    // points_12
    {
        { 2, 216, 1 },
        { 22, 200, 0 },
        { 24, 160, 1 },
    },
    // points_13
    {
        { 6, 152, 1 },
        { 14, 296, 0 },
        { 16, 116, 1 },
    },
    // points_15
    {
        { 2, 152, 1 },
        { 10, 104, 0 },
        { 16, 0, 1 },
    },
    // points_16
    {
        { 8, 272, 1 },
        { 9, 256, 0 },
    },
    // points_18
    {
        { 1, 240, 0 },
        { 10, 512, 1 },
    },
};
