#include "npc_schedule_saibara.hh"
#include "game_state.hh"
#include "saibara.hh"
#include "game_state_types.hh"
extern "C" u32 SelectSaibaraSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    Saibara const * saibara;
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 4;
    saibara = &save.npcs.saibara;
    if (saibara->GetOrder() != 0 && !saibara->IsOrderComplete())
        return 5;
    if (weekday == 4)
    {
        if (save.clock.weather_today == 0)
            return 2;
        else
            return 3;
    }
    return 1;
}

extern "C" SaibaraScheduleData const gSaibaraScheduleData = {
    // descriptor
    {
        SelectSaibaraSchedule,
        ARRAY_COUNT(gSaibaraScheduleData.table_choices),
        gSaibaraScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gSaibaraScheduleData.table_storage[0],
        &gSaibaraScheduleData.table_storage[1],
        &gSaibaraScheduleData.table_storage[2],
        &gSaibaraScheduleData.table_storage[3],
        &gSaibaraScheduleData.table_storage[4],
    },
    // table_storage
    {
        { ARRAY_COUNT(gSaibaraScheduleData.entries_0), gSaibaraScheduleData.entries_0 },
        { ARRAY_COUNT(gSaibaraScheduleData.entries_1), gSaibaraScheduleData.entries_1 },
        { ARRAY_COUNT(gSaibaraScheduleData.entries_2), gSaibaraScheduleData.entries_2 },
        { ARRAY_COUNT(gSaibaraScheduleData.entries_3), gSaibaraScheduleData.entries_3 },
        { ARRAY_COUNT(gSaibaraScheduleData.entries_4), gSaibaraScheduleData.entries_4 },
    },
    // entries_0
    {
        { 0x00000000, &gSaibaraScheduleData.payload_storage[0] },
        { 0x00000078, &gSaibaraScheduleData.payload_storage[1] },
        { 0x0000030F, &gSaibaraScheduleData.payload_storage[2] },
        { 0x0000031F, &gSaibaraScheduleData.payload_storage[6] },
        { 0x0000033E, &gSaibaraScheduleData.payload_storage[7] },
        { 0x000003C0, &gSaibaraScheduleData.payload_storage[8] },
        { 0x000003DF, &gSaibaraScheduleData.payload_storage[9] },
        { 0x000003EF, &gSaibaraScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0x00000000, &gSaibaraScheduleData.payload_storage[0] },
        { 0x0000003F, &gSaibaraScheduleData.payload_storage[10] },
        { 0x00000065, &gSaibaraScheduleData.payload_storage[11] },
        { 0x0000006E, &gSaibaraScheduleData.payload_storage[12] },
        { 0x000000F0, &gSaibaraScheduleData.payload_storage[13] },
        { 0x000000FA, &gSaibaraScheduleData.payload_storage[14] },
        { 0x0000011F, &gSaibaraScheduleData.payload_storage[1] },
        { 0x000001A7, &gSaibaraScheduleData.payload_storage[2] },
        { 0x000001B7, &gSaibaraScheduleData.payload_storage[3] },
        { 0x000001E5, &gSaibaraScheduleData.payload_storage[4] },
        { 0x00000258, &gSaibaraScheduleData.payload_storage[5] },
        { 0x00000287, &gSaibaraScheduleData.payload_storage[9] },
        { 0x00000297, &gSaibaraScheduleData.payload_storage[1] },
        { 0x0000030C, &gSaibaraScheduleData.payload_storage[2] },
        { 0x0000031C, &gSaibaraScheduleData.payload_storage[6] },
        { 0x0000033B, &gSaibaraScheduleData.payload_storage[7] },
        { 0x000003C0, &gSaibaraScheduleData.payload_storage[8] },
        { 0x000003DF, &gSaibaraScheduleData.payload_storage[9] },
        { 0x000003EF, &gSaibaraScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0x00000000, &gSaibaraScheduleData.payload_storage[0] },
        { 0x00000078, &gSaibaraScheduleData.payload_storage[1] },
        { 0x0000030C, &gSaibaraScheduleData.payload_storage[2] },
        { 0x0000031C, &gSaibaraScheduleData.payload_storage[6] },
        { 0x0000033B, &gSaibaraScheduleData.payload_storage[7] },
        { 0x000003C0, &gSaibaraScheduleData.payload_storage[8] },
        { 0x000003DF, &gSaibaraScheduleData.payload_storage[9] },
        { 0x000003EF, &gSaibaraScheduleData.payload_storage[0] },
    },
    // entries_3
    {
        { 0x00000000, &gSaibaraScheduleData.payload_storage[0] },
    },
    // entries_4
    {
        { 0x00000000, &gSaibaraScheduleData.payload_storage[1] },
    },
    // payload_storage
    {
        { gSaibaraScheduleData.points_0, ARRAY_COUNT(gSaibaraScheduleData.points_0), 152, 80, 38, 0, 1 },
        { nullptr, 0, 118, 115, 38, 0, 0 },
        { gSaibaraScheduleData.points_2, ARRAY_COUNT(gSaibaraScheduleData.points_2), 296, 116, 7, 0, 0 },
        { gSaibaraScheduleData.points_3, ARRAY_COUNT(gSaibaraScheduleData.points_3), 104, 704, 5, 0, 0 },
        { nullptr, 0, 152, 136, 15, 0, 0 },
        { gSaibaraScheduleData.points_5, ARRAY_COUNT(gSaibaraScheduleData.points_5), 688, 160, 5, 0, 0 },
        { gSaibaraScheduleData.points_6, ARRAY_COUNT(gSaibaraScheduleData.points_6), 104, 704, 5, 0, 0 },
        { nullptr, 0, 287, 235, 21, 2, 0 },
        { gSaibaraScheduleData.points_8, ARRAY_COUNT(gSaibaraScheduleData.points_8), 632, 488, 5, 0, 0 },
        { gSaibaraScheduleData.points_9, ARRAY_COUNT(gSaibaraScheduleData.points_9), 104, 0, 7, 0, 0 },
        { gSaibaraScheduleData.points_10, ARRAY_COUNT(gSaibaraScheduleData.points_10), 296, 116, 7, 0, 0 },
        { gSaibaraScheduleData.points_11, ARRAY_COUNT(gSaibaraScheduleData.points_11), 240, 480, 8, 0, 0 },
        { nullptr, 0, 256, 272, 8, 1, 0 },
        { gSaibaraScheduleData.points_13, ARRAY_COUNT(gSaibaraScheduleData.points_13), 256, 272, 8, 0, 0 },
        { gSaibaraScheduleData.points_14, ARRAY_COUNT(gSaibaraScheduleData.points_14), 812, 512, 7, 0, 0 },
    },
    // points_0
    {
        { 192, 2, 120, 3, 0 },
        { 152, 2, 120, 2, 0 },
    },
    // points_2
    {
        { 2, 152, 1 },
        { 10, 104, 0 },
        { 16, 0, 1 },
    },
    // points_3
    {
        { 19, 240, 1 }, { 21, 144, 0 }, { 22, 216, 1 }, { 44, 688, 0 }, { 46, 160, 1 },
    },
    // points_5
    {
        { 2, 216, 1 }, { 24, 144, 0 }, { 25, 240, 1 }, { 27, 104, 0 }, { 47, 736, 1 },
    },
    // points_6
    {
        { 7, 536, 1 },
        { 28, 632, 0 },
        { 31, 488, 1 },
    },
    // points_8
    {
        { 2, 536, 1 },
        { 23, 104, 0 },
        { 31, 736, 1 },
    },
    // points_9
    {
        { 6, 152, 1 },
        { 14, 296, 0 },
        { 16, 116, 1 },
    },
    // points_10
    {
        { 2, 152, 1 },
        { 23, 812, 0 },
        { 38, 544, 1 },
    },
    // points_11
    {
        { 8, 272, 1 },
        { 9, 256, 0 },
    },
    // points_13
    {
        { 1, 240, 0 },
        { 10, 512, 1 },
    },
    // points_14
    {
        { 14, 152, 1 },
        { 35, 296, 0 },
        { 37, 116, 1 },
    },
};
