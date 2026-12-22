#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "npc_schedule_doctor.hh"
#include "game_state.hh"

extern "C" u32 SelectDoctorSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_DOCTOR) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 2;
            return 5;
        }
        if (save.event_state.doctor_spouse_collapse_event_state == 1)
            return 4;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 7;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 9;
            return 8;
        }
        return 10;
    }

    // Stormy Wednesdays keep the zero returned by the special-date check in r0.
    register u32 route asm("r0");
    if (save.npcs.doctor.GetRivalEventCount() > 4) {
        u32 listed = IsNpcScheduleDateListed(season, day);
        route = listed;
        if (static_cast<u8>(listed))
            return 6;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 12;
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 11;
        } else {
            return 13;
        }
    } else if (spouse != 0 && spouse != ENTITY_DOCTOR) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 6;
        if (save.event_state.elli_and_doctor_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 12;
            return 11;
        }
        return 13;
    } else {
        u32 listed = IsNpcScheduleDateListed(season, day);
        route = listed;
        if (static_cast<u8>(listed)) {
            if (season == SEASON_FALL && day == DAY_13)
                return 3;
            return 6;
        }
        if (season == SEASON_SPRING && day == DAY_14) {
            if (save.npcs.GetBachelor(ENTITY_DOCTOR)->GetLove() >= LOVE_HEART_PURPLE_MIN)
                return 1;
            if (weekday == DAY_OF_WEEK_WEDNESDAY)
                return 12;
            return 13;
        }
        if (save.event_state.elli_and_doctor_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 12;
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 11;
        } else {
            route = 13;
        }
    }

    // Keep this exit separate from the earlier direct returns of route 13.
    asm ("" : "+r"(route));
    return route;
}

