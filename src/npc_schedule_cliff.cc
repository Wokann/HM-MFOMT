#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "npc_schedule_cliff.hh"
#include "game_state.hh"

extern "C" u32 SelectCliffSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 year = date.year;
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_CLIFF) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 7;
            return 10;
        }
        if (save.event_state.cliff_spouse_collapse_event_state == 1)
            return 9;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 5;
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 11;
        return 12;
    }
    if (save.npcs.cliff.GetRivalEventCount() > 4) {
        if (save.event_state.told_cliff_about_grape_harvest_job) {
            if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
                return 4;
            if (weekday == DAY_OF_WEEK_SATURDAY)
                return 3;
            return 2;
        }
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        return 1;
    }
    if (year > 1 || (year == 1 && season == SEASON_WINTER && day > DAY_28)
        || save.event_state.cliff_leaves_mineral_town_event_state == 1) {
        if (!save.event_state.told_cliff_about_grape_harvest_job)
            return 0;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if ((spouse == 0 || spouse == ENTITY_CLIFF) && season == SEASON_FALL && day == DAY_13)
                return 8;
            return 4;
        }
        if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
            return 0;
        if (season == SEASON_SPRING && day == DAY_14) {
            if (save.npcs.GetBachelor(ENTITY_CLIFF)->GetLove() >= LOVE_HEART_PURPLE_MIN)
                return 6;
            if (weekday == DAY_OF_WEEK_SATURDAY)
                return 3;
            return 2;
        }
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 3;
        return 2;
    }
    if (save.event_state.cliff_collapse_followup_event_state == 1)
        return 13;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
        if ((spouse == 0 || spouse == ENTITY_CLIFF) && season == SEASON_FALL && day == DAY_13)
            return 8;
        return 4;
    }
    if (save.event_state.told_cliff_about_grape_harvest_job) {
        if (season == SEASON_SPRING && day == DAY_14) {
            if (save.npcs.GetBachelor(ENTITY_CLIFF)->GetLove() >= LOVE_HEART_PURPLE_MIN)
                return 6;
            if (weekday == DAY_OF_WEEK_SATURDAY)
                return 3;
            return 2;
        }
        if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 3;
        return 2;
    }
    if (season == SEASON_SPRING && day == DAY_14) {
        if (save.npcs.GetBachelor(ENTITY_CLIFF)->GetLove() >= LOVE_HEART_PURPLE_MIN)
            return 6;
    }
    return 1;
}

