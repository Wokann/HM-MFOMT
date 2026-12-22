#include "npc_schedule_gray.hh"
#include "game_state.hh"

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global SelectGraySchedule\n"
    "    .type SelectGraySchedule, %function\n"
    "    .thumb_func\n"
    "SelectGraySchedule:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x10\n"
    "    adds r6, r0, #0\n"
    "    mov r4, sp\n"
    "    adds r1, r6, #0\n"
    "    adds r1, #0x10\n"
    "    mov r0, sp\n"
    "    bl __11GameDayDateRC12GameCalendar\n"
    "    ldrb r5, [r4, #1]\n"
    "    str r5, [sp, #4]\n"
    "    ldrb r7, [r4, #2]\n"
    "    str r7, [sp, #8]\n"
    "    ldrb r4, [r4, #3]\n"
    "    mov sb, r4\n"
    "    ldr r0, .LGrayNpcs\n"
    "    adds r0, r0, r6\n"
    "    mov sl, r0\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    mov r8, r0\n"
    "    ldr r1, .LGrayBachelor\n"
    "    adds r4, r6, r1\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    str r0, [sp, #0xc]\n"
    "    mov r0, r8\n"
    "    cmp r0, #7\n"
    "    bne .LGrayCheckRival\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r7, #0\n"
    "    bl IsNpcScheduleDateListed\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LSelectGraySchedule_108\n"
    "    cmp r5, #2\n"
    "    bne .LSelectGraySchedule_104\n"
    "    cmp r7, #0xd\n"
    "    bne .LSelectGraySchedule_104\n"
    "    movs r0, #0xb\n"
    "    b .LGrayReturn\n"
    "    movs r0, r0\n"
    ".LGrayNpcs:\n"
    "    .word 0x1ce4\n"
    ".LGrayBachelor:\n"
    "    .word 0x1dd4\n"
    ".LSelectGraySchedule_104:\n"
    "    movs r0, #0xe\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_108:\n"
    "    ldr r1, .LGrayCollapseFlags\n"
    "    adds r0, r6, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1b\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    bne .LSelectGraySchedule_132\n"
    "    movs r0, #0xd\n"
    "    b .LGrayReturn\n"
    "    movs r0, r0\n"
    ".LGrayCollapseFlags:\n"
    "    .word 0x2185\n"
    ".LSelectGraySchedule_132:\n"
    "    ldr r0, [r6, #8]\n"
    "    subs r0, #3\n"
    "    cmp r0, #1\n"
    "    bhi .LSelectGraySchedule_144\n"
    "    movs r0, #0xf\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_144:\n"
    "    movs r0, #0x10\n"
    "    b .LGrayReturn\n"
    ".LGrayCheckRival:\n"
    "    adds r0, r4, #0\n"
    "    bl GetRivalEventCount__C8Bachelor\n"
    "    cmp r0, #4\n"
    "    bls .LSelectGraySchedule_202\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r7, #0\n"
    "    bl IsNpcScheduleDateListed\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LSelectGraySchedule_176\n"
    "    movs r0, #9\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_176:\n"
    "    mov r0, sb\n"
    "    cmp r0, #4\n"
    "    bne .LSelectGraySchedule_198\n"
    "    ldr r0, [r6, #8]\n"
    "    subs r0, #1\n"
    "    cmp r0, #1\n"
    "    bhi .LSelectGraySchedule_194\n"
    "    movs r0, #7\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_194:\n"
    "    movs r0, #6\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_198:\n"
    "    movs r0, #5\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_202:\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r7, #0\n"
    "    bl IsNpcScheduleDateListed\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LGrayCheckSpringVisit\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    beq .LSelectGraySchedule_230\n"
    "    cmp r1, #0x14\n"
    "    beq .LSelectGraySchedule_230\n"
    ".LSelectGraySchedule_226:\n"
    "    movs r0, #8\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_230:\n"
    "    ldr r0, [sp, #4]\n"
    "    cmp r0, #2\n"
    "    bne .LSelectGraySchedule_226\n"
    "    ldr r1, [sp, #8]\n"
    "    cmp r1, #0xd\n"
    "    bne .LSelectGraySchedule_226\n"
    "    movs r0, #0xc\n"
    "    b .LGrayReturn\n"
    ".LGrayCheckSpringVisit:\n"
    "    ldr r0, [sp, #4]\n"
    "    cmp r0, #0\n"
    "    bne .LGrayCheckWedding\n"
    "    ldr r1, [sp, #8]\n"
    "    cmp r1, #0xe\n"
    "    bne .LGrayCheckWedding\n"
    "    mov r0, sl\n"
    "    movs r1, #7\n"
    "    bl GetBachelor__C13NpcCollectionUi\n"
    "    bl GetLove__C8Bachelor\n"
    "    ldr r1, .LGrayLoveThreshold\n"
    "    cmp r0, r1\n"
    "    bls .LSelectGraySchedule_284\n"
    "    movs r0, #0xa\n"
    "    b .LGrayReturn\n"
    ".LGrayLoveThreshold:\n"
    "    .word 0x270f\n"
    ".LSelectGraySchedule_284:\n"
    "    ldr r0, [sp, #0xc]\n"
    "    cmp r0, #0\n"
    "    beq .LGrayDefault\n"
    "    mov r1, sb\n"
    "    cmp r1, #1\n"
    "    beq .LGrayMonday\n"
    "    mov r0, sb\n"
    "    cmp r0, #4\n"
    "    beq .LGrayThursday\n"
    "    b .LSelectGraySchedule_350\n"
    ".LGrayCheckWedding:\n"
    "    ldr r1, .LGrayWeddingFlags\n"
    "    adds r0, r6, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x19\n"
    "    cmp r0, #0\n"
    "    bge .LSelectGraySchedule_324\n"
    "    movs r0, #0\n"
    "    b .LGrayReturn\n"
    ".LGrayWeddingFlags:\n"
    "    .word 0x21ef\n"
    ".LSelectGraySchedule_324:\n"
    "    ldr r0, [sp, #0xc]\n"
    "    cmp r0, #0\n"
    "    beq .LGrayDefault\n"
    "    mov r1, sb\n"
    "    cmp r1, #1\n"
    "    bne .LSelectGraySchedule_340\n"
    ".LGrayMonday:\n"
    "    movs r0, #3\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_340:\n"
    "    mov r0, sb\n"
    "    cmp r0, #4\n"
    "    bne .LSelectGraySchedule_350\n"
    ".LGrayThursday:\n"
    "    movs r0, #4\n"
    "    b .LGrayReturn\n"
    ".LSelectGraySchedule_350:\n"
    "    movs r0, #2\n"
    "    b .LGrayReturn\n"
    ".LGrayDefault:\n"
    "    movs r0, #1\n"
    ".LGrayReturn:\n"
    "    add sp, #0x10\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .size SelectGraySchedule, . - SelectGraySchedule\n"
);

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
