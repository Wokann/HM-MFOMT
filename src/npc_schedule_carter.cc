#include "npc_schedule_carter.hh"

extern char const gCarterScheduleBadAlloc[] = "bad_alloc";

extern "C" CarterScheduleData const gCarterScheduleData = {
    // descriptor
    { SelectCarterSchedule, ARRAY_COUNT(gCarterScheduleData.table_choices), gCarterScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gCarterScheduleData.table_storage[0], &gCarterScheduleData.table_storage[1], &gCarterScheduleData.table_storage[2], &gCarterScheduleData.table_storage[3], &gCarterScheduleData.table_storage[4], &gCarterScheduleData.table_storage[5], &gCarterScheduleData.table_storage[6], &gCarterScheduleData.table_storage[7], &gCarterScheduleData.table_storage[8],
    },
    // table_storage
    {
        { ARRAY_COUNT(gCarterScheduleData.entries_0), gCarterScheduleData.entries_0 },
        { ARRAY_COUNT(gCarterScheduleData.entries_1), gCarterScheduleData.entries_1 },
        { ARRAY_COUNT(gCarterScheduleData.entries_2), gCarterScheduleData.entries_2 },
        { ARRAY_COUNT(gCarterScheduleData.entries_3), gCarterScheduleData.entries_3 },
        { ARRAY_COUNT(gCarterScheduleData.entries_4), gCarterScheduleData.entries_4 },
        { ARRAY_COUNT(gCarterScheduleData.entries_5), gCarterScheduleData.entries_5 },
        { ARRAY_COUNT(gCarterScheduleData.entries_6), gCarterScheduleData.entries_6 },
        { ARRAY_COUNT(gCarterScheduleData.entries_7), gCarterScheduleData.entries_7 },
        { ARRAY_COUNT(gCarterScheduleData.entries_8), gCarterScheduleData.entries_8 },
    },
    // entries_0
    {
        { 0, &gCarterScheduleData.payload_storage[0] },   /* 06:00 */
        { 180, &gCarterScheduleData.payload_storage[1] }, /* 09:00 */
        { 185, &gCarterScheduleData.payload_storage[2] }, /* 09:05 */
        { 420, &gCarterScheduleData.payload_storage[3] }, /* 13:00 */
        { 600, &gCarterScheduleData.payload_storage[2] }, /* 16:00 */
    },
    // entries_1
    {
        { 0, &gCarterScheduleData.payload_storage[0] },   /* 06:00 */
        { 180, &gCarterScheduleData.payload_storage[1] }, /* 09:00 */
        { 185, &gCarterScheduleData.payload_storage[2] }, /* 09:05 */
        { 420, &gCarterScheduleData.payload_storage[4] }, /* 13:00 */
        { 423, &gCarterScheduleData.payload_storage[5] }, /* 13:03 */
        { 600, &gCarterScheduleData.payload_storage[6] }, /* 16:00 */
        { 603, &gCarterScheduleData.payload_storage[2] }, /* 16:03 */
    },
    // entries_2
    {
        { 0, &gCarterScheduleData.payload_storage[2] }, /* 06:00 */
    },
    // entries_3
    {
        { 0, &gCarterScheduleData.payload_storage[2] }, /* 06:00 */
    },
    // entries_4
    {
        { 0, &gCarterScheduleData.payload_storage[2] }, /* 06:00 */
    },
    // entries_5
    {
        { 0, &gCarterScheduleData.payload_storage[2] }, /* 06:00 */
    },
    // entries_6
    {
        { 0, &gCarterScheduleData.payload_storage[2] }, /* 06:00 */
    },
    // entries_7
    {
        { 0, &gCarterScheduleData.payload_storage[2] }, /* 06:00 */
    },
    // entries_8
    {
        { 0, &gCarterScheduleData.payload_storage[2] },    /* 06:00 */
        { 720, &gCarterScheduleData.payload_storage[7] },  /* 18:00 */
        { 721, &gCarterScheduleData.payload_storage[8] },  /* 18:01 */
        { 1050, &gCarterScheduleData.payload_storage[9] }, /* 23:30 */
        { 1051, &gCarterScheduleData.payload_storage[2] }, /* 23:31 */
    },
    // payload_storage
    {
        { gCarterScheduleData.points_0, ARRAY_COUNT(gCarterScheduleData.points_0), 1160, 152, 5, 0, 1 },
        { gCarterScheduleData.points_1, ARRAY_COUNT(gCarterScheduleData.points_1), 1160, 152, 5, 0, 0 },
        { nullptr, 0, 184, 67, 12, 0, 0 },
        { nullptr, 0, 0, 0, 570, 1, 0 },
        { gCarterScheduleData.points_4, ARRAY_COUNT(gCarterScheduleData.points_4), 1232, 156, 5, 0, 0 },
        { nullptr, 0, 1224, 208, 5, 2, 0 },
        { gCarterScheduleData.points_6, ARRAY_COUNT(gCarterScheduleData.points_6), 1224, 208, 5, 0, 0 },
        { gCarterScheduleData.points_7, ARRAY_COUNT(gCarterScheduleData.points_7), 1232, 156, 5, 0, 0 },
        { nullptr, 0, 1232, 181, 5, 0, 0 },
        { gCarterScheduleData.points_9, ARRAY_COUNT(gCarterScheduleData.points_9), 1232, 181, 5, 0, 0 },
    },
    // points_0
    {
        { 1088, 2, 120, 1, 0 },
        { 1160, 2, 120, 1, 0 },
    },
    // points_1
    {
        { 1, 160, 1 },
        { 4, 1232, 0 },
        { 5, 156, 1 },
    },
    // points_4
    {
        { 2, 208, 1 },
        { 3, 1224, 0 },
    },
    // points_6
    {
        { 1, 1232, 0 },
        { 3, 156, 1 },
    },
    // points_7
    {
        { 1, 181, 1 },
    },
    // points_9
    {
        { 1, 156, 1 },
    },
};