extern "C" CliffScheduleData const gCliffScheduleData = {
    // descriptor
    { SelectCliffSchedule, ARRAY_COUNT(gCliffScheduleData.table_choices), gCliffScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gCliffScheduleData.table_storage[0], &gCliffScheduleData.table_storage[1], &gCliffScheduleData.table_storage[2], &gCliffScheduleData.table_storage[3], &gCliffScheduleData.table_storage[4], &gCliffScheduleData.table_storage[5], &gCliffScheduleData.table_storage[6], &gCliffScheduleData.table_storage[7], &gCliffScheduleData.table_storage[8], &gCliffScheduleData.table_storage[9], &gCliffScheduleData.table_storage[10], &gCliffScheduleData.table_storage[11], &gCliffScheduleData.table_storage[12],
    },
    // table_storage
    {
        { ARRAY_COUNT(gCliffScheduleData.entries_0), gCliffScheduleData.entries_0 },
        { ARRAY_COUNT(gCliffScheduleData.entries_1), gCliffScheduleData.entries_1 },
        { ARRAY_COUNT(gCliffScheduleData.entries_2), gCliffScheduleData.entries_2 },
        { ARRAY_COUNT(gCliffScheduleData.entries_3), gCliffScheduleData.entries_3 },
        { ARRAY_COUNT(gCliffScheduleData.entries_4), gCliffScheduleData.entries_4 },
        { ARRAY_COUNT(gCliffScheduleData.entries_5), gCliffScheduleData.entries_5 },
        { ARRAY_COUNT(gCliffScheduleData.entries_6), gCliffScheduleData.entries_6 },
        { ARRAY_COUNT(gCliffScheduleData.entries_7), gCliffScheduleData.entries_7 },
        { ARRAY_COUNT(gCliffScheduleData.entries_8), gCliffScheduleData.entries_8 },
        { ARRAY_COUNT(gCliffScheduleData.entries_9), gCliffScheduleData.entries_9 },
        { ARRAY_COUNT(gCliffScheduleData.entries_10), gCliffScheduleData.entries_10 },
        { ARRAY_COUNT(gCliffScheduleData.entries_11), gCliffScheduleData.entries_11 },
        { ARRAY_COUNT(gCliffScheduleData.entries_12), gCliffScheduleData.entries_12 },
    },
    // entries_0
    {
        { 0, &gCliffScheduleData.payload_storage[0] },   /* 06:00 */
        { 180, &gCliffScheduleData.payload_storage[1] }, /* 09:00 */
        { 224, &gCliffScheduleData.payload_storage[2] }, /* 09:44 */
        { 605, &gCliffScheduleData.payload_storage[3] }, /* 16:05 */
        { 646, &gCliffScheduleData.payload_storage[0] }, /* 16:46 */
    },
    // entries_1
    {
        { 0, &gCliffScheduleData.payload_storage[0] },   /* 06:00 */
        { 240, &gCliffScheduleData.payload_storage[4] }, /* 10:00 */
        { 265, &gCliffScheduleData.payload_storage[5] }, /* 10:25 */
        { 420, &gCliffScheduleData.payload_storage[6] }, /* 13:00 */
        { 427, &gCliffScheduleData.payload_storage[7] }, /* 13:07 */
        { 600, &gCliffScheduleData.payload_storage[8] }, /* 16:00 */
        { 667, &gCliffScheduleData.payload_storage[2] }, /* 17:07 */
        { 783, &gCliffScheduleData.payload_storage[3] }, /* 19:03 */
        { 824, &gCliffScheduleData.payload_storage[0] }, /* 19:44 */
    },
    // entries_2
    {
        { 0, &gCliffScheduleData.payload_storage[0] },    /* 06:00 */
        { 420, &gCliffScheduleData.payload_storage[9] },  /* 13:00 */
        { 611, &gCliffScheduleData.payload_storage[1] },  /* 16:11 */
        { 655, &gCliffScheduleData.payload_storage[2] },  /* 16:55 */
        { 780, &gCliffScheduleData.payload_storage[10] }, /* 19:00 */
        { 824, &gCliffScheduleData.payload_storage[0] },  /* 19:44 */
    },
    // entries_3
    {
        { 0, &gCliffScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_4
    {
        { 0, &gCliffScheduleData.payload_storage[12] },   /* 06:00 */
        { 900, &gCliffScheduleData.payload_storage[14] }, /* 21:00 */
    },
    // entries_5
    {
        { 0, &gCliffScheduleData.payload_storage[0] },    /* 06:00 */
        { 109, &gCliffScheduleData.payload_storage[17] }, /* 07:49 */
        { 120, &gCliffScheduleData.payload_storage[15] }, /* 08:00 */
        { 180, &gCliffScheduleData.payload_storage[18] }, /* 09:00 */
        { 191, &gCliffScheduleData.payload_storage[0] },  /* 09:11 */
    },
    // entries_6
    {
        { 0, &gCliffScheduleData.payload_storage[12] },    /* 06:00 */
        { 300, &gCliffScheduleData.payload_storage[13] },  /* 11:00 */
        { 720, &gCliffScheduleData.payload_storage[16] },  /* 18:00 */
        { 1080, &gCliffScheduleData.payload_storage[14] }, /* 00:00 */
    },
    // entries_7
    {
        { 0, &gCliffScheduleData.payload_storage[0] },    /* 06:00 */
        { 720, &gCliffScheduleData.payload_storage[16] }, /* 18:00 */
    },
    // entries_8
    {
        { 0, &gCliffScheduleData.payload_storage[14] }, /* 06:00 */
    },
    // entries_9
    {
        { 0, &gCliffScheduleData.payload_storage[12] },    /* 06:00 */
        { 1054, &gCliffScheduleData.payload_storage[14] }, /* 23:34 */
    },
    // entries_10
    {
        { 0, &gCliffScheduleData.payload_storage[12] },   /* 06:00 */
        { 399, &gCliffScheduleData.payload_storage[19] }, /* 12:39 */
        { 420, &gCliffScheduleData.payload_storage[9] },  /* 13:00 */
        { 611, &gCliffScheduleData.payload_storage[1] },  /* 16:11 */
        { 655, &gCliffScheduleData.payload_storage[2] },  /* 16:55 */
        { 780, &gCliffScheduleData.payload_storage[23] }, /* 19:00 */
        { 803, &gCliffScheduleData.payload_storage[20] }, /* 19:23 */
        { 871, &gCliffScheduleData.payload_storage[12] }, /* 20:31 */
        { 900, &gCliffScheduleData.payload_storage[14] }, /* 21:00 */
    },
    // entries_11
    {
        { 0, &gCliffScheduleData.payload_storage[12] },   /* 06:00 */
        { 225, &gCliffScheduleData.payload_storage[21] }, /* 09:45 */
        { 246, &gCliffScheduleData.payload_storage[22] }, /* 10:06 */
        { 265, &gCliffScheduleData.payload_storage[5] },  /* 10:25 */
        { 420, &gCliffScheduleData.payload_storage[6] },  /* 13:00 */
        { 427, &gCliffScheduleData.payload_storage[7] },  /* 13:07 */
        { 600, &gCliffScheduleData.payload_storage[8] },  /* 16:00 */
        { 667, &gCliffScheduleData.payload_storage[2] },  /* 17:07 */
        { 780, &gCliffScheduleData.payload_storage[23] }, /* 19:00 */
        { 806, &gCliffScheduleData.payload_storage[20] }, /* 19:26 */
        { 874, &gCliffScheduleData.payload_storage[12] }, /* 20:34 */
        { 900, &gCliffScheduleData.payload_storage[14] }, /* 21:00 */
    },
    // entries_12
    {
        { 0, &gCliffScheduleData.payload_storage[11] }, /* 06:00 */
    },
    // payload_storage
    {
        { nullptr, 0, 272, 72, 23, 0, 0 },
        { gCliffScheduleData.points_1, ARRAY_COUNT(gCliffScheduleData.points_1), 632, 488, 5, 0, 0 },
        { nullptr, 0, 104, 155, 12, 1, 0 },
        { gCliffScheduleData.points_3, ARRAY_COUNT(gCliffScheduleData.points_3), 1232, 156, 5, 0, 0 },
        { gCliffScheduleData.points_4, ARRAY_COUNT(gCliffScheduleData.points_4), 632, 488, 5, 0, 0 },
        { gCliffScheduleData.points_5, ARRAY_COUNT(gCliffScheduleData.points_5), 176, 88, 34, 0, 1 },
        { gCliffScheduleData.points_6, ARRAY_COUNT(gCliffScheduleData.points_6), 314, 456, 5, 0, 0 },
        { nullptr, 0, 456, 476, 5, 1, 0 },
        { gCliffScheduleData.points_8, ARRAY_COUNT(gCliffScheduleData.points_8), 456, 476, 5, 0, 0 },
        { nullptr, 0, 64, 136, 21, 0, 0 },
        { gCliffScheduleData.points_10, ARRAY_COUNT(gCliffScheduleData.points_10), 1232, 160, 5, 0, 0 },
        { nullptr, 0, 432, 232, 19, 0, 0 },
        { gCliffScheduleData.points_12, ARRAY_COUNT(gCliffScheduleData.points_12), 256, 152, 29, 0, 1 },
        { gCliffScheduleData.points_13, ARRAY_COUNT(gCliffScheduleData.points_13), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 228, 145, 2, 1, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gCliffScheduleData.points_17, ARRAY_COUNT(gCliffScheduleData.points_17), 340, 0, 2, 0, 0 },
        { gCliffScheduleData.points_18, ARRAY_COUNT(gCliffScheduleData.points_18), 228, 145, 2, 0, 0 },
        { gCliffScheduleData.points_19, ARRAY_COUNT(gCliffScheduleData.points_19), 104, 520, 7, 0, 0 },
        { gCliffScheduleData.points_20, ARRAY_COUNT(gCliffScheduleData.points_20), 1272, 21, 7, 0, 0 },
        { gCliffScheduleData.points_21, ARRAY_COUNT(gCliffScheduleData.points_21), 104, 520, 7, 0, 0 },
        { gCliffScheduleData.points_22, ARRAY_COUNT(gCliffScheduleData.points_22), 104, 700, 5, 0, 0 },
        { gCliffScheduleData.points_23, ARRAY_COUNT(gCliffScheduleData.points_23), 1232, 156, 5, 0, 0 },
    },
    // points_1
    {
        { 2, 536, 1 }, { 27, 1260, 0 }, { 39, 240, 1 }, { 40, 1248, 0 }, { 41, 216, 1 }, { 42, 1232, 0 }, { 44, 156, 1 },
    },
    // points_3
    {
        { 2, 216, 1 }, { 19, 808, 0 }, { 32, 536, 1 }, { 39, 632, 0 }, { 41, 488, 1 },
    },
    // points_4
    {
        { 2, 536, 1 }, { 18, 232, 0 }, { 20, 480, 1 }, { 21, 265, 0 }, { 22, 476, 1 }, { 24, 316, 0 }, { 25, 460, 1 },
    },
    // points_5
    {
        { 208, 2, 120, 1, 0 },
        { 176, 2, 120, 1, 0 },
    },
    // points_6
    {
        { 1, 476, 1 },
        { 7, 456, 0 },
    },
    // points_8
    {
        { 8, 265, 0 },
        { 9, 496, 1 },
        { 10, 232, 0 },
        { 12, 536, 1 },
        { 35, 808, 0 },
        { 48, 216, 1 },
        { 65, 1232, 0 },
        { 67, 156, 1 },
    },
    // points_10
    {
        { 2, 216, 1 }, { 3, 1248, 0 }, { 4, 240, 1 }, { 5, 1260, 0 }, { 17, 536, 1 }, { 42, 632, 0 }, { 44, 488, 1 },
    },
    // points_12
    {
        { 96, 2, 0, 0, 1 }, { 328, 2, 120, 3, 0 }, { 256, 2, 0, 0, 0 }, { 152, 2, 120, 0, 1 },
    },
    // points_13
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
    // points_17
    {
        { 6, 145, 1 },
        { 10, 228, 0 },
    },
    // points_18
    {
        { 4, 340, 0 },
        { 10, 0, 1 },
    },
    // points_19
    {
        { 12, 156, 1 }, { 59, 1248, 0 }, { 60, 128, 1 }, { 61, 1272, 0 }, { 65, 21, 1 },
    },
    // points_20
    {
        { 4, 128, 1 }, { 5, 1248, 0 }, { 6, 156, 1 }, { 53, 104, 0 }, { 67, 520, 1 },
    },
    // points_21
    {
        { 20, 0, 1 },
    },
    // points_22
    {
        { 6, 541, 1 }, { 11, 232, 0 }, { 13, 480, 1 }, { 14, 265, 0 }, { 15, 476, 1 }, { 17, 316, 0 }, { 18, 460, 1 },
    },
    // points_23
    {
        { 2, 216, 1 }, { 3, 1248, 0 }, { 4, 240, 1 }, { 5, 1260, 0 }, { 22, 680, 1 },
    },
};
