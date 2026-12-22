#include "npc_schedule_stu.hh"
#include "game_state.hh"

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global SelectStuSchedule\n"
    "    .type SelectStuSchedule, %function\n"
    "    .thumb_func\n"
    "SelectStuSchedule:\n"
    "    push {r4, r5, lr}\n"
    "    sub sp, #4\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, .LStuWeddingFlags\n"
    "    adds r0, r5, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsrs r0, r0, #7\n"
    "    cmp r0, #0\n"
    "    bne .LStuAbsent\n"
    "    mov r4, sp\n"
    "    adds r1, r5, #0\n"
    "    adds r1, #0x10\n"
    "    mov r0, sp\n"
    "    bl __11GameDayDateRC12GameCalendar\n"
    "    ldrb r2, [r4, #1]\n"
    "    ldrb r1, [r4, #2]\n"
    "    ldrb r4, [r4, #3]\n"
    "    cmp r2, #2\n"
    "    bne .LStuCheckFestival\n"
    "    cmp r1, #0x1e\n"
    "    bne .LStuCheckFestival\n"
    "    ldr r3, .LStuTreatVisit\n"
    "    adds r0, r5, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1c\n"
    "    lsrs r0, r0, #0x1e\n"
    "    cmp r0, #2\n"
    "    beq .LStuCheckFestival\n"
    "    movs r0, #5\n"
    "    b .LStuReturn\n"
    "    movs r0, r0\n"
    ".LStuWeddingFlags:\n"
    "    .word 0x21EF\n"
    ".LStuTreatVisit:\n"
    "    .word 0x21C4\n"
    ".LStuCheckFestival:\n"
    "    adds r0, r2, #0\n"
    "    bl IsNpcScheduleDateListed\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LStuCheckEvent\n"
    "    movs r0, #4\n"
    "    b .LStuReturn\n"
    ".LStuCheckEvent:\n"
    "    ldr r1, .LStuEventFlags\n"
    "    adds r0, r5, r1\n"
    "    ldrb r0, [r0]\n"
    "    lsrs r0, r0, #7\n"
    "    cmp r0, #1\n"
    "    bne .LStuCheckWeekday\n"
    ".LStuAbsent:\n"
    "    movs r0, #0\n"
    "    b .LStuReturn\n"
    ".LStuEventFlags:\n"
    "    .word 0x2172\n"
    ".LStuCheckWeekday:\n"
    "    cmp r4, #1\n"
    "    beq .LStuSchoolDay\n"
    "    cmp r4, #3\n"
    "    bne .LStuCheckWeather\n"
    ".LStuSchoolDay:\n"
    "    movs r0, #3\n"
    "    b .LStuReturn\n"
    ".LStuCheckWeather:\n"
    "    ldr r0, [r5, #8]\n"
    "    cmp r0, #0\n"
    "    beq .LStuSunny\n"
    "    movs r0, #2\n"
    "    b .LStuReturn\n"
    ".LStuSunny:\n"
    "    movs r0, #1\n"
    ".LStuReturn:\n"
    "    add sp, #4\n"
    "    pop {r4, r5}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .size SelectStuSchedule, . - SelectStuSchedule\n"
);

extern "C" StuScheduleData const gStuScheduleData = {
    // descriptor
    {
        SelectStuSchedule,
        ARRAY_COUNT(gStuScheduleData.table_choices),
        gStuScheduleData.table_choices,
    },
    // table_choices
    {
        nullptr,
        &gStuScheduleData.table_storage[0],
        &gStuScheduleData.table_storage[1],
        &gStuScheduleData.table_storage[2],
        &gStuScheduleData.table_storage[3],
        &gStuScheduleData.table_storage[4],
    },
    // table_storage
    {
        { ARRAY_COUNT(gStuScheduleData.entries_0), gStuScheduleData.entries_0 },
        { ARRAY_COUNT(gStuScheduleData.entries_1), gStuScheduleData.entries_1 },
        { ARRAY_COUNT(gStuScheduleData.entries_2), gStuScheduleData.entries_2 },
        { ARRAY_COUNT(gStuScheduleData.entries_3), gStuScheduleData.entries_3 },
        { ARRAY_COUNT(gStuScheduleData.entries_4), gStuScheduleData.entries_4 },
    },
    // entries_0
    {
        { 0x00000000, &gStuScheduleData.payload_storage[0] },
        { 0x000001A4, &gStuScheduleData.payload_storage[1] },
        { 0x000001C7, &gStuScheduleData.payload_storage[2] },
        { 0x00000258, &gStuScheduleData.payload_storage[3] },
        { 0x0000027B, &gStuScheduleData.payload_storage[0] },
    },
    // entries_1
    {
        { 0x00000000, &gStuScheduleData.payload_storage[0] },
    },
    // entries_2
    {
        { 0x00000000, &gStuScheduleData.payload_storage[0] },
    },
    // entries_3
    {
        { 0x00000000, &gStuScheduleData.payload_storage[0] },
    },
    // entries_4
    {
        { 0x00000000, &gStuScheduleData.payload_storage[0] },
        { 0x00000078, &gStuScheduleData.payload_storage[6] },
        { 0x00000082, &gStuScheduleData.payload_storage[4] },
        { 0x000000B4, &gStuScheduleData.payload_storage[5] },
        { 0x000000BE, &gStuScheduleData.payload_storage[0] },
    },
    // payload_storage
    {
        { gStuScheduleData.points_0, ARRAY_COUNT(gStuScheduleData.points_0), 176, 160, 14, 0, true },
        { gStuScheduleData.points_1, ARRAY_COUNT(gStuScheduleData.points_1), 400, 160, 5, 0, false },
        { nullptr, 0, 1200, 200, 5, 0, false },
        { gStuScheduleData.points_3, ARRAY_COUNT(gStuScheduleData.points_3), 1200, 200, 5, 0, false },
        { nullptr, 0, 228, 145, 2, 1, false },
        { gStuScheduleData.points_5, ARRAY_COUNT(gStuScheduleData.points_5), 228, 145, 2, 0, false },
        { gStuScheduleData.points_6, ARRAY_COUNT(gStuScheduleData.points_6), 340, 0, 2, 0, false },
    },
    // points_0
    {
        { 96, 2, 120, 1, true },
        { 160, 2, 120, 0, true },
    },
    // points_1
    {
        { 2, 216, true },
        { 34, 1200, false },
        { 35, 200, true },
    },
    // points_3
    {
        { 1, 216, true },
        { 33, 400, false },
        { 35, 160, true },
    },
    // points_5
    {
        { 4, 340, false },
        { 10, 0, true },
    },
    // points_6
    {
        { 6, 145, true },
        { 10, 228, false },
    },
};
