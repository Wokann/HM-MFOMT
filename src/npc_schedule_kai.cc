#include "npc_schedule_kai.hh"
#include "game_state.hh"

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global SelectKaiSchedule\n"
    "    .type SelectKaiSchedule, %function\n"
    "    .thumb_func\n"
    "SelectKaiSchedule:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sb\n"
    "    mov r6, r8\n"
    "    push {r6, r7}\n"
    "    sub sp, #4\n"
    "    adds r7, r0, #0\n"
    "    mov r4, sp\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0x10\n"
    "    mov r0, sp\n"
    "    bl __11GameDayDateRC12GameCalendar\n"
    "    ldrb r5, [r4, #1]\n"
    "    ldrb r6, [r4, #2]\n"
    "    mov r8, r6\n"
    "    ldrb r4, [r4, #3]\n"
    "    mov sb, r4\n"
    "    ldr r1, .LKaiNpcs\n"
    "    adds r0, r7, r1\n"
    "    bl GetSpouseCharacterId__C13NpcCollection\n"
    "    cmp r0, #0x1a\n"
    "    bne .LKaiCheckSummer\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r6, #0\n"
    "    bl IsNpcScheduleDateListed\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LKaiCheckCollapse\n"
    "    cmp r5, #2\n"
    "    bne .LSelectKaiSchedule_76\n"
    "    cmp r6, #0xd\n"
    "    bne .LSelectKaiSchedule_76\n"
    "    movs r0, #5\n"
    "    b .LKaiReturn\n"
    ".LKaiNpcs:\n"
    "    .word 0x1ce4\n"
    ".LSelectKaiSchedule_76:\n"
    "    movs r0, #7\n"
    "    b .LKaiReturn\n"
    ".LKaiCheckCollapse:\n"
    "    ldr r1, .LKaiCollapseFlags\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1b\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #1\n"
    "    bne .LSelectKaiSchedule_104\n"
    "    movs r0, #6\n"
    "    b .LKaiReturn\n"
    "    movs r0, r0\n"
    ".LKaiCollapseFlags:\n"
    "    .word 0x2184\n"
    ".LSelectKaiSchedule_104:\n"
    "    ldr r1, [r7, #8]\n"
    "    subs r0, r1, #3\n"
    "    cmp r0, #1\n"
    "    bhi .LSelectKaiSchedule_116\n"
    "    movs r0, #8\n"
    "    b .LKaiReturn\n"
    ".LSelectKaiSchedule_116:\n"
    "    cmp r4, #0\n"
    "    bne .LSelectKaiSchedule_132\n"
    "    cmp r1, #0\n"
    "    bne .LSelectKaiSchedule_128\n"
    "    movs r0, #0xa\n"
    "    b .LKaiReturn\n"
    ".LSelectKaiSchedule_128:\n"
    "    movs r0, #9\n"
    "    b .LKaiReturn\n"
    ".LSelectKaiSchedule_132:\n"
    "    movs r0, #0xb\n"
    "    b .LKaiReturn\n"
    ".LKaiCheckSummer:\n"
    "    cmp r5, #1\n"
    "    bne .LKaiAbsent\n"
    "    movs r0, #1\n"
    "    mov r1, r8\n"
    "    bl IsNpcScheduleDateListed\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LKaiCheckWedding\n"
    "    movs r0, #4\n"
    "    b .LKaiReturn\n"
    ".LKaiCheckWedding:\n"
    "    ldr r1, .LKaiWeddingFlags\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1a\n"
    "    cmp r0, #0\n"
    "    blt .LKaiAbsent\n"
    "    mov r0, sb\n"
    "    cmp r0, #0\n"
    "    bne .LSelectKaiSchedule_196\n"
    "    ldr r0, [r7, #8]\n"
    "    cmp r0, #0\n"
    "    bne .LSelectKaiSchedule_192\n"
    "    movs r0, #2\n"
    "    b .LKaiReturn\n"
    "    movs r0, r0\n"
    ".LKaiWeddingFlags:\n"
    "    .word 0x21ef\n"
    ".LSelectKaiSchedule_192:\n"
    "    movs r0, #3\n"
    "    b .LKaiReturn\n"
    ".LSelectKaiSchedule_196:\n"
    "    movs r0, #1\n"
    "    b .LKaiReturn\n"
    ".LKaiAbsent:\n"
    "    movs r0, #0\n"
    ".LKaiReturn:\n"
    "    add sp, #4\n"
    "    pop {r3, r4}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .size SelectKaiSchedule, . - SelectKaiSchedule\n"
);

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
