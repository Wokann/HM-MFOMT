#include "npc_schedule_saibara.hh"

extern char const gSaibaraScheduleBadAlloc[] = "bad_alloc";

extern "C" SaibaraScheduleData const gSaibaraScheduleData = {
    // descriptor
    { SelectSaibaraSchedule, ARRAY_COUNT(gSaibaraScheduleData.table_choices), gSaibaraScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gSaibaraScheduleData.table_storage[0], &gSaibaraScheduleData.table_storage[1], &gSaibaraScheduleData.table_storage[2], &gSaibaraScheduleData.table_storage[3], &gSaibaraScheduleData.table_storage[4],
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
        { 0, &gSaibaraScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gSaibaraScheduleData.payload_storage[1] },  /* 08:00 */
        { 783, &gSaibaraScheduleData.payload_storage[2] },  /* 19:03 */
        { 799, &gSaibaraScheduleData.payload_storage[6] },  /* 19:19 */
        { 830, &gSaibaraScheduleData.payload_storage[7] },  /* 19:50 */
        { 960, &gSaibaraScheduleData.payload_storage[8] },  /* 22:00 */
        { 991, &gSaibaraScheduleData.payload_storage[9] },  /* 22:31 */
        { 1007, &gSaibaraScheduleData.payload_storage[0] }, /* 22:47 */
    },
    // entries_1
    {
        { 0, &gSaibaraScheduleData.payload_storage[0] },    /* 06:00 */
        { 63, &gSaibaraScheduleData.payload_storage[10] },  /* 07:03 */
        { 101, &gSaibaraScheduleData.payload_storage[11] }, /* 07:41 */
        { 110, &gSaibaraScheduleData.payload_storage[12] }, /* 07:50 */
        { 240, &gSaibaraScheduleData.payload_storage[13] }, /* 10:00 */
        { 250, &gSaibaraScheduleData.payload_storage[14] }, /* 10:10 */
        { 287, &gSaibaraScheduleData.payload_storage[1] },  /* 10:47 */
        { 423, &gSaibaraScheduleData.payload_storage[2] },  /* 13:03 */
        { 439, &gSaibaraScheduleData.payload_storage[3] },  /* 13:19 */
        { 485, &gSaibaraScheduleData.payload_storage[4] },  /* 14:05 */
        { 600, &gSaibaraScheduleData.payload_storage[5] },  /* 16:00 */
        { 647, &gSaibaraScheduleData.payload_storage[9] },  /* 16:47 */
        { 663, &gSaibaraScheduleData.payload_storage[1] },  /* 17:03 */
        { 780, &gSaibaraScheduleData.payload_storage[2] },  /* 19:00 */
        { 796, &gSaibaraScheduleData.payload_storage[6] },  /* 19:16 */
        { 827, &gSaibaraScheduleData.payload_storage[7] },  /* 19:47 */
        { 960, &gSaibaraScheduleData.payload_storage[8] },  /* 22:00 */
        { 991, &gSaibaraScheduleData.payload_storage[9] },  /* 22:31 */
        { 1007, &gSaibaraScheduleData.payload_storage[0] }, /* 22:47 */
    },
    // entries_2
    {
        { 0, &gSaibaraScheduleData.payload_storage[0] },    /* 06:00 */
        { 120, &gSaibaraScheduleData.payload_storage[1] },  /* 08:00 */
        { 780, &gSaibaraScheduleData.payload_storage[2] },  /* 19:00 */
        { 796, &gSaibaraScheduleData.payload_storage[6] },  /* 19:16 */
        { 827, &gSaibaraScheduleData.payload_storage[7] },  /* 19:47 */
        { 960, &gSaibaraScheduleData.payload_storage[8] },  /* 22:00 */
        { 991, &gSaibaraScheduleData.payload_storage[9] },  /* 22:31 */
        { 1007, &gSaibaraScheduleData.payload_storage[0] }, /* 22:47 */
    },
    // entries_3
    {
        { 0, &gSaibaraScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_4
    {
        { 0, &gSaibaraScheduleData.payload_storage[1] }, /* 06:00 */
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
