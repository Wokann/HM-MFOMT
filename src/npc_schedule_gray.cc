#include "npc_schedule_gray.hh"

extern char const gGrayScheduleBadAlloc[] = "bad_alloc";

extern "C" GrayScheduleData const gGrayScheduleData = {
    // descriptor
    { SelectGraySchedule, ARRAY_COUNT(gGrayScheduleData.table_choices), gGrayScheduleData.table_choices },
    // table_choices
    {
        nullptr, &gGrayScheduleData.table_storage[0], &gGrayScheduleData.table_storage[1], &gGrayScheduleData.table_storage[2], &gGrayScheduleData.table_storage[3], &gGrayScheduleData.table_storage[4], &gGrayScheduleData.table_storage[5], &gGrayScheduleData.table_storage[6], &gGrayScheduleData.table_storage[7], &gGrayScheduleData.table_storage[8], &gGrayScheduleData.table_storage[9], &gGrayScheduleData.table_storage[10], &gGrayScheduleData.table_storage[11], &gGrayScheduleData.table_storage[12], &gGrayScheduleData.table_storage[13], &gGrayScheduleData.table_storage[14], &gGrayScheduleData.table_storage[15],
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
        { 0, &gGrayScheduleData.payload_storage[0] },    /* 06:00 */
        { 63, &gGrayScheduleData.payload_storage[1] },   /* 07:03 */
        { 98, &gGrayScheduleData.payload_storage[2] },   /* 07:38 */
        { 104, &gGrayScheduleData.payload_storage[12] }, /* 07:44 */
        { 180, &gGrayScheduleData.payload_storage[3] },  /* 09:00 */
        { 200, &gGrayScheduleData.payload_storage[4] },  /* 09:20 */
        { 247, &gGrayScheduleData.payload_storage[5] },  /* 10:07 */
        { 420, &gGrayScheduleData.payload_storage[6] },  /* 13:00 */
        { 436, &gGrayScheduleData.payload_storage[7] },  /* 13:16 */
        { 466, &gGrayScheduleData.payload_storage[0] },  /* 13:46 */
    },
    // entries_1
    {
        { 0, &gGrayScheduleData.payload_storage[0] },    /* 06:00 */
        { 63, &gGrayScheduleData.payload_storage[1] },   /* 07:03 */
        { 98, &gGrayScheduleData.payload_storage[4] },   /* 07:38 */
        { 145, &gGrayScheduleData.payload_storage[5] },  /* 08:25 */
        { 420, &gGrayScheduleData.payload_storage[6] },  /* 13:00 */
        { 436, &gGrayScheduleData.payload_storage[9] },  /* 13:16 */
        { 465, &gGrayScheduleData.payload_storage[10] }, /* 13:45 */
        { 600, &gGrayScheduleData.payload_storage[11] }, /* 16:00 */
        { 645, &gGrayScheduleData.payload_storage[0] },  /* 16:45 */
    },
    // entries_2
    {
        { 0, &gGrayScheduleData.payload_storage[0] },   /* 06:00 */
        { 63, &gGrayScheduleData.payload_storage[1] },  /* 07:03 */
        { 98, &gGrayScheduleData.payload_storage[4] },  /* 07:38 */
        { 145, &gGrayScheduleData.payload_storage[5] }, /* 08:25 */
        { 420, &gGrayScheduleData.payload_storage[6] }, /* 13:00 */
        { 436, &gGrayScheduleData.payload_storage[7] }, /* 13:16 */
        { 466, &gGrayScheduleData.payload_storage[0] }, /* 13:46 */
    },
    // entries_3
    {
        { 0, &gGrayScheduleData.payload_storage[0] },    /* 06:00 */
        { 63, &gGrayScheduleData.payload_storage[1] },   /* 07:03 */
        { 98, &gGrayScheduleData.payload_storage[13] },  /* 07:38 */
        { 108, &gGrayScheduleData.payload_storage[14] }, /* 07:48 */
        { 241, &gGrayScheduleData.payload_storage[15] }, /* 10:01 */
        { 252, &gGrayScheduleData.payload_storage[16] }, /* 10:12 */
        { 289, &gGrayScheduleData.payload_storage[5] },  /* 10:49 */
        { 420, &gGrayScheduleData.payload_storage[6] },  /* 13:00 */
        { 436, &gGrayScheduleData.payload_storage[9] },  /* 13:16 */
        { 465, &gGrayScheduleData.payload_storage[10] }, /* 13:45 */
        { 600, &gGrayScheduleData.payload_storage[11] }, /* 16:00 */
        { 645, &gGrayScheduleData.payload_storage[0] },  /* 16:45 */
    },
    // entries_4
    {
        { 0, &gGrayScheduleData.payload_storage[17] },   /* 06:00 */
        { 60, &gGrayScheduleData.payload_storage[19] },  /* 07:00 */
        { 86, &gGrayScheduleData.payload_storage[20] },  /* 07:26 */
        { 102, &gGrayScheduleData.payload_storage[5] },  /* 07:42 */
        { 420, &gGrayScheduleData.payload_storage[6] },  /* 13:00 */
        { 436, &gGrayScheduleData.payload_storage[9] },  /* 13:16 */
        { 465, &gGrayScheduleData.payload_storage[10] }, /* 13:45 */
        { 600, &gGrayScheduleData.payload_storage[21] }, /* 16:00 */
        { 609, &gGrayScheduleData.payload_storage[17] }, /* 16:09 */
        { 960, &gGrayScheduleData.payload_storage[18] }, /* 22:00 */
    },
    // entries_5
    {
        { 0, &gGrayScheduleData.payload_storage[18] },   /* 06:00 */
        { 60, &gGrayScheduleData.payload_storage[17] },  /* 07:00 */
        { 423, &gGrayScheduleData.payload_storage[19] }, /* 13:03 */
        { 449, &gGrayScheduleData.payload_storage[13] }, /* 13:29 */
        { 459, &gGrayScheduleData.payload_storage[14] }, /* 13:39 */
        { 602, &gGrayScheduleData.payload_storage[15] }, /* 16:02 */
        { 613, &gGrayScheduleData.payload_storage[8] },  /* 16:13 */
        { 639, &gGrayScheduleData.payload_storage[17] }, /* 16:39 */
        { 960, &gGrayScheduleData.payload_storage[18] }, /* 22:00 */
    },
    // entries_6
    {
        { 0, &gGrayScheduleData.payload_storage[18] },   /* 06:00 */
        { 60, &gGrayScheduleData.payload_storage[17] },  /* 07:00 */
        { 423, &gGrayScheduleData.payload_storage[19] }, /* 13:03 */
        { 449, &gGrayScheduleData.payload_storage[20] }, /* 13:29 */
        { 465, &gGrayScheduleData.payload_storage[5] },  /* 13:45 */
        { 603, &gGrayScheduleData.payload_storage[6] },  /* 16:03 */
        { 619, &gGrayScheduleData.payload_storage[8] },  /* 16:19 */
        { 645, &gGrayScheduleData.payload_storage[17] }, /* 16:45 */
        { 960, &gGrayScheduleData.payload_storage[18] }, /* 22:00 */
    },
    // entries_7
    {
        { 0, &gGrayScheduleData.payload_storage[0] }, /* 06:00 */
    },
    // entries_8
    {
        { 0, &gGrayScheduleData.payload_storage[18] }, /* 06:00 */
    },
    // entries_9
    {
        { 0, &gGrayScheduleData.payload_storage[0] },    /* 06:00 */
        { 469, &gGrayScheduleData.payload_storage[27] }, /* 13:49 */
        { 480, &gGrayScheduleData.payload_storage[25] }, /* 14:00 */
        { 540, &gGrayScheduleData.payload_storage[28] }, /* 15:00 */
        { 552, &gGrayScheduleData.payload_storage[0] },  /* 15:12 */
    },
    // entries_10
    {
        { 0, &gGrayScheduleData.payload_storage[22] },    /* 06:00 */
        { 300, &gGrayScheduleData.payload_storage[23] },  /* 11:00 */
        { 720, &gGrayScheduleData.payload_storage[26] },  /* 18:00 */
        { 1080, &gGrayScheduleData.payload_storage[24] }, /* 00:00 */
    },
    // entries_11
    {
        { 0, &gGrayScheduleData.payload_storage[0] },    /* 06:00 */
        { 720, &gGrayScheduleData.payload_storage[26] }, /* 18:00 */
    },
    // entries_12
    {
        { 0, &gGrayScheduleData.payload_storage[24] }, /* 06:00 */
    },
    // entries_13
    {
        { 0, &gGrayScheduleData.payload_storage[22] },    /* 06:00 */
        { 1020, &gGrayScheduleData.payload_storage[24] }, /* 23:00 */
    },
    // entries_14
    {
        { 0, &gGrayScheduleData.payload_storage[22] },   /* 06:00 */
        { 960, &gGrayScheduleData.payload_storage[24] }, /* 22:00 */
    },
    // entries_15
    {
        { 0, &gGrayScheduleData.payload_storage[22] },   /* 06:00 */
        { 84, &gGrayScheduleData.payload_storage[2] },   /* 07:24 */
        { 104, &gGrayScheduleData.payload_storage[12] }, /* 07:44 */
        { 180, &gGrayScheduleData.payload_storage[3] },  /* 09:00 */
        { 200, &gGrayScheduleData.payload_storage[4] },  /* 09:20 */
        { 247, &gGrayScheduleData.payload_storage[5] },  /* 10:07 */
        { 420, &gGrayScheduleData.payload_storage[29] }, /* 13:00 */
        { 444, &gGrayScheduleData.payload_storage[22] }, /* 13:24 */
        { 960, &gGrayScheduleData.payload_storage[24] }, /* 22:00 */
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
