#include "constants/calendar.h"
#include "npc_schedule_elli.hh"
#include "game_state.hh"

extern "C" u32 SelectElliSchedule(GameStateSaveImage const * save)
{
    GameDayDate date(save->clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 3;
    if (save->event_state.elli_and_doctor_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_WEDNESDAY)
        return 2;
    return 1;
}

extern "C" ElliScheduleData const gElliScheduleData = {
    // descriptor
    {
        SelectElliSchedule,
        ARRAY_COUNT(gElliScheduleData.table_choices),
        gElliScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gElliScheduleData.table_storage[0],
        &gElliScheduleData.table_storage[1],
        &gElliScheduleData.table_storage[2],
    },
    // table_storage
    {
        { ARRAY_COUNT(gElliScheduleData.entries_0), gElliScheduleData.entries_0 },
        { ARRAY_COUNT(gElliScheduleData.entries_1), gElliScheduleData.entries_1 },
        { ARRAY_COUNT(gElliScheduleData.entries_2), gElliScheduleData.entries_2 },
    },
    // entries_0
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
        { 0x000000B4, &gElliScheduleData.payload_storage[1] },
        { 0x0000030C, &gElliScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
        { 0x000000B4, &gElliScheduleData.payload_storage[2] },
        { 0x000000CA, &gElliScheduleData.payload_storage[3] },
        { 0x000001A4, &gElliScheduleData.payload_storage[4] },
        { 0x000001B4, &gElliScheduleData.payload_storage[5] },
        { 0x00000258, &gElliScheduleData.payload_storage[6] },
        { 0x00000268, &gElliScheduleData.payload_storage[3] },
        { 0x0000030C, &gElliScheduleData.payload_storage[7] },
        { 0x00000322, &gElliScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0x00000000, &gElliScheduleData.payload_storage[0] },
    },
    // payload_storage
    {
        { gElliScheduleData.points_0, ARRAY_COUNT(gElliScheduleData.points_0), 344, 240, 20, 0, 1 },
        { nullptr, 0, 136, 107, 19, 0, 0 },
        { gElliScheduleData.points_2, ARRAY_COUNT(gElliScheduleData.points_2), 856, 164, 5, 0, 0 },
        { gElliScheduleData.points_3, ARRAY_COUNT(gElliScheduleData.points_3), 80, 88, 14, 0, 1 },
        { gElliScheduleData.points_4, ARRAY_COUNT(gElliScheduleData.points_4), 400, 160, 5, 0, 0 },
        { nullptr, 0, 56, 136, 15, 3, 0 },
        { gElliScheduleData.points_6, ARRAY_COUNT(gElliScheduleData.points_6), 688, 160, 5, 0, 0 },
        { gElliScheduleData.points_7, ARRAY_COUNT(gElliScheduleData.points_7), 400, 160, 5, 0, 0 },
    },
    // points_0
    {
        { 296, 2, 120, 2, 0 },
        { 344, 2, 120, 3, 0 },
    },
    // points_2
    {
        { 2, 216, 1 },
        { 20, 400, 0 },
        { 22, 160, 1 },
    },
    // points_3
    {
        { 24, 2, 120, 1, 0 },
        { 80, 2, 120, 1, 0 },
    },
    // points_4
    {
        { 2, 216, 1 },
        { 14, 688, 0 },
        { 16, 160, 1 },
    },
    // points_6
    {
        { 2, 216, 1 },
        { 14, 400, 0 },
        { 16, 160, 1 },
    },
    // points_7
    {
        { 2, 216, 1 },
        { 20, 856, 0 },
        { 22, 164, 1 },
    },
};
