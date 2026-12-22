#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "npc_schedule_gray.hh"
#include "game_state.hh"

extern "C" u32 SelectGraySchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    u32 count = save.npcs.gray.GetRivalEventCount();
    if (spouse == ENTITY_GRAY) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 11;
            return 14;
        }
        if (save.event_state.gray_spouse_collapse_event_state == 1)
            return 13;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 15;
        return 16;
    }
    if (save.npcs.gray.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 9;
        if (weekday == DAY_OF_WEEK_THURSDAY) {
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 7;
            return 6;
        }
        return 5;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
        if (spouse != 0 && spouse != ENTITY_DOCTOR)
            return 8;
        if (season == SEASON_FALL && day == DAY_13)
            return 12;
        return 8;
    }
    if (season == SEASON_SPRING && day == DAY_14) {
        if (save.npcs.GetBachelor(ENTITY_GRAY)->GetLove() >= LOVE_HEART_PURPLE_MIN)
            return 10;
        if (count != 0) {
            if (weekday == DAY_OF_WEEK_MONDAY)
                return 3;
            if (weekday == DAY_OF_WEEK_THURSDAY)
                return 4;
            return 2;
        }
        return 1;
    }
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    if (count != 0) {
        if (weekday == DAY_OF_WEEK_MONDAY)
            return 3;
        if (weekday == DAY_OF_WEEK_THURSDAY)
            return 4;
        return 2;
    }
    return 1;
}

