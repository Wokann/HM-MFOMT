#include "npc_schedule_elli.hh"

extern char const gElliScheduleBadAlloc[] = "bad_alloc";

extern "C" ElliScheduleData const gElliScheduleData = {
    // descriptor
    { SelectElliSchedule, ARRAY_COUNT(gElliScheduleData.table_choices), gElliScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gElliScheduleData.table_storage[0], &gElliScheduleData.table_storage[1], &gElliScheduleData.table_storage[2],
    },
    // table_storage
    {
        { ARRAY_COUNT(gElliScheduleData.entries_0), gElliScheduleData.entries_0 },
        { ARRAY_COUNT(gElliScheduleData.entries_1), gElliScheduleData.entries_1 },
        { ARRAY_COUNT(gElliScheduleData.entries_2), gElliScheduleData.entries_2 },
    },
    // entries_0
    {
        { 0, &gElliScheduleData.payload_storage[0] },   /* 06:00 */
        { 180, &gElliScheduleData.payload_storage[1] }, /* 09:00 */
        { 780, &gElliScheduleData.payload_storage[0] }, /* 19:00 */
    },
    // entries_1
    {
        { 0, &gElliScheduleData.payload_storage[0] },   /* 06:00 */
        { 180, &gElliScheduleData.payload_storage[2] }, /* 09:00 */
        { 202, &gElliScheduleData.payload_storage[3] }, /* 09:22 */
        { 420, &gElliScheduleData.payload_storage[4] }, /* 13:00 */
        { 436, &gElliScheduleData.payload_storage[5] }, /* 13:16 */
        { 600, &gElliScheduleData.payload_storage[6] }, /* 16:00 */
        { 616, &gElliScheduleData.payload_storage[3] }, /* 16:16 */
        { 780, &gElliScheduleData.payload_storage[7] }, /* 19:00 */
        { 802, &gElliScheduleData.payload_storage[0] }, /* 19:22 */
    },
    // entries_2
    {
        { 0, &gElliScheduleData.payload_storage[0] }, /* 06:00 */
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
