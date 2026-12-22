#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "npc_schedule_won.hh"
#include "game_state.hh"

extern "C" u32 SelectWonSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_WON) {
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 2;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 3;
            return 4;
        }
        return 5;
    }
    return 1;
}

extern "C" WonScheduleData const gWonScheduleData = {
    // descriptor
    {
        SelectWonSchedule,
        ARRAY_COUNT(gWonScheduleData.table_choices),
        gWonScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gWonScheduleData.table_storage[3],
        &gWonScheduleData.table_storage[0],
        &gWonScheduleData.table_storage[4],
        &gWonScheduleData.table_storage[1],
        &gWonScheduleData.table_storage[2],
    },
    // table_storage
    {
        { ARRAY_COUNT(gWonScheduleData.entries_0), gWonScheduleData.entries_0 },
        { ARRAY_COUNT(gWonScheduleData.entries_1), gWonScheduleData.entries_1 },
        { ARRAY_COUNT(gWonScheduleData.entries_2), gWonScheduleData.entries_2 },
        { ARRAY_COUNT(gWonScheduleData.entries_3), gWonScheduleData.entries_3 },
        { ARRAY_COUNT(gWonScheduleData.entries_4), gWonScheduleData.entries_4 },
    },
    // entries_0
    {
        { 0x00000000, &gWonScheduleData.payload_storage[1] },
        { 0x00000384, &gWonScheduleData.payload_storage[3] },
    },
    // entries_1
    {
        { 0x00000000, &gWonScheduleData.payload_storage[1] },
        { 0x00000384, &gWonScheduleData.payload_storage[3] },
    },
    // entries_2
    {
        { 0x00000000, &gWonScheduleData.payload_storage[0] },
        { 0x00000277, &gWonScheduleData.payload_storage[5] },
        { 0x0000028E, &gWonScheduleData.payload_storage[6] },
        { 0x000002D2, &gWonScheduleData.payload_storage[1] },
        { 0x00000385, &gWonScheduleData.payload_storage[3] },
    },
    // entries_3
    {
        { 0x00000000, &gWonScheduleData.payload_storage[0] },
        { 0x00000277, &gWonScheduleData.payload_storage[4] },
    },
    // entries_4
    {
        { 0x00000000, &gWonScheduleData.payload_storage[1] },
        { 0x0000012C, &gWonScheduleData.payload_storage[2] },
        { 0x000002D0, &gWonScheduleData.payload_storage[4] },
        { 0x00000438, &gWonScheduleData.payload_storage[3] },
    },
    // payload_storage
    {
        { nullptr, 0, 191, 141, 13, 2, 0 },
        { gWonScheduleData.points_1, ARRAY_COUNT(gWonScheduleData.points_1), 256, 152, 29, 0, 1 },
        { gWonScheduleData.points_2, ARRAY_COUNT(gWonScheduleData.points_2), 112, 76, 29, 0, 1 },
        { nullptr, 0, 440, -48, 29, 0, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gWonScheduleData.points_5, ARRAY_COUNT(gWonScheduleData.points_5), 212, 108, 1, 0, 0 },
        { gWonScheduleData.points_6, ARRAY_COUNT(gWonScheduleData.points_6), 1272, 0, 7, 0, 0 },
    },
    // points_1
    {
        { 96, 2, 0, 0, 1 }, { 328, 2, 120, 3, 0 }, { 256, 2, 0, 0, 0 }, { 152, 2, 120, 0, 1 },
    },
    // points_2
    {
        { 108, 2, 120, 2, 1 }, { 128, 2, 120, 3, 0 }, { 76, 2, 120, 3, 1 }, { 112, 2, 120, 2, 0 },
    },
    // points_5
    {
        { 1, 136, 1 }, { 5, 104, 0 }, { 14, 360, 1 }, { 16, 64, 0 }, { 19, 280, 1 }, { 22, 0, 0 },
    },
    // points_6
    {
        { 4, 128, 1 }, { 5, 1248, 0 }, { 6, 152, 1 }, { 53, 104, 0 }, { 66, 520, 1 },
    },
};
