#include "constants/calendar.h"
#include "constants/weather.h"
#include "npc_schedule_karen.hh"
#include "game_state.hh"

extern "C" u32 SelectKarenSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.npcs.rick.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 9;
        if (weekday == DAY_OF_WEEK_SUNDAY)
            return 7;
        return 6;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 8;
    if (save.event_state.rick_and_karen_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_TUESDAY) {
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 5;
        return 4;
    }
    if (weekday == DAY_OF_WEEK_SUNDAY)
        return 3;
    if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
        return 2;
    return 1;
}

extern "C" KarenScheduleData const gKarenScheduleData = {
    // descriptor
    { SelectKarenSchedule, ARRAY_COUNT(gKarenScheduleData.table_choices), gKarenScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gKarenScheduleData.table_storage[0], &gKarenScheduleData.table_storage[1], &gKarenScheduleData.table_storage[2], &gKarenScheduleData.table_storage[3], &gKarenScheduleData.table_storage[4], &gKarenScheduleData.table_storage[5], &gKarenScheduleData.table_storage[6], &gKarenScheduleData.table_storage[7], &gKarenScheduleData.table_storage[8],
    },
    // table_storage
    {
        { ARRAY_COUNT(gKarenScheduleData.entries_0), gKarenScheduleData.entries_0 },
        { ARRAY_COUNT(gKarenScheduleData.entries_1), gKarenScheduleData.entries_1 },
        { ARRAY_COUNT(gKarenScheduleData.entries_2), gKarenScheduleData.entries_2 },
        { ARRAY_COUNT(gKarenScheduleData.entries_3), gKarenScheduleData.entries_3 },
        { ARRAY_COUNT(gKarenScheduleData.entries_4), gKarenScheduleData.entries_4 },
        { ARRAY_COUNT(gKarenScheduleData.entries_5), gKarenScheduleData.entries_5 },
        { ARRAY_COUNT(gKarenScheduleData.entries_6), gKarenScheduleData.entries_6 },
        { ARRAY_COUNT(gKarenScheduleData.entries_7), gKarenScheduleData.entries_7 },
        { ARRAY_COUNT(gKarenScheduleData.entries_8), gKarenScheduleData.entries_8 },
    },
    // entries_0
    {
        { 0, &gKarenScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gKarenScheduleData.payload_storage[1] },  /* 08:00 */
        { 126, &gKarenScheduleData.payload_storage[2] },  /* 08:06 */
        { 240, &gKarenScheduleData.payload_storage[3] },  /* 10:00 */
        { 246, &gKarenScheduleData.payload_storage[0] },  /* 10:06 */
        { 420, &gKarenScheduleData.payload_storage[4] },  /* 13:00 */
        { 600, &gKarenScheduleData.payload_storage[0] },  /* 16:00 */
        { 780, &gKarenScheduleData.payload_storage[5] },  /* 19:00 */
        { 826, &gKarenScheduleData.payload_storage[6] },  /* 19:46 */
        { 843, &gKarenScheduleData.payload_storage[7] },  /* 20:03 */
        { 960, &gKarenScheduleData.payload_storage[8] },  /* 22:00 */
        { 978, &gKarenScheduleData.payload_storage[9] },  /* 22:18 */
        { 1023, &gKarenScheduleData.payload_storage[0] }, /* 23:03 */
    },
    // entries_1
    {
        { 0, &gKarenScheduleData.payload_storage[0] },   /* 06:00 */
        { 120, &gKarenScheduleData.payload_storage[4] }, /* 08:00 */
        { 240, &gKarenScheduleData.payload_storage[0] }, /* 10:00 */
        { 420, &gKarenScheduleData.payload_storage[4] }, /* 13:00 */
        { 600, &gKarenScheduleData.payload_storage[0] }, /* 16:00 */
    },
    // entries_2
    {
        { 0, &gKarenScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gKarenScheduleData.payload_storage[4] },  /* 08:00 */
        { 780, &gKarenScheduleData.payload_storage[11] }, /* 19:00 */
        { 809, &gKarenScheduleData.payload_storage[10] }, /* 19:29 */
        { 969, &gKarenScheduleData.payload_storage[12] }, /* 22:09 */
        { 998, &gKarenScheduleData.payload_storage[0] },  /* 22:38 */
    },
    // entries_3
    {
        { 0, &gKarenScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gKarenScheduleData.payload_storage[1] },  /* 08:00 */
        { 126, &gKarenScheduleData.payload_storage[2] },  /* 08:06 */
        { 240, &gKarenScheduleData.payload_storage[3] },  /* 10:00 */
        { 246, &gKarenScheduleData.payload_storage[0] },  /* 10:06 */
        { 420, &gKarenScheduleData.payload_storage[5] },  /* 13:00 */
        { 466, &gKarenScheduleData.payload_storage[13] }, /* 13:46 */
        { 480, &gKarenScheduleData.payload_storage[14] }, /* 14:00 */
        { 600, &gKarenScheduleData.payload_storage[15] }, /* 16:00 */
        { 615, &gKarenScheduleData.payload_storage[9] },  /* 16:15 */
        { 660, &gKarenScheduleData.payload_storage[0] },  /* 17:00 */
        { 780, &gKarenScheduleData.payload_storage[11] }, /* 19:00 */
        { 809, &gKarenScheduleData.payload_storage[10] }, /* 19:29 */
        { 969, &gKarenScheduleData.payload_storage[12] }, /* 22:09 */
        { 998, &gKarenScheduleData.payload_storage[0] },  /* 22:38 */
    },
    // entries_4
    {
        { 0, &gKarenScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gKarenScheduleData.payload_storage[4] },  /* 08:00 */
        { 240, &gKarenScheduleData.payload_storage[0] },  /* 10:00 */
        { 420, &gKarenScheduleData.payload_storage[5] },  /* 13:00 */
        { 466, &gKarenScheduleData.payload_storage[16] }, /* 13:46 */
        { 489, &gKarenScheduleData.payload_storage[17] }, /* 14:09 */
        { 600, &gKarenScheduleData.payload_storage[18] }, /* 16:00 */
        { 623, &gKarenScheduleData.payload_storage[9] },  /* 16:23 */
        { 668, &gKarenScheduleData.payload_storage[0] },  /* 17:08 */
        { 780, &gKarenScheduleData.payload_storage[11] }, /* 19:00 */
        { 809, &gKarenScheduleData.payload_storage[10] }, /* 19:29 */
        { 969, &gKarenScheduleData.payload_storage[12] }, /* 22:09 */
        { 998, &gKarenScheduleData.payload_storage[0] },  /* 22:38 */
    },
    // entries_5
    {
        { 0, &gKarenScheduleData.payload_storage[20] },   /* 06:00 */
        { 120, &gKarenScheduleData.payload_storage[21] }, /* 08:00 */
        { 125, &gKarenScheduleData.payload_storage[22] }, /* 08:05 */
        { 240, &gKarenScheduleData.payload_storage[23] }, /* 10:00 */
        { 245, &gKarenScheduleData.payload_storage[19] }, /* 10:05 */
        { 780, &gKarenScheduleData.payload_storage[20] }, /* 19:00 */
    },
    // entries_6
    {
        { 0, &gKarenScheduleData.payload_storage[20] },   /* 06:00 */
        { 65, &gKarenScheduleData.payload_storage[24] },  /* 07:05 */
        { 95, &gKarenScheduleData.payload_storage[25] },  /* 07:35 */
        { 140, &gKarenScheduleData.payload_storage[4] },  /* 08:20 */
        { 780, &gKarenScheduleData.payload_storage[26] }, /* 19:00 */
        { 826, &gKarenScheduleData.payload_storage[27] }, /* 19:46 */
        { 856, &gKarenScheduleData.payload_storage[20] }, /* 20:16 */
    },
    // entries_7
    {
        { 0, &gKarenScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_8
    {
        { 0, &gKarenScheduleData.payload_storage[19] }, /* 06:00 */
    },
    // payload_storage
    {
        { gKarenScheduleData.points_0, ARRAY_COUNT(gKarenScheduleData.points_0), 104, 104, 16, 0, 1 },
        { gKarenScheduleData.points_1, ARRAY_COUNT(gKarenScheduleData.points_1), 688, 160, 5, 0, 0 },
        { nullptr, 0, 752, 184, 5, 0, 0 },
        { gKarenScheduleData.points_3, ARRAY_COUNT(gKarenScheduleData.points_3), 752, 184, 5, 0, 0 },
        { gKarenScheduleData.points_4, ARRAY_COUNT(gKarenScheduleData.points_4), 128, 80, 15, 0, 1 },
        { gKarenScheduleData.points_5, ARRAY_COUNT(gKarenScheduleData.points_5), 688, 160, 5, 0, 0 },
        { gKarenScheduleData.points_6, ARRAY_COUNT(gKarenScheduleData.points_6), 0, 280, 1, 0, 0 },
        { gKarenScheduleData.points_7, ARRAY_COUNT(gKarenScheduleData.points_7), 256, 296, 1, 0, 1 },
        { gKarenScheduleData.points_8, ARRAY_COUNT(gKarenScheduleData.points_8), 256, 296, 1, 0, 0 },
        { gKarenScheduleData.points_9, ARRAY_COUNT(gKarenScheduleData.points_9), 1260, 704, 5, 0, 0 },
        { nullptr, 0, 208, 120, 21, 1, 0 },
        { gKarenScheduleData.points_11, ARRAY_COUNT(gKarenScheduleData.points_11), 688, 160, 5, 0, 0 },
        { gKarenScheduleData.points_12, ARRAY_COUNT(gKarenScheduleData.points_12), 632, 488, 5, 0, 0 },
        { gKarenScheduleData.points_13, ARRAY_COUNT(gKarenScheduleData.points_13), 1200, 528, 0, 0, 0 },
        { nullptr, 0, 1008, 424, 0, 1, 0 },
        { gKarenScheduleData.points_15, ARRAY_COUNT(gKarenScheduleData.points_15), 1008, 424, 0, 0, 0 },
        { gKarenScheduleData.points_16, ARRAY_COUNT(gKarenScheduleData.points_16), 832, 0, 3, 0, 0 },
        { gKarenScheduleData.points_17, ARRAY_COUNT(gKarenScheduleData.points_17), 160, 160, 40, 0, 1 },
        { gKarenScheduleData.points_18, ARRAY_COUNT(gKarenScheduleData.points_18), 612, 244, 3, 0, 0 },
        { nullptr, 0, 88, 104, 10, 1, 0 },
        { nullptr, 0, 90, 80, 11, 0, 0 },
        { gKarenScheduleData.points_21, ARRAY_COUNT(gKarenScheduleData.points_21), 572, 227, 7, 0, 0 },
        { gKarenScheduleData.points_22, ARRAY_COUNT(gKarenScheduleData.points_22), 544, 312, 7, 0, 1 },
        { gKarenScheduleData.points_23, ARRAY_COUNT(gKarenScheduleData.points_23), 544, 312, 7, 0, 0 },
        { gKarenScheduleData.points_24, ARRAY_COUNT(gKarenScheduleData.points_24), 572, 227, 7, 0, 0 },
        { gKarenScheduleData.points_25, ARRAY_COUNT(gKarenScheduleData.points_25), 104, 704, 5, 0, 0 },
        { gKarenScheduleData.points_26, ARRAY_COUNT(gKarenScheduleData.points_26), 688, 160, 5, 0, 0 },
        { gKarenScheduleData.points_27, ARRAY_COUNT(gKarenScheduleData.points_27), 104, 0, 7, 0, 0 },
    },
    // points_0
    {
        { 64, 2, 0, 0, 0 }, { 224, 2, 120, 0, 1 }, { 104, 2, 0, 0, 1 }, { 104, 2, 120, 3, 0 },
    },
    // points_1
    {
        { 2, 216, 1 },
        { 5, 752, 0 },
        { 6, 184, 1 },
    },
    // points_3
    {
        { 1, 216, 1 },
        { 4, 688, 0 },
        { 6, 160, 1 },
    },
    // points_4
    {
        { 56, 2, 120, 2, 0 },
        { 128, 2, 120, 3, 0 },
    },
    // points_5
    {
        { 2, 216, 1 }, { 24, 1248, 0 }, { 25, 240, 1 }, { 26, 1260, 0 }, { 46, 736, 1 },
    },
    // points_6
    {
        { 3, 64, 0 }, { 6, 360, 1 }, { 8, 104, 0 }, { 11, 296, 1 }, { 17, 256, 0 },
    },
    // points_7
    {
        { 336, 2, 120, 3, 1 },
        { 296, 2, 120, 3, 1 },
    },
    // points_8
    {
        { 6, 104, 0 }, { 9, 360, 1 }, { 11, 64, 0 }, { 14, 280, 1 }, { 18, -16, 0 },
    },
    // points_9
    {
        { 19, 240, 1 }, { 20, 1248, 0 }, { 21, 216, 1 }, { 43, 688, 0 }, { 45, 160, 1 },
    },
    // points_11
    {
        { 2, 216, 1 }, { 7, 808, 0 }, { 20, 536, 1 }, { 27, 632, 0 }, { 29, 488, 1 },
    },
    // points_12
    {
        { 2, 536, 1 }, { 9, 808, 0 }, { 22, 216, 1 }, { 27, 688, 0 }, { 29, 160, 1 },
    },
    // points_13
    {
        { 1, 1176, 0 },
        { 2, 512, 1 },
        { 3, 1160, 0 },
        { 4, 496, 1 },
        { 5, 1144, 0 },
        { 6, 480, 1 },
        { 11, 1008, 0 },
        { 14, 424, 1 },
    },
    // points_15
    {
        { 3, 480, 1 },
        { 8, 1144, 0 },
        { 9, 496, 1 },
        { 10, 1160, 0 },
        { 11, 512, 1 },
        { 12, 1176, 0 },
        { 13, 528, 1 },
        { 15, 1216, 0 },
    },
    // points_16
    {
        { 12, 296, 1 },
        { 21, 614, 0 },
        { 23, 244, 1 },
    },
    // points_17
    {
        { 216, 2, 120, 3, 0 },
        { 160, 2, 120, 2, 0 },
    },
    // points_18
    {
        { 2, 296, 1 },
        { 11, 832, 0 },
        { 23, 0, 1 },
    },
    // points_21
    {
        { 1, 248, 1 },
        { 2, 544, 0 },
        { 5, 312, 1 },
    },
    // points_22
    {
        { 600, 2, 120, 3, 0 },
        { 544, 2, 120, 2, 0 },
    },
    // points_23
    {
        { 3, 248, 1 },
        { 4, 572, 0 },
        { 5, 227, 1 },
    },
    // points_24
    {
        { 1, 248, 1 }, { 5, 472, 0 }, { 9, 152, 1 }, { 24, 104, 0 }, { 30, 0, 1 },
    },
    // points_25
    {
        { 19, 240, 1 }, { 20, 144, 0 }, { 21, 216, 1 }, { 43, 688, 0 }, { 45, 160, 1 },
    },
    // points_26
    {
        { 2, 216, 1 }, { 24, 144, 0 }, { 25, 240, 1 }, { 26, 104, 0 }, { 46, 736, 1 },
    },
    // points_27
    {
        { 6, 152, 1 }, { 21, 472, 0 }, { 25, 248, 1 }, { 29, 572, 0 }, { 30, 227, 1 },
    },
};