extern "C" GrayScheduleData const gGrayScheduleData = {
    // descriptor
    {
        SelectGraySchedule,
        ARRAY_COUNT(gGrayScheduleData.table_choices),
        gGrayScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gGrayScheduleData.table_storage[0],
        &gGrayScheduleData.table_storage[1],
        &gGrayScheduleData.table_storage[2],
        &gGrayScheduleData.table_storage[3],
        &gGrayScheduleData.table_storage[4],
        &gGrayScheduleData.table_storage[5],
        &gGrayScheduleData.table_storage[6],
        &gGrayScheduleData.table_storage[7],
        &gGrayScheduleData.table_storage[8],
        &gGrayScheduleData.table_storage[9],
        &gGrayScheduleData.table_storage[10],
        &gGrayScheduleData.table_storage[11],
        &gGrayScheduleData.table_storage[12],
        &gGrayScheduleData.table_storage[13],
        &gGrayScheduleData.table_storage[14],
        &gGrayScheduleData.table_storage[15],
    },
    // table_storage
    {
        { ARRAY_COUNT(gGrayScheduleData.entries_0), gGrayScheduleData.entries_0 },
        { ARRAY_COUNT(gGrayScheduleData.entries_1), gGrayScheduleData.entries_1 },
        { ARRAY_COUNT(gGrayScheduleData.entries_2), gGrayScheduleData.entries_2 },
        { ARRAY_COUNT(gGrayScheduleData.entries_3), gGrayScheduleData.entries_3 },
        { ARRAY_COUNT(gGrayScheduleData.entries_4), gGrayScheduleData.entries_4 },
        { ARRAY_COUNT(gGrayScheduleData.entries_5), gGrayScheduleData.entries_5 },
        { ARRAY_COUNT(gGrayScheduleData.entries_6), gGrayScheduleData.entries_6 },
        { ARRAY_COUNT(gGrayScheduleData.entries_7), gGrayScheduleData.entries_7 },
        { ARRAY_COUNT(gGrayScheduleData.entries_8), gGrayScheduleData.entries_8 },
        { ARRAY_COUNT(gGrayScheduleData.entries_9), gGrayScheduleData.entries_9 },
        { ARRAY_COUNT(gGrayScheduleData.entries_10), gGrayScheduleData.entries_10 },
        { ARRAY_COUNT(gGrayScheduleData.entries_11), gGrayScheduleData.entries_11 },
        { ARRAY_COUNT(gGrayScheduleData.entries_12), gGrayScheduleData.entries_12 },
        { ARRAY_COUNT(gGrayScheduleData.entries_13), gGrayScheduleData.entries_13 },
        { ARRAY_COUNT(gGrayScheduleData.entries_14), gGrayScheduleData.entries_14 },
        { ARRAY_COUNT(gGrayScheduleData.entries_15), gGrayScheduleData.entries_15 },
    },
    // entries_0
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
        { 0x0000003F, &gGrayScheduleData.payload_storage[1] },
        { 0x00000062, &gGrayScheduleData.payload_storage[2] },
        { 0x00000068, &gGrayScheduleData.payload_storage[12] },
        { 0x000000B4, &gGrayScheduleData.payload_storage[3] },
        { 0x000000C8, &gGrayScheduleData.payload_storage[4] },
        { 0x000000F7, &gGrayScheduleData.payload_storage[5] },
        { 0x000001A4, &gGrayScheduleData.payload_storage[6] },
        { 0x000001B4, &gGrayScheduleData.payload_storage[7] },
        { 0x000001D2, &gGrayScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
        { 0x0000003F, &gGrayScheduleData.payload_storage[1] },
        { 0x00000062, &gGrayScheduleData.payload_storage[4] },
        { 0x00000091, &gGrayScheduleData.payload_storage[5] },
        { 0x000001A4, &gGrayScheduleData.payload_storage[6] },
        { 0x000001B4, &gGrayScheduleData.payload_storage[9] },
        { 0x000001D1, &gGrayScheduleData.payload_storage[10] },
        { 0x00000258, &gGrayScheduleData.payload_storage[11] },
        { 0x00000285, &gGrayScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
        { 0x0000003F, &gGrayScheduleData.payload_storage[1] },
        { 0x00000062, &gGrayScheduleData.payload_storage[4] },
        { 0x00000091, &gGrayScheduleData.payload_storage[5] },
        { 0x000001A4, &gGrayScheduleData.payload_storage[6] },
        { 0x000001B4, &gGrayScheduleData.payload_storage[7] },
        { 0x000001D2, &gGrayScheduleData.payload_storage[0] },
    },
    // entries_3
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
        { 0x0000003F, &gGrayScheduleData.payload_storage[1] },
        { 0x00000062, &gGrayScheduleData.payload_storage[13] },
        { 0x0000006C, &gGrayScheduleData.payload_storage[14] },
        { 0x000000F1, &gGrayScheduleData.payload_storage[15] },
        { 0x000000FC, &gGrayScheduleData.payload_storage[16] },
        { 0x00000121, &gGrayScheduleData.payload_storage[5] },
        { 0x000001A4, &gGrayScheduleData.payload_storage[6] },
        { 0x000001B4, &gGrayScheduleData.payload_storage[9] },
        { 0x000001D1, &gGrayScheduleData.payload_storage[10] },
        { 0x00000258, &gGrayScheduleData.payload_storage[11] },
        { 0x00000285, &gGrayScheduleData.payload_storage[0] },
    },
    // entries_4
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[17] },
        { 0x0000003C, &gGrayScheduleData.payload_storage[19] },
        { 0x00000056, &gGrayScheduleData.payload_storage[20] },
        { 0x00000066, &gGrayScheduleData.payload_storage[5] },
        { 0x000001A4, &gGrayScheduleData.payload_storage[6] },
        { 0x000001B4, &gGrayScheduleData.payload_storage[9] },
        { 0x000001D1, &gGrayScheduleData.payload_storage[10] },
        { 0x00000258, &gGrayScheduleData.payload_storage[21] },
        { 0x00000261, &gGrayScheduleData.payload_storage[17] },
        { 0x000003C0, &gGrayScheduleData.payload_storage[18] },
    },
    // entries_5
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[18] },
        { 0x0000003C, &gGrayScheduleData.payload_storage[17] },
        { 0x000001A7, &gGrayScheduleData.payload_storage[19] },
        { 0x000001C1, &gGrayScheduleData.payload_storage[13] },
        { 0x000001CB, &gGrayScheduleData.payload_storage[14] },
        { 0x0000025A, &gGrayScheduleData.payload_storage[15] },
        { 0x00000265, &gGrayScheduleData.payload_storage[8] },
        { 0x0000027F, &gGrayScheduleData.payload_storage[17] },
        { 0x000003C0, &gGrayScheduleData.payload_storage[18] },
    },
    // entries_6
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[18] },
        { 0x0000003C, &gGrayScheduleData.payload_storage[17] },
        { 0x000001A7, &gGrayScheduleData.payload_storage[19] },
        { 0x000001C1, &gGrayScheduleData.payload_storage[20] },
        { 0x000001D1, &gGrayScheduleData.payload_storage[5] },
        { 0x0000025B, &gGrayScheduleData.payload_storage[6] },
        { 0x0000026B, &gGrayScheduleData.payload_storage[8] },
        { 0x00000285, &gGrayScheduleData.payload_storage[17] },
        { 0x000003C0, &gGrayScheduleData.payload_storage[18] },
    },
    // entries_7
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
    },
    // entries_8
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[18] },
    },
    // entries_9
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
        { 0x000001D5, &gGrayScheduleData.payload_storage[27] },
        { 0x000001E0, &gGrayScheduleData.payload_storage[25] },
        { 0x0000021C, &gGrayScheduleData.payload_storage[28] },
        { 0x00000228, &gGrayScheduleData.payload_storage[0] },
    },
    // entries_10
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[22] },
        { 0x0000012C, &gGrayScheduleData.payload_storage[23] },
        { 0x000002D0, &gGrayScheduleData.payload_storage[26] },
        { 0x00000438, &gGrayScheduleData.payload_storage[24] },
    },
    // entries_11
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[0] },
        { 0x000002D0, &gGrayScheduleData.payload_storage[26] },
    },
    // entries_12
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[24] },
    },
    // entries_13
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[22] },
        { 0x000003FC, &gGrayScheduleData.payload_storage[24] },
    },
    // entries_14
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[22] },
        { 0x000003C0, &gGrayScheduleData.payload_storage[24] },
    },
    // entries_15
    {
        { 0x00000000, &gGrayScheduleData.payload_storage[22] },
        { 0x00000054, &gGrayScheduleData.payload_storage[2] },
        { 0x00000068, &gGrayScheduleData.payload_storage[12] },
        { 0x000000B4, &gGrayScheduleData.payload_storage[3] },
        { 0x000000C8, &gGrayScheduleData.payload_storage[4] },
        { 0x000000F7, &gGrayScheduleData.payload_storage[5] },
        { 0x000001A4, &gGrayScheduleData.payload_storage[29] },
        { 0x000001BC, &gGrayScheduleData.payload_storage[22] },
        { 0x000003C0, &gGrayScheduleData.payload_storage[24] },
    },
    // payload_storage
    {
        { nullptr, 0, 208, 176, 23, 3, 0 },
        { gGrayScheduleData.points_1, ARRAY_COUNT(gGrayScheduleData.points_1), 632, 488, 5, 0, 0 },
        { gGrayScheduleData.points_2, ARRAY_COUNT(gGrayScheduleData.points_2), 220, 0, 6, 0, 0 },
        { gGrayScheduleData.points_3, ARRAY_COUNT(gGrayScheduleData.points_3), 148, 80, 6, 0, 0 },
        { gGrayScheduleData.points_4, ARRAY_COUNT(gGrayScheduleData.points_4), 1272, 0, 7, 0, 0 },
        { gGrayScheduleData.points_5, ARRAY_COUNT(gGrayScheduleData.points_5), 72, 144, 38, 0, 1 },
        { gGrayScheduleData.points_6, ARRAY_COUNT(gGrayScheduleData.points_6), 296, 116, 7, 0, 0 },
        { gGrayScheduleData.points_7, ARRAY_COUNT(gGrayScheduleData.points_7), 104, 704, 5, 0, 0 },
        { gGrayScheduleData.points_8, ARRAY_COUNT(gGrayScheduleData.points_8), 104, 704, 5, 0, 0 },
        { gGrayScheduleData.points_9, ARRAY_COUNT(gGrayScheduleData.points_9), 104, 704, 5, 0, 0 },
        { nullptr, 0, 58, 136, 24, 2, 0 },
        { gGrayScheduleData.points_11, ARRAY_COUNT(gGrayScheduleData.points_11), 276, 168, 5, 0, 0 },
        { nullptr, 0, 148, 80, 6, 1, 0 },
        { gGrayScheduleData.points_13, ARRAY_COUNT(gGrayScheduleData.points_13), 240, 480, 8, 0, 0 },
        { nullptr, 0, 232, 256, 8, 1, 0 },
        { gGrayScheduleData.points_15, ARRAY_COUNT(gGrayScheduleData.points_15), 232, 256, 8, 0, 0 },
        { gGrayScheduleData.points_16, ARRAY_COUNT(gGrayScheduleData.points_16), 812, 512, 7, 0, 0 },
        { nullptr, 0, 128, 80, 26, 0, 0 },
        { nullptr, 0, 120, 72, 27, 2, 0 },
        { gGrayScheduleData.points_19, ARRAY_COUNT(gGrayScheduleData.points_19), 200, 160, 5, 0, 0 },
        { gGrayScheduleData.points_20, ARRAY_COUNT(gGrayScheduleData.points_20), 104, 0, 7, 0, 0 },
        { gGrayScheduleData.points_21, ARRAY_COUNT(gGrayScheduleData.points_21), 276, 168, 5, 0, 0 },
        { gGrayScheduleData.points_22, ARRAY_COUNT(gGrayScheduleData.points_22), 256, 152, 29, 0, 1 },
        { gGrayScheduleData.points_23, ARRAY_COUNT(gGrayScheduleData.points_23), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 228, 145, 2, 1, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gGrayScheduleData.points_27, ARRAY_COUNT(gGrayScheduleData.points_27), 340, 0, 2, 0, 0 },
        { gGrayScheduleData.points_28, ARRAY_COUNT(gGrayScheduleData.points_28), 228, 145, 2, 0, 0 },
        { gGrayScheduleData.points_29, ARRAY_COUNT(gGrayScheduleData.points_29), 296, 116, 7, 0, 0 },
    },
    // points_1
    {
        { 2, 536, 1 },
        { 27, 1260, 0 },
        { 35, 736, 1 },
    },
    // points_2
    {
        { 3, 80, 1 },
        { 6, 148, 0 },
    },
    // points_3
    {
        { 3, 224, 0 },
        { 20, 480, 1 },
    },
    // points_4
    {
        { 5, 128, 1 }, { 6, 1248, 0 }, { 7, 152, 1 }, { 45, 296, 0 }, { 47, 116, 1 },
    },
    // points_5
    {
        { 24, 2, 0, 0, 0 }, { 80, 2, 120, 3, 1 }, { 144, 2, 0, 0, 1 }, { 72, 2, 120, 1, 0 },
    },
    // points_6
    {
        { 2, 152, 1 },
        { 10, 104, 0 },
        { 16, 0, 1 },
    },
    // points_7
    {
        { 7, 536, 1 },
        { 28, 632, 0 },
        { 30, 488, 1 },
    },
    // points_8
    {
        { 19, 240, 1 }, { 21, 144, 0 }, { 22, 216, 1 }, { 24, 200, 0 }, { 26, 160, 1 },
    },
    // points_9
    {
        { 19, 240, 1 }, { 21, 144, 0 }, { 22, 216, 1 }, { 27, 276, 0 }, { 29, 168, 1 },
    },
    // points_11
    {
        { 2, 216, 1 }, { 23, 808, 0 }, { 36, 536, 1 }, { 43, 632, 0 }, { 45, 488, 1 },
    },
    // points_13
    {
        { 9, 256, 1 },
        { 10, 232, 0 },
    },
    // points_15
    {
        { 1, 240, 0 },
        { 11, 512, 1 },
    },
    // points_16
    {
        { 14, 152, 1 },
        { 35, 296, 0 },
        { 37, 116, 1 },
    },
    // points_19
    {
        { 2, 216, 1 }, { 4, 144, 0 }, { 5, 240, 1 }, { 6, 104, 0 }, { 26, 736, 1 },
    },
    // points_20
    {
        { 6, 152, 1 },
        { 14, 296, 0 },
        { 16, 116, 1 },
    },
    // points_21
    {
        { 2, 216, 1 },
        { 7, 200, 0 },
        { 9, 160, 1 },
    },
    // points_22
    {
        { 96, 2, 0, 0, 1 }, { 328, 2, 120, 3, 0 }, { 256, 2, 0, 0, 0 }, { 152, 2, 120, 0, 1 },
    },
    // points_23
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
    // points_27
    {
        { 6, 145, 1 },
        { 10, 228, 0 },
    },
    // points_28
    {
        { 4, 340, 0 },
        { 10, 0, 1 },
    },
    // points_29
    {
        { 2, 154, 1 },
        { 10, 104, 0 },
        { 23, 520, 1 },
    },
};
