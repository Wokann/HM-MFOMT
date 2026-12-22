#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "npc_schedule_rick.hh"
#include "game_state.hh"

extern "C" u32 SelectRickSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_RICK) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 6;
            return 10;
        }
        if (season == SEASON_SUMMER && day == DAY_06)
            return 8;
        if (save.event_state.rick_spouse_collapse_event_state == 1)
            return 9;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 11;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 12;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 14;
        return 13;
    }
    if (save.npcs.rick.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 3;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 1;
        return 2;
    }
    if (spouse != 0 && spouse != ENTITY_RICK) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        if (save.event_state.rick_and_karen_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 3;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 1;
        return 2;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
        if (season == SEASON_FALL && day == DAY_13)
            return 7;
        return 4;
    }
    if (season == SEASON_SPRING && day == DAY_14) {
        if (save.npcs.GetBachelor(ENTITY_RICK)->GetLove() >= LOVE_HEART_PURPLE_MIN)
            return 5;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 3;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 1;
        return 2;
    }
    if (save.event_state.rick_and_karen_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_TUESDAY)
        return 3;
    if (save.clock.weather_today == WEATHER_SUNNY)
        return 1;
    return 2;
}

extern "C" RickScheduleData const gRickScheduleData = {
    // descriptor
    { SelectRickSchedule, ARRAY_COUNT(gRickScheduleData.table_choices), gRickScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gRickScheduleData.table_storage[0], &gRickScheduleData.table_storage[1], &gRickScheduleData.table_storage[2], &gRickScheduleData.table_storage[3], &gRickScheduleData.table_storage[4], &gRickScheduleData.table_storage[5], &gRickScheduleData.table_storage[6], &gRickScheduleData.table_storage[7], &gRickScheduleData.table_storage[8], &gRickScheduleData.table_storage[9], &gRickScheduleData.table_storage[10], &gRickScheduleData.table_storage[11], &gRickScheduleData.table_storage[12], &gRickScheduleData.table_storage[13],
    },
    // table_storage
    {
        { ARRAY_COUNT(gRickScheduleData.entries_0), gRickScheduleData.entries_0 },
        { ARRAY_COUNT(gRickScheduleData.entries_1), gRickScheduleData.entries_1 },
        { ARRAY_COUNT(gRickScheduleData.entries_2), gRickScheduleData.entries_2 },
        { ARRAY_COUNT(gRickScheduleData.entries_3), gRickScheduleData.entries_3 },
        { ARRAY_COUNT(gRickScheduleData.entries_4), gRickScheduleData.entries_4 },
        { ARRAY_COUNT(gRickScheduleData.entries_5), gRickScheduleData.entries_5 },
        { ARRAY_COUNT(gRickScheduleData.entries_6), gRickScheduleData.entries_6 },
        { ARRAY_COUNT(gRickScheduleData.entries_7), gRickScheduleData.entries_7 },
        { ARRAY_COUNT(gRickScheduleData.entries_8), gRickScheduleData.entries_8 },
        { ARRAY_COUNT(gRickScheduleData.entries_9), gRickScheduleData.entries_9 },
        { ARRAY_COUNT(gRickScheduleData.entries_10), gRickScheduleData.entries_10 },
        { ARRAY_COUNT(gRickScheduleData.entries_11), gRickScheduleData.entries_11 },
        { ARRAY_COUNT(gRickScheduleData.entries_12), gRickScheduleData.entries_12 },
        { ARRAY_COUNT(gRickScheduleData.entries_13), gRickScheduleData.entries_13 },
    },
    // entries_0
    {
        { 0, &gRickScheduleData.payload_storage[19] },    /* 06:00 */
        { 60, &gRickScheduleData.payload_storage[21] },   /* 07:00 */
        { 91, &gRickScheduleData.payload_storage[2] },    /* 07:31 */
        { 139, &gRickScheduleData.payload_storage[3] },   /* 08:19 */
        { 242, &gRickScheduleData.payload_storage[4] },   /* 10:02 */
        { 291, &gRickScheduleData.payload_storage[5] },   /* 10:51 */
        { 321, &gRickScheduleData.payload_storage[1] },   /* 11:21 */
        { 423, &gRickScheduleData.payload_storage[18] },  /* 13:03 */
        { 430, &gRickScheduleData.payload_storage[19] },  /* 13:10 */
        { 600, &gRickScheduleData.payload_storage[20] },  /* 16:00 */
        { 607, &gRickScheduleData.payload_storage[1] },   /* 16:07 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[9] },   /* 22:12 */
        { 1007, &gRickScheduleData.payload_storage[10] }, /* 22:47 */
        { 1054, &gRickScheduleData.payload_storage[0] },  /* 23:34 */
    },
    // entries_1
    {
        { 0, &gRickScheduleData.payload_storage[19] },    /* 06:00 */
        { 60, &gRickScheduleData.payload_storage[20] },   /* 07:00 */
        { 67, &gRickScheduleData.payload_storage[0] },    /* 07:07 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[9] },   /* 22:12 */
        { 1007, &gRickScheduleData.payload_storage[10] }, /* 22:47 */
        { 1054, &gRickScheduleData.payload_storage[0] },  /* 23:34 */
    },
    // entries_2
    {
        { 0, &gRickScheduleData.payload_storage[19] },    /* 06:00 */
        { 60, &gRickScheduleData.payload_storage[22] },   /* 07:00 */
        { 108, &gRickScheduleData.payload_storage[11] },  /* 07:48 */
        { 117, &gRickScheduleData.payload_storage[12] },  /* 07:57 */
        { 240, &gRickScheduleData.payload_storage[13] },  /* 10:00 */
        { 250, &gRickScheduleData.payload_storage[14] },  /* 10:10 */
        { 297, &gRickScheduleData.payload_storage[1] },   /* 10:57 */
        { 420, &gRickScheduleData.payload_storage[15] },  /* 13:00 */
        { 438, &gRickScheduleData.payload_storage[16] },  /* 13:18 */
        { 600, &gRickScheduleData.payload_storage[17] },  /* 16:00 */
        { 618, &gRickScheduleData.payload_storage[1] },   /* 16:18 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[9] },   /* 22:12 */
        { 1007, &gRickScheduleData.payload_storage[10] }, /* 22:47 */
        { 1054, &gRickScheduleData.payload_storage[0] },  /* 23:34 */
    },
    // entries_3
    {
        { 0, &gRickScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_4
    {
        { 0, &gRickScheduleData.payload_storage[1] },    /* 06:00 */
        { 229, &gRickScheduleData.payload_storage[29] }, /* 09:49 */
        { 240, &gRickScheduleData.payload_storage[26] }, /* 10:00 */
        { 300, &gRickScheduleData.payload_storage[30] }, /* 11:00 */
        { 311, &gRickScheduleData.payload_storage[1] },  /* 11:11 */
    },
    // entries_5
    {
        { 0, &gRickScheduleData.payload_storage[23] },    /* 06:00 */
        { 300, &gRickScheduleData.payload_storage[24] },  /* 11:00 */
        { 720, &gRickScheduleData.payload_storage[27] },  /* 18:00 */
        { 1080, &gRickScheduleData.payload_storage[25] }, /* 00:00 */
    },
    // entries_6
    {
        { 0, &gRickScheduleData.payload_storage[0] },    /* 06:00 */
        { 720, &gRickScheduleData.payload_storage[27] }, /* 18:00 */
    },
    // entries_7
    {
        { 0, &gRickScheduleData.payload_storage[1] },     /* 06:00 */
        { 423, &gRickScheduleData.payload_storage[18] },  /* 13:03 */
        { 430, &gRickScheduleData.payload_storage[19] },  /* 13:10 */
        { 600, &gRickScheduleData.payload_storage[20] },  /* 16:00 */
        { 607, &gRickScheduleData.payload_storage[1] },   /* 16:07 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[31] },  /* 22:12 */
        { 1003, &gRickScheduleData.payload_storage[28] }, /* 22:43 */
        { 1024, &gRickScheduleData.payload_storage[23] }, /* 23:04 */
        { 1054, &gRickScheduleData.payload_storage[25] }, /* 23:34 */
    },
    // entries_8
    {
        { 0, &gRickScheduleData.payload_storage[25] }, /* 06:00 */
    },
    // entries_9
    {
        { 0, &gRickScheduleData.payload_storage[23] },    /* 06:00 */
        { 1020, &gRickScheduleData.payload_storage[25] }, /* 23:00 */
    },
    // entries_10
    {
        { 0, &gRickScheduleData.payload_storage[23] },    /* 06:00 */
        { 1054, &gRickScheduleData.payload_storage[25] }, /* 23:34 */
    },
    // entries_11
    {
        { 0, &gRickScheduleData.payload_storage[23] },    /* 06:00 */
        { 108, &gRickScheduleData.payload_storage[11] },  /* 07:48 */
        { 117, &gRickScheduleData.payload_storage[12] },  /* 07:57 */
        { 240, &gRickScheduleData.payload_storage[13] },  /* 10:00 */
        { 249, &gRickScheduleData.payload_storage[1] },   /* 10:09 */
        { 420, &gRickScheduleData.payload_storage[15] },  /* 13:00 */
        { 438, &gRickScheduleData.payload_storage[16] },  /* 13:18 */
        { 600, &gRickScheduleData.payload_storage[17] },  /* 16:00 */
        { 618, &gRickScheduleData.payload_storage[1] },   /* 16:18 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[31] },  /* 22:12 */
        { 1003, &gRickScheduleData.payload_storage[28] }, /* 22:43 */
        { 1024, &gRickScheduleData.payload_storage[23] }, /* 23:04 */
        { 1054, &gRickScheduleData.payload_storage[25] }, /* 23:34 */
    },
    // entries_12
    {
        { 0, &gRickScheduleData.payload_storage[23] },    /* 06:00 */
        { 67, &gRickScheduleData.payload_storage[0] },    /* 07:07 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[31] },  /* 22:12 */
        { 1003, &gRickScheduleData.payload_storage[28] }, /* 22:43 */
        { 1024, &gRickScheduleData.payload_storage[23] }, /* 23:04 */
        { 1054, &gRickScheduleData.payload_storage[25] }, /* 23:34 */
    },
    // entries_13
    {
        { 0, &gRickScheduleData.payload_storage[23] },    /* 06:00 */
        { 282, &gRickScheduleData.payload_storage[32] },  /* 10:42 */
        { 321, &gRickScheduleData.payload_storage[1] },   /* 11:21 */
        { 423, &gRickScheduleData.payload_storage[18] },  /* 13:03 */
        { 430, &gRickScheduleData.payload_storage[19] },  /* 13:10 */
        { 600, &gRickScheduleData.payload_storage[20] },  /* 16:00 */
        { 607, &gRickScheduleData.payload_storage[1] },   /* 16:07 */
        { 780, &gRickScheduleData.payload_storage[6] },   /* 19:00 */
        { 827, &gRickScheduleData.payload_storage[7] },   /* 19:47 */
        { 861, &gRickScheduleData.payload_storage[8] },   /* 20:21 */
        { 972, &gRickScheduleData.payload_storage[31] },  /* 22:12 */
        { 1003, &gRickScheduleData.payload_storage[28] }, /* 22:43 */
        { 1024, &gRickScheduleData.payload_storage[23] }, /* 23:04 */
        { 1054, &gRickScheduleData.payload_storage[25] }, /* 23:34 */
    },
    // payload_storage
    {
        { nullptr, 0, 72, 80, 11, 0, 0 },
        { nullptr, 0, 64, 83, 10, 1, 0 },
        { gRickScheduleData.points_2, ARRAY_COUNT(gRickScheduleData.points_2), 104, 704, 5, 0, 0 },
        { nullptr, 0, 776, 184, 5, 0, 0 },
        { gRickScheduleData.points_4, ARRAY_COUNT(gRickScheduleData.points_4), 776, 184, 5, 0, 0 },
        { gRickScheduleData.points_5, ARRAY_COUNT(gRickScheduleData.points_5), 104, 0, 7, 0, 0 },
        { gRickScheduleData.points_6, ARRAY_COUNT(gRickScheduleData.points_6), 572, 227, 7, 0, 0 },
        { gRickScheduleData.points_7, ARRAY_COUNT(gRickScheduleData.points_7), 1260, 704, 5, 0, 0 },
        { nullptr, 0, 232, 120, 21, 1, 0 },
        { gRickScheduleData.points_9, ARRAY_COUNT(gRickScheduleData.points_9), 632, 488, 5, 0, 0 },
        { gRickScheduleData.points_10, ARRAY_COUNT(gRickScheduleData.points_10), 1272, 0, 7, 0, 0 },
        { gRickScheduleData.points_11, ARRAY_COUNT(gRickScheduleData.points_11), 220, 448, 6, 0, 0 },
        { gRickScheduleData.points_12, ARRAY_COUNT(gRickScheduleData.points_12), 376, 384, 6, 0, 1 },
        { gRickScheduleData.points_13, ARRAY_COUNT(gRickScheduleData.points_13), 376, 384, 6, 0, 0 },
        { gRickScheduleData.points_14, ARRAY_COUNT(gRickScheduleData.points_14), 1272, 0, 7, 0, 0 },
        { gRickScheduleData.points_15, ARRAY_COUNT(gRickScheduleData.points_15), 572, 227, 7, 0, 0 },
        { nullptr, 0, 88, 88, 38, 0, 0 },
        { gRickScheduleData.points_17, ARRAY_COUNT(gRickScheduleData.points_17), 296, 116, 7, 0, 0 },
        { gRickScheduleData.points_18, ARRAY_COUNT(gRickScheduleData.points_18), 572, 227, 7, 0, 0 },
        { gRickScheduleData.points_19, ARRAY_COUNT(gRickScheduleData.points_19), 520, 352, 7, 0, 1 },
        { gRickScheduleData.points_20, ARRAY_COUNT(gRickScheduleData.points_20), 520, 352, 7, 0, 0 },
        { gRickScheduleData.points_21, ARRAY_COUNT(gRickScheduleData.points_21), 520, 352, 7, 0, 0 },
        { gRickScheduleData.points_22, ARRAY_COUNT(gRickScheduleData.points_22), 520, 352, 7, 0, 0 },
        { gRickScheduleData.points_23, ARRAY_COUNT(gRickScheduleData.points_23), 256, 152, 29, 0, 1 },
        { gRickScheduleData.points_24, ARRAY_COUNT(gRickScheduleData.points_24), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 228, 145, 2, 1, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gRickScheduleData.points_28, ARRAY_COUNT(gRickScheduleData.points_28), 104, 0, 7, 0, 0 },
        { gRickScheduleData.points_29, ARRAY_COUNT(gRickScheduleData.points_29), 340, 0, 2, 0, 0 },
        { gRickScheduleData.points_30, ARRAY_COUNT(gRickScheduleData.points_30), 228, 145, 2, 0, 0 },
        { gRickScheduleData.points_31, ARRAY_COUNT(gRickScheduleData.points_31), 632, 496, 5, 0, 0 },
        { gRickScheduleData.points_32, ARRAY_COUNT(gRickScheduleData.points_32), 104, 520, 7, 0, 0 },
    },
    // points_2
    {
        { 19, 240, 1 }, { 21, 144, 0 }, { 22, 216, 1 }, { 47, 776, 0 }, { 48, 184, 1 },
    },
    // points_4
    {
        { 1, 216, 1 }, { 26, 144, 0 }, { 27, 240, 1 }, { 29, 104, 0 }, { 49, 736, 1 },
    },
    // points_5
    {
        { 6, 152, 1 }, { 21, 472, 0 }, { 25, 248, 1 }, { 29, 572, 0 }, { 30, 227, 1 },
    },
    // points_6
    {
        { 1, 248, 1 }, { 5, 472, 0 }, { 9, 152, 1 }, { 40, 1248, 0 }, { 41, 128, 1 }, { 42, 1272, 0 }, { 47, 0, 1 },
    },
    // points_7
    {
        { 7, 536, 1 },
        { 32, 632, 0 },
        { 34, 488, 1 },
    },
    // points_9
    {
        { 2, 536, 1 },
        { 27, 1260, 0 },
        { 35, 736, 1 },
    },
    // points_10
    {
        { 5, 128, 1 }, { 6, 1248, 0 }, { 7, 152, 1 }, { 38, 472, 0 }, { 42, 248, 1 }, { 46, 572, 0 }, { 47, 227, 1 },
    },
    // points_11
    {
        { 3, 384, 1 },
        { 9, 376, 0 },
    },
    // points_12
    {
        { 304, 2, 120, 0, 1 },
        { 384, 2, 120, 1, 1 },
    },
    // points_13
    {
        { 6, 220, 0 },
        { 10, 480, 1 },
    },
    // points_14
    {
        { 5, 128, 1 }, { 6, 1248, 0 }, { 7, 152, 1 }, { 38, 472, 0 }, { 42, 248, 1 }, { 46, 572, 0 }, { 47, 227, 1 },
    },
    // points_15
    {
        { 1, 248, 1 }, { 5, 472, 0 }, { 9, 152, 1 }, { 16, 296, 0 }, { 18, 116, 1 },
    },
    // points_17
    {
        { 2, 152, 1 }, { 9, 472, 0 }, { 13, 248, 1 }, { 17, 572, 0 }, { 18, 227, 1 },
    },
    // points_18
    {
        { 1, 248, 1 },
        { 3, 520, 0 },
        { 7, 352, 1 },
    },
    // points_19
    {
        { 440, 2, 0, 0, 0 }, { 256, 2, 120, 2, 1 }, { 352, 2, 0, 0, 1 }, { 520, 2, 120, 3, 0 },
    },
    // points_20
    {
        { 4, 248, 1 },
        { 6, 572, 0 },
        { 7, 227, 1 },
    },
    // points_21
    {
        { 4, 248, 1 }, { 6, 472, 0 }, { 10, 152, 1 }, { 25, 104, 0 }, { 31, 0, 1 },
    },
    // points_22
    {
        { 4, 248, 1 }, { 6, 472, 0 }, { 10, 152, 1 }, { 41, 1248, 0 }, { 42, 128, 1 }, { 43, 1272, 0 }, { 48, 0, 1 },
    },
    // points_23
    {
        { 96, 2, 0, 0, 1 }, { 328, 2, 120, 3, 0 }, { 256, 2, 0, 0, 0 }, { 152, 2, 120, 0, 1 },
    },
    // points_24
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
    // points_28
    {
        { 20, 520, 1 },
    },
    // points_29
    {
        { 6, 145, 1 },
        { 10, 228, 0 },
    },
    // points_30
    {
        { 4, 340, 0 },
        { 10, 0, 1 },
    },
    // points_31
    {
        { 2, 536, 1 },
        { 24, 104, 0 },
        { 30, 704, 1 },
    },
    // points_32
    {
        { 15, 156, 1 }, { 30, 473, 0 }, { 35, 250, 1 }, { 39, 571, 0 }, { 40, 228, 1 },
    },
};