extern "C" DoctorScheduleData const gDoctorScheduleData = {
    // descriptor
    { SelectDoctorSchedule, ARRAY_COUNT(gDoctorScheduleData.table_choices), gDoctorScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gDoctorScheduleData.table_storage[0], &gDoctorScheduleData.table_storage[1], &gDoctorScheduleData.table_storage[2], &gDoctorScheduleData.table_storage[3], &gDoctorScheduleData.table_storage[4], &gDoctorScheduleData.table_storage[5], &gDoctorScheduleData.table_storage[6], &gDoctorScheduleData.table_storage[7], &gDoctorScheduleData.table_storage[8], &gDoctorScheduleData.table_storage[9], &gDoctorScheduleData.table_storage[10], &gDoctorScheduleData.table_storage[11], &gDoctorScheduleData.table_storage[12],
    },
    // table_storage
    {
        { ARRAY_COUNT(gDoctorScheduleData.entries_0), gDoctorScheduleData.entries_0 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_1), gDoctorScheduleData.entries_1 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_2), gDoctorScheduleData.entries_2 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_3), gDoctorScheduleData.entries_3 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_4), gDoctorScheduleData.entries_4 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_5), gDoctorScheduleData.entries_5 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_6), gDoctorScheduleData.entries_6 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_7), gDoctorScheduleData.entries_7 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_8), gDoctorScheduleData.entries_8 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_9), gDoctorScheduleData.entries_9 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_10), gDoctorScheduleData.entries_10 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_11), gDoctorScheduleData.entries_11 },
        { ARRAY_COUNT(gDoctorScheduleData.entries_12), gDoctorScheduleData.entries_12 },
    },
    // entries_0
    {
        { 0, &gDoctorScheduleData.payload_storage[16] },   /* 06:00 */
        { 60, &gDoctorScheduleData.payload_storage[18] },  /* 07:00 */
        { 112, &gDoctorScheduleData.payload_storage[23] }, /* 07:52 */
        { 162, &gDoctorScheduleData.payload_storage[1] },  /* 08:42 */
        { 780, &gDoctorScheduleData.payload_storage[0] },  /* 19:00 */
    },
    // entries_1
    {
        { 0, &gDoctorScheduleData.payload_storage[13] },    /* 06:00 */
        { 300, &gDoctorScheduleData.payload_storage[14] },  /* 11:00 */
        { 720, &gDoctorScheduleData.payload_storage[17] },  /* 18:00 */
        { 1080, &gDoctorScheduleData.payload_storage[15] }, /* 00:00 */
    },
    // entries_2
    {
        { 0, &gDoctorScheduleData.payload_storage[0] },    /* 06:00 */
        { 720, &gDoctorScheduleData.payload_storage[17] }, /* 18:00 */
    },
    // entries_3
    {
        { 0, &gDoctorScheduleData.payload_storage[15] }, /* 06:00 */
    },
    // entries_4
    {
        { 0, &gDoctorScheduleData.payload_storage[13] },   /* 06:00 */
        { 960, &gDoctorScheduleData.payload_storage[15] }, /* 22:00 */
    },
    // entries_5
    {
        { 0, &gDoctorScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_6
    {
        { 0, &gDoctorScheduleData.payload_storage[13] },   /* 06:00 */
        { 960, &gDoctorScheduleData.payload_storage[15] }, /* 22:00 */
    },
    // entries_7
    {
        { 0, &gDoctorScheduleData.payload_storage[13] },   /* 06:00 */
        { 58, &gDoctorScheduleData.payload_storage[19] },  /* 06:58 */
        { 79, &gDoctorScheduleData.payload_storage[11] },  /* 07:19 */
        { 238, &gDoctorScheduleData.payload_storage[12] }, /* 09:58 */
        { 259, &gDoctorScheduleData.payload_storage[1] },  /* 10:19 */
        { 419, &gDoctorScheduleData.payload_storage[7] },  /* 12:59 */
        { 447, &gDoctorScheduleData.payload_storage[8] },  /* 13:27 */
        { 561, &gDoctorScheduleData.payload_storage[20] }, /* 15:21 */
        { 589, &gDoctorScheduleData.payload_storage[21] }, /* 15:49 */
        { 610, &gDoctorScheduleData.payload_storage[13] }, /* 16:10 */
        { 960, &gDoctorScheduleData.payload_storage[15] }, /* 22:00 */
    },
    // entries_8
    {
        { 0, &gDoctorScheduleData.payload_storage[13] },   /* 06:00 */
        { 100, &gDoctorScheduleData.payload_storage[3] },  /* 07:40 */
        { 147, &gDoctorScheduleData.payload_storage[4] },  /* 08:27 */
        { 240, &gDoctorScheduleData.payload_storage[5] },  /* 10:00 */
        { 288, &gDoctorScheduleData.payload_storage[6] },  /* 10:48 */
        { 327, &gDoctorScheduleData.payload_storage[1] },  /* 11:27 */
        { 420, &gDoctorScheduleData.payload_storage[7] },  /* 13:00 */
        { 447, &gDoctorScheduleData.payload_storage[8] },  /* 13:27 */
        { 601, &gDoctorScheduleData.payload_storage[20] }, /* 16:01 */
        { 628, &gDoctorScheduleData.payload_storage[21] }, /* 16:28 */
        { 649, &gDoctorScheduleData.payload_storage[13] }, /* 16:49 */
        { 960, &gDoctorScheduleData.payload_storage[15] }, /* 22:00 */
    },
    // entries_9
    {
        { 0, &gDoctorScheduleData.payload_storage[13] },   /* 06:00 */
        { 107, &gDoctorScheduleData.payload_storage[22] }, /* 07:47 */
        { 128, &gDoctorScheduleData.payload_storage[23] }, /* 08:08 */
        { 180, &gDoctorScheduleData.payload_storage[1] },  /* 09:00 */
        { 780, &gDoctorScheduleData.payload_storage[24] }, /* 19:00 */
        { 832, &gDoctorScheduleData.payload_storage[21] }, /* 19:52 */
        { 843, &gDoctorScheduleData.payload_storage[13] }, /* 20:03 */
        { 960, &gDoctorScheduleData.payload_storage[15] }, /* 22:00 */
    },
    // entries_10
    {
        { 0, &gDoctorScheduleData.payload_storage[0] },    /* 06:00 */
        { 60, &gDoctorScheduleData.payload_storage[10] },  /* 07:00 */
        { 79, &gDoctorScheduleData.payload_storage[11] },  /* 07:19 */
        { 240, &gDoctorScheduleData.payload_storage[12] }, /* 10:00 */
        { 259, &gDoctorScheduleData.payload_storage[1] },  /* 10:19 */
        { 420, &gDoctorScheduleData.payload_storage[7] },  /* 13:00 */
        { 447, &gDoctorScheduleData.payload_storage[8] },  /* 13:27 */
        { 601, &gDoctorScheduleData.payload_storage[9] },  /* 16:01 */
        { 628, &gDoctorScheduleData.payload_storage[1] },  /* 16:28 */
        { 960, &gDoctorScheduleData.payload_storage[0] },  /* 22:00 */
    },
    // entries_11
    {
        { 0, &gDoctorScheduleData.payload_storage[0] },   /* 06:00 */
        { 60, &gDoctorScheduleData.payload_storage[2] },  /* 07:00 */
        { 100, &gDoctorScheduleData.payload_storage[3] }, /* 07:40 */
        { 147, &gDoctorScheduleData.payload_storage[4] }, /* 08:27 */
        { 240, &gDoctorScheduleData.payload_storage[5] }, /* 10:00 */
        { 288, &gDoctorScheduleData.payload_storage[6] }, /* 10:48 */
        { 327, &gDoctorScheduleData.payload_storage[1] }, /* 11:27 */
        { 420, &gDoctorScheduleData.payload_storage[7] }, /* 13:00 */
        { 447, &gDoctorScheduleData.payload_storage[8] }, /* 13:27 */
        { 601, &gDoctorScheduleData.payload_storage[9] }, /* 16:01 */
        { 628, &gDoctorScheduleData.payload_storage[1] }, /* 16:28 */
        { 960, &gDoctorScheduleData.payload_storage[0] }, /* 22:00 */
    },
    // entries_12
    {
        { 0, &gDoctorScheduleData.payload_storage[0] },   /* 06:00 */
        { 180, &gDoctorScheduleData.payload_storage[1] }, /* 09:00 */
        { 780, &gDoctorScheduleData.payload_storage[0] }, /* 19:00 */
    },
    // payload_storage
    {
        { gDoctorScheduleData.points_0, ARRAY_COUNT(gDoctorScheduleData.points_0), 192, 208, 20, 0, 1 },
        { nullptr, 0, 248, 91, 19, 0, 0 },
        { gDoctorScheduleData.points_2, ARRAY_COUNT(gDoctorScheduleData.points_2), 856, 164, 5, 0, 0 },
        { gDoctorScheduleData.points_3, ARRAY_COUNT(gDoctorScheduleData.points_3), 1200, 752, 0, 0, 0 },
        { gDoctorScheduleData.points_4, ARRAY_COUNT(gDoctorScheduleData.points_4), 256, 488, 0, 0, 1 },
        { gDoctorScheduleData.points_5, ARRAY_COUNT(gDoctorScheduleData.points_5), 256, 488, 0, 0, 0 },
        { gDoctorScheduleData.points_6, ARRAY_COUNT(gDoctorScheduleData.points_6), 1260, 704, 5, 0, 0 },
        { gDoctorScheduleData.points_7, ARRAY_COUNT(gDoctorScheduleData.points_7), 856, 164, 5, 0, 0 },
        { nullptr, 0, 144, 144, 25, 1, 0 },
        { gDoctorScheduleData.points_9, ARRAY_COUNT(gDoctorScheduleData.points_9), 276, 168, 5, 0, 0 },
        { gDoctorScheduleData.points_10, ARRAY_COUNT(gDoctorScheduleData.points_10), 856, 164, 5, 0, 0 },
        { nullptr, 0, 296, 155, 12, 1, 0 },
        { gDoctorScheduleData.points_12, ARRAY_COUNT(gDoctorScheduleData.points_12), 1232, 156, 5, 0, 0 },
        { gDoctorScheduleData.points_13, ARRAY_COUNT(gDoctorScheduleData.points_13), 256, 152, 29, 0, 1 },
        { gDoctorScheduleData.points_14, ARRAY_COUNT(gDoctorScheduleData.points_14), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 228, 145, 2, 1, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gDoctorScheduleData.points_18, ARRAY_COUNT(gDoctorScheduleData.points_18), 228, 145, 2, 0, 0 },
        { gDoctorScheduleData.points_19, ARRAY_COUNT(gDoctorScheduleData.points_19), 1260, 700, 5, 0, 0 },
        { gDoctorScheduleData.points_20, ARRAY_COUNT(gDoctorScheduleData.points_20), 276, 172, 5, 0, 0 },
        { gDoctorScheduleData.points_21, ARRAY_COUNT(gDoctorScheduleData.points_21), 104, 0, 7, 0, 0 },
        { gDoctorScheduleData.points_22, ARRAY_COUNT(gDoctorScheduleData.points_22), 104, 520, 7, 0, 0 },
        { gDoctorScheduleData.points_23, ARRAY_COUNT(gDoctorScheduleData.points_23), 104, 700, 5, 0, 0 },
        { gDoctorScheduleData.points_24, ARRAY_COUNT(gDoctorScheduleData.points_24), 856, 164, 5, 0, 0 },
    },
    // points_0
    {
        { 72, 2, 120, 2, 0 }, { 227, 2, 120, 0, 1 }, { 192, 2, 120, 3, 0 }, { 208, 2, 120, 2, 1 },
    },
    // points_2
    {
        { 2, 216, 1 }, { 18, 1248, 0 }, { 19, 240, 1 }, { 20, 1260, 0 }, { 40, 736, 1 },
    },
    // points_3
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
        { 44, 256, 0 },
        { 47, 488, 1 },
    },
    // points_4
    {
        { 216, 2, 0, 0, 0 }, { 552, 2, 120, 0, 1 }, { 488, 2, 0, 0, 1 }, { 256, 2, 120, 3, 0 },
    },
    // points_5
    {
        { 3, 568, 1 },
        { 21, 720, 0 },
        { 22, 592, 1 },
        { 23, 752, 0 },
        { 24, 624, 1 },
        { 25, 775, 0 },
        { 26, 656, 1 },
        { 27, 808, 0 },
        { 28, 680, 1 },
        { 29, 832, 0 },
        { 30, 704, 1 },
        { 31, 856, 0 },
        { 32, 728, 1 },
        { 34, 912, 0 },
        { 35, 752, 1 },
        { 48, 1216, 0 },
    },
    // points_6
    {
        { 19, 240, 1 }, { 20, 1248, 0 }, { 21, 216, 1 }, { 37, 856, 0 }, { 39, 164, 1 },
    },
    // points_7
    {
        { 2, 216, 1 },
        { 25, 276, 0 },
        { 27, 168, 1 },
    },
    // points_9
    {
        { 2, 216, 1 },
        { 25, 856, 0 },
        { 27, 164, 1 },
    },
    // points_10
    {
        { 2, 216, 1 },
        { 17, 1232, 0 },
        { 19, 156, 1 },
    },
    // points_12
    {
        { 2, 216, 1 },
        { 17, 856, 0 },
        { 19, 164, 1 },
    },
    // points_13
    {
        { 96, 2, 0, 0, 1 }, { 328, 2, 120, 3, 0 }, { 256, 2, 0, 0, 0 }, { 152, 2, 120, 0, 1 },
    },
    // points_14
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
    // points_18
    {
        { 4, 340, 0 },
        { 10, 0, 1 },
    },
    // points_19
    {
        { 15, 240, 1 }, { 16, 1248, 0 }, { 17, 216, 1 }, { 18, 1232, 0 }, { 20, 156, 1 },
    },
    // points_20
    {
        { 2, 216, 1 }, { 7, 144, 0 }, { 8, 240, 1 }, { 9, 104, 0 }, { 27, 736, 1 },
    },
    // points_21
    {
        { 20, 520, 1 },
    },
    // points_22
    {
        { 20, 0, 1 },
    },
    // points_23
    {
        { 18, 240, 1 }, { 19, 144, 0 }, { 20, 216, 1 }, { 49, 856, 0 }, { 51, 168, 1 },
    },
    // points_24
    {
        { 2, 216, 1 }, { 29, 144, 0 }, { 30, 240, 1 }, { 32, 104, 0 }, { 51, 736, 1 },
    },
};
