#include "npc_schedule_kai.hh"

extern char const gKaiScheduleBadAlloc[] = "bad_alloc";

extern "C" KaiScheduleData const gKaiScheduleData = {
    // descriptor
    { SelectKaiSchedule, ARRAY_COUNT(gKaiScheduleData.table_choices), gKaiScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gKaiScheduleData.table_storage[0], &gKaiScheduleData.table_storage[1], &gKaiScheduleData.table_storage[2], &gKaiScheduleData.table_storage[3], &gKaiScheduleData.table_storage[4], &gKaiScheduleData.table_storage[5], &gKaiScheduleData.table_storage[6], &gKaiScheduleData.table_storage[7], &gKaiScheduleData.table_storage[8], &gKaiScheduleData.table_storage[9], &gKaiScheduleData.table_storage[10],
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
        { 0, &gKaiScheduleData.payload_storage[0] },   /* 06:00 */
        { 121, &gKaiScheduleData.payload_storage[1] }, /* 08:01 */
        { 156, &gKaiScheduleData.payload_storage[2] }, /* 08:36 */
        { 176, &gKaiScheduleData.payload_storage[3] }, /* 08:56 */
        { 300, &gKaiScheduleData.payload_storage[4] }, /* 11:00 */
        { 305, &gKaiScheduleData.payload_storage[5] }, /* 11:05 */
        { 420, &gKaiScheduleData.payload_storage[6] }, /* 13:00 */
        { 425, &gKaiScheduleData.payload_storage[3] }, /* 13:05 */
        { 660, &gKaiScheduleData.payload_storage[4] }, /* 17:00 */
        { 665, &gKaiScheduleData.payload_storage[5] }, /* 17:05 */
        { 780, &gKaiScheduleData.payload_storage[7] }, /* 19:00 */
        { 800, &gKaiScheduleData.payload_storage[8] }, /* 19:20 */
        { 834, &gKaiScheduleData.payload_storage[0] }, /* 19:54 */
    },
    // entries_1
    {
        { 0, &gKaiScheduleData.payload_storage[0] },    /* 06:00 */
        { 420, &gKaiScheduleData.payload_storage[1] },  /* 13:00 */
        { 455, &gKaiScheduleData.payload_storage[9] },  /* 13:35 */
        { 473, &gKaiScheduleData.payload_storage[10] }, /* 13:53 */
        { 600, &gKaiScheduleData.payload_storage[11] }, /* 16:00 */
        { 619, &gKaiScheduleData.payload_storage[8] },  /* 16:19 */
        { 653, &gKaiScheduleData.payload_storage[0] },  /* 16:53 */
    },
    // entries_2
    {
        { 0, &gKaiScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_3
    {
        { 0, &gKaiScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_4
    {
        { 0, &gKaiScheduleData.payload_storage[12] },    /* 06:00 */
        { 300, &gKaiScheduleData.payload_storage[13] },  /* 11:00 */
        { 720, &gKaiScheduleData.payload_storage[15] },  /* 18:00 */
        { 1080, &gKaiScheduleData.payload_storage[14] }, /* 00:00 */
    },
    // entries_5
    {
        { 0, &gKaiScheduleData.payload_storage[14] }, /* 06:00 */
    },
    // entries_6
    {
        { 0, &gKaiScheduleData.payload_storage[12] },   /* 06:00 */
        { 900, &gKaiScheduleData.payload_storage[14] }, /* 21:00 */
    },
    // entries_7
    {
        { 0, &gKaiScheduleData.payload_storage[12] },   /* 06:00 */
        { 900, &gKaiScheduleData.payload_storage[14] }, /* 21:00 */
    },
    // entries_8
    {
        { 0, &gKaiScheduleData.payload_storage[12] },   /* 06:00 */
        { 900, &gKaiScheduleData.payload_storage[14] }, /* 21:00 */
    },
    // entries_9
    {
        { 0, &gKaiScheduleData.payload_storage[12] },   /* 06:00 */
        { 386, &gKaiScheduleData.payload_storage[17] }, /* 12:26 */
        { 454, &gKaiScheduleData.payload_storage[9] },  /* 13:34 */
        { 473, &gKaiScheduleData.payload_storage[10] }, /* 13:53 */
        { 600, &gKaiScheduleData.payload_storage[11] }, /* 16:00 */
        { 619, &gKaiScheduleData.payload_storage[16] }, /* 16:19 */
        { 687, &gKaiScheduleData.payload_storage[12] }, /* 17:27 */
        { 901, &gKaiScheduleData.payload_storage[14] }, /* 21:01 */
    },
    // entries_10
    {
        { 0, &gKaiScheduleData.payload_storage[12] },   /* 06:00 */
        { 77, &gKaiScheduleData.payload_storage[17] },  /* 07:17 */
        { 145, &gKaiScheduleData.payload_storage[2] },  /* 08:25 */
        { 176, &gKaiScheduleData.payload_storage[3] },  /* 08:56 */
        { 300, &gKaiScheduleData.payload_storage[4] },  /* 11:00 */
        { 305, &gKaiScheduleData.payload_storage[5] },  /* 11:05 */
        { 420, &gKaiScheduleData.payload_storage[6] },  /* 13:00 */
        { 425, &gKaiScheduleData.payload_storage[3] },  /* 13:05 */
        { 660, &gKaiScheduleData.payload_storage[4] },  /* 17:00 */
        { 665, &gKaiScheduleData.payload_storage[5] },  /* 17:05 */
        { 780, &gKaiScheduleData.payload_storage[7] },  /* 19:00 */
        { 800, &gKaiScheduleData.payload_storage[16] }, /* 19:20 */
        { 868, &gKaiScheduleData.payload_storage[12] }, /* 20:28 */
        { 901, &gKaiScheduleData.payload_storage[14] }, /* 21:01 */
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
