#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "npc_schedule_kai.hh"
#include "game_state.hh"

extern "C" u32 SelectKaiSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_KAI) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 5;
            return 7;
        }
        if (save.event_state.kai_spouse_collapse_event_state == 1)
            return 6;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 8;
        if (weekday == DAY_OF_WEEK_SUNDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 10;
            return 9;
        }
        return 11;
    }
    if (season == SEASON_SUMMER) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        if (!save.event_state.popuri_and_kai_rival_wedding_routing_state) {
            if (weekday == DAY_OF_WEEK_SUNDAY) {
                if (save.clock.weather_today == WEATHER_SUNNY)
                    return 2;
                return 3;
            }
            return 1;
        }
    }
    return 0;
}

extern "C" KaiScheduleData const gKaiScheduleData = {
    // descriptor
    {
        SelectKaiSchedule,
        ARRAY_COUNT(gKaiScheduleData.table_choices),
        gKaiScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gKaiScheduleData.table_storage[0],
        &gKaiScheduleData.table_storage[1],
        &gKaiScheduleData.table_storage[2],
        &gKaiScheduleData.table_storage[3],
        &gKaiScheduleData.table_storage[4],
        &gKaiScheduleData.table_storage[5],
        &gKaiScheduleData.table_storage[6],
        &gKaiScheduleData.table_storage[7],
        &gKaiScheduleData.table_storage[8],
        &gKaiScheduleData.table_storage[9],
        &gKaiScheduleData.table_storage[10],
    },
    // table_storage
    {
        { ARRAY_COUNT(gKaiScheduleData.entries_0), gKaiScheduleData.entries_0 },
        { ARRAY_COUNT(gKaiScheduleData.entries_1), gKaiScheduleData.entries_1 },
        { ARRAY_COUNT(gKaiScheduleData.entries_2), gKaiScheduleData.entries_2 },
        { ARRAY_COUNT(gKaiScheduleData.entries_3), gKaiScheduleData.entries_3 },
        { ARRAY_COUNT(gKaiScheduleData.entries_4), gKaiScheduleData.entries_4 },
        { ARRAY_COUNT(gKaiScheduleData.entries_5), gKaiScheduleData.entries_5 },
        { ARRAY_COUNT(gKaiScheduleData.entries_6), gKaiScheduleData.entries_6 },
        { ARRAY_COUNT(gKaiScheduleData.entries_7), gKaiScheduleData.entries_7 },
        { ARRAY_COUNT(gKaiScheduleData.entries_8), gKaiScheduleData.entries_8 },
        { ARRAY_COUNT(gKaiScheduleData.entries_9), gKaiScheduleData.entries_9 },
        { ARRAY_COUNT(gKaiScheduleData.entries_10), gKaiScheduleData.entries_10 },
    },
    // entries_0
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[0] },
        { 0x00000079, &gKaiScheduleData.payload_storage[1] },
        { 0x0000009C, &gKaiScheduleData.payload_storage[2] },
        { 0x000000B0, &gKaiScheduleData.payload_storage[3] },
        { 0x0000012C, &gKaiScheduleData.payload_storage[4] },
        { 0x00000131, &gKaiScheduleData.payload_storage[5] },
        { 0x000001A4, &gKaiScheduleData.payload_storage[6] },
        { 0x000001A9, &gKaiScheduleData.payload_storage[3] },
        { 0x00000294, &gKaiScheduleData.payload_storage[4] },
        { 0x00000299, &gKaiScheduleData.payload_storage[5] },
        { 0x0000030C, &gKaiScheduleData.payload_storage[7] },
        { 0x00000320, &gKaiScheduleData.payload_storage[8] },
        { 0x00000342, &gKaiScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[0] },
        { 0x000001A4, &gKaiScheduleData.payload_storage[1] },
        { 0x000001C7, &gKaiScheduleData.payload_storage[9] },
        { 0x000001D9, &gKaiScheduleData.payload_storage[10] },
        { 0x00000258, &gKaiScheduleData.payload_storage[11] },
        { 0x0000026B, &gKaiScheduleData.payload_storage[8] },
        { 0x0000028D, &gKaiScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[0] },
    },
    // entries_3
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[0] },
    },
    // entries_4
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[12] },
        { 0x0000012C, &gKaiScheduleData.payload_storage[13] },
        { 0x000002D0, &gKaiScheduleData.payload_storage[15] },
        { 0x00000438, &gKaiScheduleData.payload_storage[14] },
    },
    // entries_5
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[14] },
    },
    // entries_6
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[12] },
        { 0x00000384, &gKaiScheduleData.payload_storage[14] },
    },
    // entries_7
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[12] },
        { 0x00000384, &gKaiScheduleData.payload_storage[14] },
    },
    // entries_8
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[12] },
        { 0x00000384, &gKaiScheduleData.payload_storage[14] },
    },
    // entries_9
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[12] },
        { 0x00000182, &gKaiScheduleData.payload_storage[17] },
        { 0x000001C6, &gKaiScheduleData.payload_storage[9] },
        { 0x000001D9, &gKaiScheduleData.payload_storage[10] },
        { 0x00000258, &gKaiScheduleData.payload_storage[11] },
        { 0x0000026B, &gKaiScheduleData.payload_storage[16] },
        { 0x000002AF, &gKaiScheduleData.payload_storage[12] },
        { 0x00000385, &gKaiScheduleData.payload_storage[14] },
    },
    // entries_10
    {
        { 0x00000000, &gKaiScheduleData.payload_storage[12] },
        { 0x0000004D, &gKaiScheduleData.payload_storage[17] },
        { 0x00000091, &gKaiScheduleData.payload_storage[2] },
        { 0x000000B0, &gKaiScheduleData.payload_storage[3] },
        { 0x0000012C, &gKaiScheduleData.payload_storage[4] },
        { 0x00000131, &gKaiScheduleData.payload_storage[5] },
        { 0x000001A4, &gKaiScheduleData.payload_storage[6] },
        { 0x000001A9, &gKaiScheduleData.payload_storage[3] },
        { 0x00000294, &gKaiScheduleData.payload_storage[4] },
        { 0x00000299, &gKaiScheduleData.payload_storage[5] },
        { 0x0000030C, &gKaiScheduleData.payload_storage[7] },
        { 0x00000320, &gKaiScheduleData.payload_storage[16] },
        { 0x00000364, &gKaiScheduleData.payload_storage[12] },
        { 0x00000385, &gKaiScheduleData.payload_storage[14] },
    },
    // payload_storage
    {
        { nullptr, 0, 208, 80, 23, 0, 0 },
        { gKaiScheduleData.points_1, ARRAY_COUNT(gKaiScheduleData.points_1), 632, 488, 5, 0, 0 },
        { gKaiScheduleData.points_2, ARRAY_COUNT(gKaiScheduleData.points_2), 0, 280, 1, 0, 0 },
        { nullptr, 0, 160, 116, 1, 0, 0 },
        { gKaiScheduleData.points_4, ARRAY_COUNT(gKaiScheduleData.points_4), 160, 116, 1, 0, 0 },
        { nullptr, 0, 110, 91, 36, 0, 0 },
        { gKaiScheduleData.points_6, ARRAY_COUNT(gKaiScheduleData.points_6), 84, 116, 1, 0, 0 },
        { gKaiScheduleData.points_7, ARRAY_COUNT(gKaiScheduleData.points_7), 84, 116, 1, 0, 0 },
        { gKaiScheduleData.points_8, ARRAY_COUNT(gKaiScheduleData.points_8), 1260, 704, 5, 0, 0 },
        { gKaiScheduleData.points_9, ARRAY_COUNT(gKaiScheduleData.points_9), 0, 280, 1, 0, 0 },
        { nullptr, 0, 256, 264, 1, 3, 0 },
        { gKaiScheduleData.points_11, ARRAY_COUNT(gKaiScheduleData.points_11), 256, 264, 1, 0, 0 },
        { gKaiScheduleData.points_12, ARRAY_COUNT(gKaiScheduleData.points_12), 256, 152, 29, 0, 1 },
        { gKaiScheduleData.points_13, ARRAY_COUNT(gKaiScheduleData.points_13), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gKaiScheduleData.points_16, ARRAY_COUNT(gKaiScheduleData.points_16), 1272, 0, 7, 0, 0 },
        { gKaiScheduleData.points_17, ARRAY_COUNT(gKaiScheduleData.points_17), 104, 520, 7, 0, 0 },
    },
    // points_1
    {
        { 2, 536, 1 },
        { 27, 1260, 0 },
        { 35, 736, 1 },
    },
    // points_2
    {
        { 3, 64, 0 }, { 6, 360, 1 }, { 8, 104, 0 }, { 17, 136, 1 }, { 19, 160, 0 }, { 20, 116, 1 },
    },
    // points_4
    {
        { 1, 136, 1 },
        { 4, 80, 0 },
        { 5, 116, 1 },
    },
    // points_6
    {
        { 1, 136, 1 },
        { 4, 160, 0 },
        { 5, 116, 1 },
    },
    // points_7
    {
        { 1, 136, 1 }, { 2, 104, 0 }, { 11, 360, 1 }, { 13, 64, 0 }, { 16, 280, 1 }, { 20, -16, 0 },
    },
    // points_8
    {
        { 7, 536, 1 },
        { 32, 632, 0 },
        { 34, 488, 1 },
    },
    // points_9
    {
        { 3, 64, 0 }, { 6, 360, 1 }, { 8, 104, 0 }, { 12, 264, 1 }, { 18, 256, 0 },
    },
    // points_11
    {
        { 6, 104, 0 }, { 10, 360, 1 }, { 12, 64, 0 }, { 15, 280, 1 }, { 19, -16, 0 },
    },
    // points_12
    {
        { 96, 2, 0, 0, 1 }, { 328, 2, 120, 3, 0 }, { 256, 2, 0, 0, 0 }, { 152, 2, 120, 0, 1 },
    },
    // points_13
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
    // points_16
    {
        { 4, 128, 1 }, { 5, 1248, 0 }, { 6, 152, 1 }, { 53, 104, 0 }, { 67, 520, 1 },
    },
    // points_17
    {
        { 14, 152, 1 }, { 61, 1248, 0 }, { 62, 128, 1 }, { 63, 1272, 0 }, { 67, 0, 1 },
    },
};
