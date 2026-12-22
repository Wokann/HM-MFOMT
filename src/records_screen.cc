#include "constants/fishing.h"
#include "constants/products.h"
#include "records_screen.hh"
#include "scroll_menu_rows.hh"
#include "game_state.hh"
#include "scroll_state.hh"
#include "font_draw.hh"
#include "font_decimal.hh"
#include "decimal_text.hh"
#include "item.hh"

#include <new>

extern "C" u8 const gAnimalFestivalIcon09Tiles[];
extern "C" u16 const gAnimalFestivalIcon09Palette[];
extern "C" u8 const gAdultChickenIconTiles[];
extern "C" u16 const gAdultChickenIconPalette[];
extern "C" u8 const gAdultCowIconTiles[];
extern "C" u16 const gAdultCowIconPalette[];
extern "C" u8 const gAdultSheepIconTiles[];
extern "C" u16 const gAdultSheepIconPalette[];

EC void AppendRecordsScreenSpriteRow(RecordsScreenPage * page, i32 x, i32 y,
    u8 const * tiles, u16 const * palette);

inline void RecordsScreenPageList::Push(RecordsScreenPageEntry const & entry)
{
    if (count < CAPACITY) {
        new (End()) RecordsScreenPageEntry(entry);
        ++count;
    }
}

RecordsScreenCore::RecordsScreenCore(GameStateSaveImage * image)
    : ScrollMenu(0), save(image), pages()
{
    RecordsScreenPageEntry entry;
    entry.Clear();
    entry.page = PAGE_FARM_DEGREE;
    pages.Push(entry);
    entry.page = PAGE_SHIPPING;
    pages.Push(entry);
    entry.page = PAGE_FISHING;
    pages.Push(entry);
    entry.page = PAGE_OTHER;
    pages.Push(entry);
    selected_page = 0;
    SelectPage(pages[0].page);
}


RecordsScreenPage::RecordsScreenPage(ScrollMenu * menu, GameStateSaveImage * image,
    u32 rows, char const * title)
    : ScrollMenuPage(menu, image, rows, title)
{
}

RecordsScreenPage::~RecordsScreenPage()
{
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global Draw__17RecordsScreenPage\n"
    "    .type Draw__17RecordsScreenPage, %function\n"
    "    .thumb_func\n"
    "Draw__17RecordsScreenPage:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0xc\n"
    "    adds r6, r0, #0\n"
    "    movs r0, #0\n"
    "    mov r8, r0\n"
    "    movs r1, #0xb7\n"
    "    lsls r1, r1, #3\n"
    "    adds r2, r6, r1\n"
    "    movs r3, #0\n"
    "    ldrsh r0, [r2, r3]\n"
    "    cmp r0, #0\n"
    "    bge .LDraw__17RecordsScreenPage_34\n"
    "    b .LDraw__17RecordsScreenPage_306\n"
    ".LDraw__17RecordsScreenPage_34:\n"
    "    adds r1, r0, #0\n"
    "    adds r1, #0x30\n"
    "    movs r0, #0xb2\n"
    "    lsls r0, r0, #3\n"
    "    adds r4, r6, r0\n"
    "    movs r3, #0\n"
    "    ldrsh r0, [r4, r3]\n"
    "    adds r0, #0x18\n"
    "    cmp r1, r0\n"
    "    bge .LDraw__17RecordsScreenPage_94\n"
    "    movs r7, #0xbc\n"
    "    lsls r7, r7, #3\n"
    "    adds r3, r6, r7\n"
    "    movs r5, #0\n"
    ".LDraw__17RecordsScreenPage_62:\n"
    "    strb r5, [r3]\n"
    "    adds r2, #0x2c\n"
    "    adds r3, #0x2c\n"
    "    movs r0, #1\n"
    "    add r8, r0\n"
    "    movs r1, #0\n"
    "    ldrsh r0, [r2, r1]\n"
    "    cmp r0, #0\n"
    "    blt .LDraw__17RecordsScreenPage_306\n"
    "    adds r1, r0, #0\n"
    "    adds r1, #0x30\n"
    "    movs r7, #0\n"
    "    ldrsh r0, [r4, r7]\n"
    "    adds r0, #0x18\n"
    "    cmp r1, r0\n"
    "    blt .LDraw__17RecordsScreenPage_62\n"
    ".LDraw__17RecordsScreenPage_94:\n"
    "    movs r0, #0x2c\n"
    "    mov r1, r8\n"
    "    muls r1, r0, r1\n"
    "    adds r0, r1, #0\n"
    "    adds r0, r6, r0\n"
    "    movs r1, #0xb7\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r0, r2]\n"
    "    cmp r0, #0\n"
    "    blt .LDraw__17RecordsScreenPage_306\n"
    "    add r3, sp, #4\n"
    "    mov sl, r3\n"
    "    add r7, sp, #8\n"
    "    mov sb, r7\n"
    ".LDraw__17RecordsScreenPage_126:\n"
    "    movs r0, #0x2c\n"
    "    mov r2, r8\n"
    "    muls r2, r0, r2\n"
    "    adds r5, r6, r2\n"
    "    adds r0, r5, r1\n"
    "    movs r3, #0\n"
    "    ldrsh r1, [r0, r3]\n"
    "    movs r7, #0xb2\n"
    "    lsls r7, r7, #3\n"
    "    adds r0, r6, r7\n"
    "    movs r3, #0\n"
    "    ldrsh r0, [r0, r3]\n"
    "    adds r0, #0xa0\n"
    "    cmp r1, r0\n"
    "    bgt .LDraw__17RecordsScreenPage_268\n"
    "    movs r0, #0xbc\n"
    "    lsls r0, r0, #3\n"
    "    adds r7, r5, r0\n"
    "    ldrb r0, [r7]\n"
    "    cmp r0, #0\n"
    "    bne .LDraw__17RecordsScreenPage_278\n"
    "    ldr r1, .LDraw__17RecordsScreenPageWord0\n"
    "    adds r0, r6, r1\n"
    "    adds r0, r0, r2\n"
    "    ldr r0, [r0]\n"
    "    lsls r4, r0, #2\n"
    "    adds r4, r4, r0\n"
    "    lsls r4, r4, #6\n"
    "    adds r4, r4, r0\n"
    "    lsls r4, r4, #2\n"
    "    adds r1, r4, r6\n"
    "    ldr r2, .LDraw__17RecordsScreenPageWord1\n"
    "    adds r1, r1, r2\n"
    "    movs r0, #0x14\n"
    "    mov r3, sl\n"
    "    strh r0, [r3]\n"
    "    movs r2, #2\n"
    "    strh r2, [r3, #2]\n"
    "    ldr r0, [sp, #4]\n"
    "    adds r1, #4\n"
    "    movs r2, #0\n"
    "    bl Clear2DGfxBuffer\n"
    "    ldr r3, .LDraw__17RecordsScreenPageWord2\n"
    "    adds r1, r5, r3\n"
    "    adds r4, r4, r6\n"
    "    ldr r0, .LDraw__17RecordsScreenPageWord1\n"
    "    adds r4, r4, r0\n"
    "    movs r3, #0x14\n"
    "    mov r2, sb\n"
    "    strh r3, [r2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r2, #2]\n"
    "    ldr r0, [sp, #8]\n"
    "    adds r4, #4\n"
    "    str r1, [sp]\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBuffer\n"
    "    movs r0, #1\n"
    "    strb r0, [r7]\n"
    "    b .LDraw__17RecordsScreenPage_278\n"
    "    movs r0, r0\n"
    ".LDraw__17RecordsScreenPageWord0:\n"
    "    .word 0x5dc\n"
    ".LDraw__17RecordsScreenPageWord1:\n"
    "    .word 0x1a58\n"
    ".LDraw__17RecordsScreenPageWord2:\n"
    "    .word 0x5bc\n"
    ".LDraw__17RecordsScreenPage_268:\n"
    "    movs r2, #0xbc\n"
    "    lsls r2, r2, #3\n"
    "    adds r1, r5, r2\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LDraw__17RecordsScreenPage_278:\n"
    "    movs r3, #1\n"
    "    add r8, r3\n"
    "    movs r0, #0x2c\n"
    "    mov r7, r8\n"
    "    muls r7, r0, r7\n"
    "    adds r0, r7, #0\n"
    "    adds r0, r6, r0\n"
    "    movs r1, #0xb7\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    movs r2, #0\n"
    "    ldrsh r0, [r0, r2]\n"
    "    cmp r0, #0\n"
    "    bge .LDraw__17RecordsScreenPage_126\n"
    ".LDraw__17RecordsScreenPage_306:\n"
    "    adds r0, r6, #0\n"
    "    bl Draw__14ScrollMenuPage\n"
    "    movs r0, #1\n"
    "    add sp, #0xc\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    movs r0, r0\n"
    "    .size Draw__17RecordsScreenPage, . - Draw__17RecordsScreenPage\n"
);

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global __21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage\n"
    "    .type __21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage, %function\n"
    "    .thumb_func\n"
    "__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x194\n"
    "    str r0, [sp, #0x14c]\n"
    "    ldr r0, .LDegreeWord0\n"
    "    str r0, [sp]\n"
    "    ldr r0, [sp, #0x14c]\n"
    "    movs r3, #0x25\n"
    "    bl __17RecordsScreenPageP10ScrollMenuP18GameStateSaveImageUiPCc\n"
    "    ldr r0, [sp, #0x14c]\n"
    "    ldr r2, .LDegreeWord1\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, .LDegreeWord2\n"
    "    str r0, [r1]\n"
    "    ldr r3, .LDegreeWord3\n"
    "    add r0, sp, #0xa4\n"
    "    movs r1, #4\n"
    "    movs r2, #2\n"
    "    strh r1, [r0]\n"
    "    strh r2, [r0, #2]\n"
    "    ldr r0, [r0]\n"
    "    ldr r5, [sp, #0x14c]\n"
    "    ldr r7, .LDegreeWord4\n"
    "    adds r4, r5, r7\n"
    "    str r3, [sp]\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0\n"
    "    movs r3, #0\n"
    "    bl DrawStringTo2DGfxBuffer\n"
    "    ldr r0, [r5]\n"
    "    bl GetHardwareDmaQueue\n"
    "    movs r3, #0x80\n"
    "    lsls r3, r3, #1\n"
    "    adds r6, r0, #0\n"
    "    add r0, sp, #8\n"
    "    adds r1, r4, #0\n"
    "    ldr r2, .LDegreeWord5\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    add r0, sp, #8\n"
    "    mov sl, r0\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_184\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_118\n"
    "    adds r0, r1, #0\n"
    "    add r1, sp, #8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_118:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    mov r5, sp\n"
    "    adds r5, #0x18\n"
    "    str r5, [sp, #0x178]\n"
    "    add r7, sp, #0x48\n"
    "    mov r8, r7\n"
    "    mov r0, sp\n"
    "    adds r0, #0x58\n"
    "    str r0, [sp, #0x17c]\n"
    "    mov r1, sp\n"
    "    adds r1, #0x78\n"
    "    str r1, [sp, #0x180]\n"
    "    mov r2, sp\n"
    "    adds r2, #0x7c\n"
    "    str r2, [sp, #0x184]\n"
    "    mov r3, sp\n"
    "    adds r3, #0xa0\n"
    "    str r3, [sp, #0x188]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_416\n"
    ".LDegreeWord0:\n"
    "    .word gText_Records_FarmDegree\n"
    ".LDegreeWord1:\n"
    "    .word 0x5b4\n"
    ".LDegreeWord2:\n"
    "    .word __vt_21FarmDegreeRecordsPage\n"
    ".LDegreeWord3:\n"
#if defined(REGION_JP)
    "    .word gText_Records_Girl\n"
#elif defined(REGION_US)
    "    .word gText_Records_Points\n"
#endif
    ".LDegreeWord4:\n"
    "    .word 0x427c\n"
    ".LDegreeWord5:\n"
    "    .word 0x6000700\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_184:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xac\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r6]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    subs r0, r4, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xa8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_212\n"
    "    adds r0, r1, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_212:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_242\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sb, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_246\n"
    "    mov r0, sb\n"
    "    bl RetryMemoryAllocation\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_246\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_242:\n"
    "    movs r0, #0\n"
    "    mov sb, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_246:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    ldr r2, [r6]\n"
    "    adds r3, r5, #0\n"
    "    mov r5, sp\n"
    "    adds r5, #0x18\n"
    "    str r5, [sp, #0x178]\n"
    "    add r7, sp, #0x48\n"
    "    mov r8, r7\n"
    "    mov r0, sp\n"
    "    adds r0, #0x58\n"
    "    str r0, [sp, #0x17c]\n"
    "    mov r1, sp\n"
    "    adds r1, #0x78\n"
    "    str r1, [sp, #0x180]\n"
    "    mov r4, sp\n"
    "    adds r4, #0x7c\n"
    "    str r4, [sp, #0x184]\n"
    "    adds r5, #0x88\n"
    "    str r5, [sp, #0x188]\n"
    "    ldr r7, [sp, #0x18c]\n"
    "    cmp r2, r7\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_318\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_292:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_308\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_308:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x18c]\n"
    "    cmp r2, r0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_292\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_318:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xac]\n"
    "    cmp r1, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_346\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_342\n"
    "    adds r0, r5, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_342:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_380\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_346:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_378\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_354:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_370\n"
    "    adds r0, r2, #0\n"
    "    mov r1, sl\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_370:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_354\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_378:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_380:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_396\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_390:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_390\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_396:\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_404\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_404:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sb\n"
    "    ldr r7, [sp, #0x190]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_416:\n"
    "    ldr r1, .LDegreeWord6\n"
    "    ldr r0, [sp, #0x178]\n"
    "    bl __22IndexedResourceArchivePCv\n"
    "    ldr r0, [sp, #0x14c]\n"
    "    ldr r0, [r0, #4]\n"
    "    str r0, [sp, #0x150]\n"
    "    movs r0, #0x2c\n"
    "    bl __builtin_new\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    ldr r3, .LDegreeWord7\n"
    "    adds r1, r2, r3\n"
    "    ldr r1, [r1]\n"
    "    bl InitializeFarmDegree\n"
    "    str r0, [sp, #8]\n"
    "    movs r4, #4\n"
    "    mov sb, r4\n"
    "    movs r5, #0\n"
    "    str r5, [sp, #0x154]\n"
    "    movs r7, #0\n"
    "    str r7, [sp, #0x158]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x15c]\n"
    ".LDegreeBranch466:\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    str r1, [sp, #0x160]\n"
    "    mov r2, sb\n"
    "    lsls r1, r2, #3\n"
    "    mov r3, r8\n"
    "    strh r1, [r3]\n"
    "    movs r0, #0x10\n"
    "    str r0, [r3, #4]\n"
    "    str r1, [sp, #0x170]\n"
    "    lsls r2, r2, #6\n"
    "    str r2, [sp, #0x174]\n"
    "    mov r4, sb\n"
    "    adds r4, #3\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r5, [sp, #0x154]\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0x164]\n"
    "    ldr r7, [sp, #0x15c]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x16c]\n"
    "    ldr r0, [sp, #0x15c]\n"
    "    cmp r0, #9\n"
    "    bls .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_516\n"
    "    bl .LDegreeBranch3564\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_516:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LDegreeWord8\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LDegreeWord6:\n"
    "    .word gCommonIndexedResourceArchive\n"
    ".LDegreeWord7:\n"
    "    .word 0x58c\n"
    ".LDegreeWord8:\n"
    "    .word .LDegreeTable\n"
    ".LDegreeTable:\n"
    "    .word .LDegreeCase9\n"
    ".LDegreeWord10:\n"
    "    .word .LDegreeCase10\n"
    ".LDegreeWord11:\n"
    "    .word .LDegreeCase11\n"
    ".LDegreeWord12:\n"
    "    .word .LDegreeCase12\n"
    ".LDegreeWord13:\n"
    "    .word .LDegreeCase13\n"
    ".LDegreeWord14:\n"
    "    .word .LDegreeCase14\n"
    ".LDegreeWord15:\n"
    "    .word .LDegreeCase15\n"
    ".LDegreeWord16:\n"
    "    .word .LDegreeCase16\n"
    ".LDegreeWord17:\n"
    "    .word .LDegreeCase17\n"
    ".LDegreeWord18:\n"
    "    .word .LDegreeCase18\n"
    ".LDegreeCase9:\n"
    "    add r4, sp, #0xb0\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0\n"
    "    bl __7ProductUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Product\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r5, [sp, #0x18]\n"
    "    add r4, sp, #0xb4\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r5, #0xc]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [r4]\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    ldr r3, [r5, #0x10]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x60]\n"
    "    mov r1, r8\n"
    "    str r0, [r1, #8]\n"
    "    ldr r0, [sp, #0x68]\n"
    "    str r0, [r1, #0xc]\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    ldr r3, .LDegreeWord19\n"
    "    adds r6, r2, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_656\n"
    "    bl .LDegreeBranch2948\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_656:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xc0\n"
    "    str r0, [r1]\n"
    "    ldr r3, [r6]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    subs r0, r4, r3\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xbc\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r3, #0\n"
    "    cmp r4, r2\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_686\n"
    "    add r0, sp, #0xc0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_686:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_724\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_714\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_714:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_728\n"
    "    movs r0, r0\n"
    ".LDegreeWord19:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_724:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_728:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    mov r5, sb\n"
    "    lsls r5, r5, #6\n"
    "    str r5, [sp, #0x174]\n"
    "    mov r7, sb\n"
    "    adds r7, #3\n"
    "    str r7, [sp, #0x168]\n"
    "    ldr r0, [sp, #0x154]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x164]\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    cmp r3, r4\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_792\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_766:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_782\n"
    "    adds r0, r2, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_782:\n"
    "    adds r3, #0x10\n"
    "    adds r2, #0x10\n"
    "    ldr r5, [sp, #0x18c]\n"
    "    cmp r3, r5\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_766\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_792:\n"
    "    adds r5, r2, #0\n"
    "    ldr r1, [sp, #0xc0]\n"
    "    cmp r1, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_820\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_816\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_816:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_854\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_820:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_852\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_828:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_844\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_844:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_828\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_852:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_854:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_870\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_864:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_864\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_870:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_880\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_880:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x190]\n"
    "    str r1, [r6]\n"
    "    bl .LDegreeBranch3560\n"
    ".LDegreeCase10:\n"
    "    add r4, sp, #0xc4\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x3f\n"
    "    bl __7ProductUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Product\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r5, [sp, #0x18]\n"
    "    add r4, sp, #0xc8\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r5, #0xc]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [r4]\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    ldr r3, [r5, #0x10]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x60]\n"
    "    mov r2, r8\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [sp, #0x68]\n"
    "    str r0, [r2, #0xc]\n"
    "    ldr r3, [sp, #0x14c]\n"
    "    ldr r4, .LDegreeWord20\n"
    "    adds r6, r3, r4\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_968\n"
    "    bl .LDegreeBranch3266\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_968:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xd4\n"
    "    str r0, [r1]\n"
    "    ldr r3, [r6]\n"
    "    ldr r2, [sp, #0x18c]\n"
    "    subs r0, r2, r3\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xd0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r3, #0\n"
    "    cmp r4, r2\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_998\n"
    "    add r0, sp, #0xd4\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_998:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1036\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1026\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1026:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1040\n"
    "    movs r0, r0\n"
    ".LDegreeWord20:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1036:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1040:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    mov r4, sb\n"
    "    lsls r4, r4, #6\n"
    "    str r4, [sp, #0x174]\n"
    "    mov r5, sb\n"
    "    adds r5, #3\n"
    "    str r5, [sp, #0x168]\n"
    "    ldr r7, [sp, #0x154]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x164]\n"
    "    ldr r0, [sp, #0x15c]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x16c]\n"
    "    ldr r1, [sp, #0x18c]\n"
    "    cmp r3, r1\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1104\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1078:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1094\n"
    "    adds r0, r2, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1094:\n"
    "    adds r3, #0x10\n"
    "    adds r2, #0x10\n"
    "    ldr r0, [sp, #0x18c]\n"
    "    cmp r3, r0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1078\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1104:\n"
    "    adds r5, r2, #0\n"
    "    ldr r1, [sp, #0xd4]\n"
    "    cmp r1, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1132\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1128\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1128:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1166\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1132:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1164\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1140:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1156\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1156:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1140\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1164:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1166:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1180\n"
    "    bl .LDegreeBranch3542\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1180:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1180\n"
    "    bl .LDegreeBranch3542\n"
    ".LDegreeCase11:\n"
    "    ldr r0, .LDegreeWord21\n"
    "    mov r1, r8\n"
    "    str r0, [r1, #8]\n"
    "    ldr r0, .LDegreeWord22\n"
    "    str r0, [r1, #0xc]\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    ldr r3, .LDegreeWord23\n"
    "    adds r6, r2, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1216\n"
    "    b .LDegreeBranch2948\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1216:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xdc\n"
    "    str r0, [r1]\n"
    "    ldr r3, [r6]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    subs r0, r4, r3\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xd8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r3, #0\n"
    "    cmp r4, r2\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1246\n"
    "    add r0, sp, #0xdc\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1246:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1292\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1274\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1274:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1296\n"
    "    movs r0, r0\n"
    ".LDegreeWord21:\n"
    "    .word gAdultCowIconTiles\n"
    ".LDegreeWord22:\n"
    "    .word gAdultCowIconPalette\n"
    ".LDegreeWord23:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1292:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1296:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    mov r5, sb\n"
    "    lsls r5, r5, #6\n"
    "    str r5, [sp, #0x174]\n"
    "    mov r7, sb\n"
    "    adds r7, #3\n"
    "    str r7, [sp, #0x168]\n"
    "    ldr r0, [sp, #0x154]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x164]\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    cmp r3, r4\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1360\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1334:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1350\n"
    "    adds r0, r2, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1350:\n"
    "    adds r3, #0x10\n"
    "    adds r2, #0x10\n"
    "    ldr r5, [sp, #0x18c]\n"
    "    cmp r3, r5\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1334\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1360:\n"
    "    adds r5, r2, #0\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r1, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1388\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1384\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1384:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1422\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1388:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1420\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1396:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1412\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1412:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1396\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1420:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1422:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1438\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1432:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1432\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1438:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1448\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1448:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x190]\n"
    "    str r1, [r6]\n"
    "    bl .LDegreeBranch3560\n"
    ".LDegreeCase12:\n"
    "    ldr r0, .LDegreeWord24\n"
    "    mov r2, r8\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, .LDegreeWord25\n"
    "    str r0, [r2, #0xc]\n"
    "    ldr r3, [sp, #0x14c]\n"
    "    ldr r4, .LDegreeWord26\n"
    "    adds r6, r3, r4\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1486\n"
    "    b .LDegreeBranch3266\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1486:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xe4\n"
    "    str r0, [r1]\n"
    "    ldr r3, [r6]\n"
    "    ldr r2, [sp, #0x18c]\n"
    "    subs r0, r2, r3\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xe0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r3, #0\n"
    "    cmp r4, r2\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1516\n"
    "    add r0, sp, #0xe4\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1516:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1560\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1544\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1544:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1564\n"
    ".LDegreeWord24:\n"
    "    .word gFarmStatusHarvestGoddessPortraitTiles\n"
    ".LDegreeWord25:\n"
    "    .word gFarmStatusHarvestGoddessPortraitPalette\n"
    ".LDegreeWord26:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1560:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1564:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    mov r4, sb\n"
    "    lsls r4, r4, #6\n"
    "    str r4, [sp, #0x174]\n"
    "    mov r5, sb\n"
    "    adds r5, #3\n"
    "    str r5, [sp, #0x168]\n"
    "    ldr r7, [sp, #0x154]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x164]\n"
    "    ldr r0, [sp, #0x15c]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x16c]\n"
    "    ldr r1, [sp, #0x18c]\n"
    "    cmp r3, r1\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1628\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1602:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1618\n"
    "    adds r0, r2, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1618:\n"
    "    adds r3, #0x10\n"
    "    adds r2, #0x10\n"
    "    ldr r0, [sp, #0x18c]\n"
    "    cmp r3, r0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1602\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1628:\n"
    "    adds r5, r2, #0\n"
    "    ldr r1, [sp, #0xe4]\n"
    "    cmp r1, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1656\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1652\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1652:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1690\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1656:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1688\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1664:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1680\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1680:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1664\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1688:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1690:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1702\n"
    "    b .LDegreeBranch3542\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1702:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1702\n"
    "    b .LDegreeBranch3542\n"
    ".LDegreeCase13:\n"
    "    add r4, sp, #0xc\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x4d\n"
    "    bl __4FoodUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C4Food\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r5, [sp, #0x18]\n"
    "    add r4, sp, #0xe8\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r5, #0xc]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [r4]\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    ldr r3, [r5, #0x10]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x60]\n"
    "    mov r1, r8\n"
    "    str r0, [r1, #8]\n"
    "    ldr r0, [sp, #0x68]\n"
    "    str r0, [r1, #0xc]\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    ldr r3, .LDegreeWord27\n"
    "    adds r6, r2, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1784\n"
    "    b .LDegreeBranch2948\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1784:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xf4\n"
    "    str r0, [r1]\n"
    "    ldr r3, [r6]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    subs r0, r4, r3\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xf0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    adds r1, r3, #0\n"
    "    cmp r4, r2\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1814\n"
    "    add r0, sp, #0xf4\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1814:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1852\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1842\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1842:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1856\n"
    "    movs r0, r0\n"
    ".LDegreeWord27:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1852:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1856:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    mov r5, sb\n"
    "    lsls r5, r5, #6\n"
    "    str r5, [sp, #0x174]\n"
    "    mov r7, sb\n"
    "    adds r7, #3\n"
    "    str r7, [sp, #0x168]\n"
    "    ldr r0, [sp, #0x154]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x164]\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    cmp r3, r4\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1920\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1894:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1910\n"
    "    adds r0, r2, #0\n"
    "    adds r1, r3, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1910:\n"
    "    adds r3, #0x10\n"
    "    adds r2, #0x10\n"
    "    ldr r5, [sp, #0x18c]\n"
    "    cmp r3, r5\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1894\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1920:\n"
    "    adds r5, r2, #0\n"
    "    ldr r1, [sp, #0xf4]\n"
    "    cmp r1, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1948\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1944\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1944:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1982\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1948:\n"
    "    adds r3, r1, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1980\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1956:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1972\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1972:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1956\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1980:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1982:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1998\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1992:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1992\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_1998:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2008\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2008:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x190]\n"
    "    str r1, [r6]\n"
    "    b .LDegreeBranch3560\n"
    ".LDegreeCase14:\n"
    "    add r4, sp, #0xf8\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x5e\n"
    "    bl __7ArticleUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Article\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r5, [sp, #0x18]\n"
    "    add r4, sp, #0xfc\n"
    "    adds r0, r4, #0\n"
    "    ldr r3, [r5, #0xc]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [r4]\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    ldr r3, [r5, #0x10]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x60]\n"
    "    mov r2, r8\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [sp, #0x68]\n"
    "    str r0, [r2, #0xc]\n"
    "    ldr r3, [sp, #0x14c]\n"
    "    ldr r4, .LDegreeWord28\n"
    "    adds r6, r3, r4\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2092\n"
    "    b .LDegreeBranch3266\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2092:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x108\n"
    "    str r0, [r1]\n"
    "    ldr r2, [r6]\n"
    "    ldr r3, [sp, #0x18c]\n"
    "    subs r0, r3, r2\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x104\n"
    "    str r4, [r0]\n"
    "    adds r3, r1, #0\n"
    "    ldr r1, [r1]\n"
    "    cmp r4, r1\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2122\n"
    "    adds r0, r3, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2122:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2160\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2150\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2150:\n"
    "    ldr r2, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2164\n"
    "    movs r0, r0\n"
    ".LDegreeWord28:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2160:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2164:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r3, r5, #0\n"
    "    mov r4, sb\n"
    "    lsls r4, r4, #6\n"
    "    str r4, [sp, #0x174]\n"
    "    mov r5, sb\n"
    "    adds r5, #3\n"
    "    str r5, [sp, #0x168]\n"
    "    ldr r7, [sp, #0x154]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x164]\n"
    "    ldr r0, [sp, #0x15c]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x16c]\n"
    "    ldr r1, [sp, #0x18c]\n"
    "    cmp r2, r1\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2226\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2200:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2216\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2216:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x18c]\n"
    "    cmp r2, r0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2200\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2226:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x108\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2256\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2252\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2252:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2290\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2256:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2288\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2264:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2280\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2280:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2264\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2288:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2290:\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r2, [r6]\n"
    "    adds r0, r2, #0\n"
    "    cmp r2, r1\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2306\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2300:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2300\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2306:\n"
    "    cmp r2, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2312\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3552\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2312:\n"
    "    adds r0, r2, #0\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3548\n"
    ".LDegreeCase15:\n"
    "    add r4, sp, #0x10c\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0\n"
    "    bl __4ToolUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C4Tool\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r4, [sp, #0x18]\n"
    "    add r0, sp, #0x110\n"
    "    ldr r3, [r4, #0xc]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    add r0, sp, #0x110\n"
    "    ldr r0, [r0]\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    ldr r3, [r4, #0x10]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x60]\n"
    "    mov r1, r8\n"
    "    str r0, [r1, #8]\n"
    "    ldr r0, [sp, #0x68]\n"
    "    str r0, [r1, #0xc]\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    ldr r3, .LDegreeWord29\n"
    "    adds r6, r2, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2390\n"
    "    b .LDegreeBranch2948\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2390:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x11c\n"
    "    str r0, [r1]\n"
    "    ldr r2, [r6]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    subs r0, r4, r2\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x118\n"
    "    str r4, [r0]\n"
    "    adds r5, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r3, sp, #0x118\n"
    "    adds r1, r2, #0\n"
    "    cmp r4, r0\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2424\n"
    "    adds r3, r5, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2424:\n"
    "    ldr r0, [r3]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2460\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2452\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2452:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2464\n"
    ".LDegreeWord29:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2460:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2464:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r2, r1, #0\n"
    "    adds r3, r5, #0\n"
    "    mov r5, sb\n"
    "    lsls r5, r5, #6\n"
    "    str r5, [sp, #0x174]\n"
    "    mov r7, sb\n"
    "    adds r7, #3\n"
    "    str r7, [sp, #0x168]\n"
    "    ldr r0, [sp, #0x154]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x164]\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    cmp r2, r4\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2528\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2502:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2518\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2518:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0x18c]\n"
    "    cmp r2, r5\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2502\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2528:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x11c\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2558\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2554\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2554:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2592\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2558:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2590\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2566:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2582\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2582:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2566\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2590:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2592:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2608\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2602:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2602\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2608:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2618\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2618:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x190]\n"
    "    str r1, [r6]\n"
    "    b .LDegreeBranch3560\n"
    ".LDegreeCase16:\n"
    "    add r4, sp, #0x120\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0x59\n"
    "    bl __7ArticleUi\n"
    "    adds r0, r4, #0\n"
    "    bl GetIconId__C7Article\n"
    "    lsls r0, r0, #0x10\n"
    "    lsrs r2, r0, #0x10\n"
    "    ldr r4, [sp, #0x18]\n"
    "    add r0, sp, #0x124\n"
    "    ldr r3, [r4, #0xc]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    add r0, sp, #0x124\n"
    "    ldr r0, [r0]\n"
    "    ldrh r2, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    ldr r3, [r4, #0x10]\n"
    "    add r1, sp, #0x18\n"
    "    bl _call_via_r3\n"
    "    ldr r0, [sp, #0x60]\n"
    "    mov r2, r8\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, [sp, #0x68]\n"
    "    str r0, [r2, #0xc]\n"
    "    ldr r3, [sp, #0x14c]\n"
    "    ldr r4, .LDegreeWord30\n"
    "    adds r6, r3, r4\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2702\n"
    "    b .LDegreeBranch3266\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2702:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x130\n"
    "    str r0, [r1]\n"
    "    ldr r2, [r6]\n"
    "    ldr r3, [sp, #0x18c]\n"
    "    subs r0, r3, r2\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x12c\n"
    "    str r4, [r0]\n"
    "    adds r5, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r3, sp, #0x12c\n"
    "    adds r1, r2, #0\n"
    "    cmp r4, r0\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2736\n"
    "    adds r3, r5, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2736:\n"
    "    ldr r0, [r3]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2772\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2764\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2764:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2776\n"
    ".LDegreeWord30:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2772:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2776:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r2, r1, #0\n"
    "    adds r3, r5, #0\n"
    "    mov r4, sb\n"
    "    lsls r4, r4, #6\n"
    "    str r4, [sp, #0x174]\n"
    "    mov r5, sb\n"
    "    adds r5, #3\n"
    "    str r5, [sp, #0x168]\n"
    "    ldr r7, [sp, #0x154]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x164]\n"
    "    ldr r0, [sp, #0x15c]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x16c]\n"
    "    ldr r1, [sp, #0x18c]\n"
    "    cmp r2, r1\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2840\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2814:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2830\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2830:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x18c]\n"
    "    cmp r2, r0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2814\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2840:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x130\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2870\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2866\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2866:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2904\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2870:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2902\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2878:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2894\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2894:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2878\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2902:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2904:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2916\n"
    "    b .LDegreeBranch3542\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2916:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2916\n"
    "    b .LDegreeBranch3542\n"
    ".LDegreeCase17:\n"
    "    ldr r0, .LDegreeWord31\n"
    "    mov r1, r8\n"
    "    str r0, [r1, #8]\n"
    "    ldr r0, .LDegreeWord32\n"
    "    str r0, [r1, #0xc]\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    ldr r3, .LDegreeWord33\n"
    "    adds r6, r2, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3008\n"
    ".LDegreeBranch2948:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2964\n"
    "    adds r0, r1, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_2964:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    mov r0, sb\n"
    "    lsls r0, r0, #6\n"
    "    str r0, [sp, #0x174]\n"
    "    mov r1, sb\n"
    "    adds r1, #3\n"
    "    str r1, [sp, #0x168]\n"
    "    ldr r2, [sp, #0x154]\n"
    "    adds r2, #1\n"
    "    str r2, [sp, #0x164]\n"
    "    ldr r3, [sp, #0x15c]\n"
    "    adds r3, #1\n"
    "    str r3, [sp, #0x16c]\n"
    "    b .LDegreeBranch3564\n"
    ".LDegreeWord31:\n"
    "    .word gFarmStatusRedRingIconTiles\n"
    ".LDegreeWord32:\n"
    "    .word gFarmStatusRedRingIconPalette\n"
    ".LDegreeWord33:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3008:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x138\n"
    "    str r0, [r1]\n"
    "    ldr r2, [r6]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    subs r0, r4, r2\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x134\n"
    "    str r4, [r0]\n"
    "    adds r5, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r3, sp, #0x134\n"
    "    adds r1, r2, #0\n"
    "    cmp r4, r0\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3042\n"
    "    adds r3, r5, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3042:\n"
    "    ldr r0, [r3]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3074\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3070\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3070:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3078\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3074:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3078:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r2, r1, #0\n"
    "    adds r3, r5, #0\n"
    "    mov r5, sb\n"
    "    lsls r5, r5, #6\n"
    "    str r5, [sp, #0x174]\n"
    "    mov r7, sb\n"
    "    adds r7, #3\n"
    "    str r7, [sp, #0x168]\n"
    "    ldr r0, [sp, #0x154]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x164]\n"
    "    ldr r1, [sp, #0x15c]\n"
    "    adds r1, #1\n"
    "    str r1, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x18c]\n"
    "    cmp r2, r4\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3142\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3116:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3132\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3132:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r5, [sp, #0x18c]\n"
    "    cmp r2, r5\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3116\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3142:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x138\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3172\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3168\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r7}\n"
    "    stm r0!, {r2, r3, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3168:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3206\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3172:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3204\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3180:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3196\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3196:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3180\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3204:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3206:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3222\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3216:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3216\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3222:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3232\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3232:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x190]\n"
    "    str r1, [r6]\n"
    "    b .LDegreeBranch3560\n"
    ".LDegreeCase18:\n"
    "    ldr r0, .LDegreeWord34\n"
    "    mov r2, r8\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, .LDegreeWord35\n"
    "    str r0, [r2, #0xc]\n"
    "    ldr r3, [sp, #0x14c]\n"
    "    ldr r4, .LDegreeWord36\n"
    "    adds r6, r3, r4\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3328\n"
    ".LDegreeBranch3266:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3282\n"
    "    adds r0, r1, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r5, r7}\n"
    "    stm r0!, {r2, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3282:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    mov r3, sb\n"
    "    lsls r3, r3, #6\n"
    "    str r3, [sp, #0x174]\n"
    "    mov r4, sb\n"
    "    adds r4, #3\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r5, [sp, #0x154]\n"
    "    adds r5, #1\n"
    "    str r5, [sp, #0x164]\n"
    "    ldr r7, [sp, #0x15c]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x16c]\n"
    "    b .LDegreeBranch3564\n"
    "    movs r0, r0\n"
    ".LDegreeWord34:\n"
    "    .word gFarmStatusFarmerPortraitTiles\n"
    ".LDegreeWord35:\n"
    "    .word gFarmStatusFarmerPortraitPalette\n"
    ".LDegreeWord36:\n"
    "    .word 0x594\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3328:\n"
    "    str r1, [sp, #0x18c]\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x140\n"
    "    str r0, [r1]\n"
    "    ldr r2, [r6]\n"
    "    ldr r3, [sp, #0x18c]\n"
    "    subs r0, r3, r2\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x13c\n"
    "    str r4, [r0]\n"
    "    adds r5, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r3, sp, #0x13c\n"
    "    adds r1, r2, #0\n"
    "    cmp r4, r0\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3362\n"
    "    adds r3, r5, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3362:\n"
    "    ldr r0, [r3]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3394\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3390\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3390:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3398\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3394:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3398:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r2, r1, #0\n"
    "    adds r3, r5, #0\n"
    "    mov r4, sb\n"
    "    lsls r4, r4, #6\n"
    "    str r4, [sp, #0x174]\n"
    "    mov r5, sb\n"
    "    adds r5, #3\n"
    "    str r5, [sp, #0x168]\n"
    "    ldr r7, [sp, #0x154]\n"
    "    adds r7, #1\n"
    "    str r7, [sp, #0x164]\n"
    "    ldr r0, [sp, #0x15c]\n"
    "    adds r0, #1\n"
    "    str r0, [sp, #0x16c]\n"
    "    ldr r1, [sp, #0x18c]\n"
    "    cmp r2, r1\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3462\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3436:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3452\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3452:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    ldr r0, [sp, #0x18c]\n"
    "    cmp r2, r0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3436\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3462:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x140\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3492\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3488\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3488:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3526\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3492:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3524\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3500:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3516\n"
    "    adds r0, r2, #0\n"
    "    mov r1, r8\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x54]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3516:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3500\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3524:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3526:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .LDegreeBranch3542\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3536:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3536\n"
    ".LDegreeBranch3542:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3552\n"
    "    adds r0, r1, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3548:\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3552:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sl\n"
    "    ldr r7, [sp, #0x190]\n"
    "    str r7, [r6]\n"
    ".LDegreeBranch3560:\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDegreeBranch3564:\n"
    "    ldr r1, [sp, #0x180]\n"
    "    ldr r0, .LDegreeWord37\n"
    "    strh r0, [r1]\n"
    "    movs r6, #0\n"
    "    ldr r0, [sp, #0x184]\n"
    "    strb r6, [r0]\n"
    "    str r6, [r1, #0x24]\n"
    "    ldr r0, [sp, #0x188]\n"
    "    strb r6, [r0]\n"
    "    movs r7, #0\n"
    "    add r2, sp, #0x170\n"
    "    ldrh r2, [r2]\n"
    "    strh r2, [r1]\n"
    "    ldr r0, [sp, #8]\n"
    "    ldr r1, [sp, #0x160]\n"
    "    bl GetFarmDegreeLabel\n"
    "    adds r5, r0, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, #0x1c\n"
    "    bls .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3612\n"
    "    movs r4, #0x1c\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3612:\n"
    "    ldr r0, [sp, #0x184]\n"
    "    adds r1, r5, #0\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    ldr r3, [sp, #0x184]\n"
    "    adds r0, r3, r4\n"
    "    strb r7, [r0]\n"
    "    movs r5, #7\n"
    "    ldr r4, [sp, #0x154]\n"
    "    ands r5, r4\n"
    "    ldr r7, [sp, #0x180]\n"
    "    str r5, [r7, #0x24]\n"
    "    movs r0, #0x2c\n"
    "    adds r1, r4, #0\n"
    "    adds r4, r1, #0\n"
    "    muls r4, r0, r4\n"
    "    ldr r2, [sp, #0x14c]\n"
    "    adds r4, r4, r2\n"
    "    movs r3, #0xb7\n"
    "    lsls r3, r3, #3\n"
    "    adds r4, r4, r3\n"
    "    ldrh r0, [r7]\n"
    "    strh r0, [r4]\n"
    "    adds r0, r4, #4\n"
    "    ldr r1, [sp, #0x184]\n"
    "    bl strcpy\n"
    "    ldr r0, [r7, #0x24]\n"
    "    str r0, [r4, #0x24]\n"
    "    ldr r7, [sp, #0x188]\n"
    "    ldrb r0, [r7]\n"
    "    adds r4, #0x28\n"
    "    strb r0, [r4]\n"
    "    add r0, sp, #0x170\n"
    "    ldrh r1, [r0]\n"
    "    ldr r0, [sp, #0x17c]\n"
    "    strh r1, [r0]\n"
    "    lsls r4, r5, #2\n"
    "    adds r4, r4, r5\n"
    "    lsls r0, r4, #6\n"
    "    adds r0, r0, r5\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, [sp, #0x14c]\n"
    "    adds r0, r0, r1\n"
    "    ldr r2, .LDegreeWord38\n"
    "    adds r0, r0, r2\n"
    "    ldr r3, [sp, #0x17c]\n"
    "    str r0, [r3, #4]\n"
    "    lsls r4, r4, #3\n"
    "    movs r5, #0xc0\n"
    "    lsls r5, r5, #1\n"
    "    adds r4, r4, r5\n"
    "    ldr r7, [sp, #0x150]\n"
    "    ldr r0, [r7, #0x18]\n"
    "    ldr r1, [sp, #0x174]\n"
    "    adds r0, r0, r1\n"
    "    adds r0, #8\n"
    "    str r6, [sp]\n"
    "    movs r1, #0x20\n"
    "    str r1, [sp, #4]\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x14\n"
    "    movs r3, #2\n"
    "    bl Fill2DGfxTilemapRect\n"
    "    lsls r4, r4, #5\n"
    "    movs r0, #0xc0\n"
    "    lsls r0, r0, #0x13\n"
    "    adds r4, r4, r0\n"
    "    ldr r2, [sp, #0x17c]\n"
    "    str r4, [r2, #8]\n"
    "    movs r0, #0xa0\n"
    "    lsls r0, r0, #3\n"
    "    str r0, [r2, #0xc]\n"
    "    ldr r3, [sp, #0x14c]\n"
    "    ldr r4, .LDegreeWord39\n"
    "    adds r6, r3, r4\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3812\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3792\n"
    "    adds r0, r1, #0\n"
    "    ldr r1, [sp, #0x17c]\n"
    "    ldm r1!, {r2, r5, r7}\n"
    "    stm r0!, {r2, r5, r7}\n"
    "    ldr r1, [sp, #0x64]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3792:\n"
    "    ldr r0, [r6, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r6, #4]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4020\n"
    ".LDegreeWord37:\n"
    "    .word 0xffff\n"
    ".LDegreeWord38:\n"
    "    .word 0x1a5c\n"
    ".LDegreeWord39:\n"
    "    .word 0x5a4\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3812:\n"
    "    mov sl, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x148\n"
    "    str r0, [r1]\n"
    "    ldr r2, [r6]\n"
    "    mov r3, sl\n"
    "    subs r0, r3, r2\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x144\n"
    "    str r4, [r0]\n"
    "    adds r5, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r3, sp, #0x144\n"
    "    adds r1, r2, #0\n"
    "    cmp r4, r0\n"
    "    bhs .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3846\n"
    "    adds r3, r5, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3846:\n"
    "    ldr r0, [r3]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3878\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sb, r4\n"
    "    cmp r0, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3874\n"
    "    mov r0, sb\n"
    "    bl RetryMemoryAllocation\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3874:\n"
    "    ldr r1, [r6]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3882\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3878:\n"
    "    movs r0, #0\n"
    "    mov sb, r0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3882:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x190]\n"
    "    adds r2, r1, #0\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, sl\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3918\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3894:\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3910\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3910:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, sl\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3894\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3918:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x148\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3948\n"
    "    cmp r5, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3944\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x17c]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [sp, #0x64]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3944:\n"
    "    adds r5, #0x10\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3982\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3948:\n"
    "    adds r3, r0, #0\n"
    "    adds r2, r5, #0\n"
    "    cmp r3, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3980\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3956:\n"
    "    cmp r2, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3972\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x17c]\n"
    "    ldm r1!, {r4, r5, r7}\n"
    "    stm r0!, {r4, r5, r7}\n"
    "    ldr r1, [sp, #0x64]\n"
    "    str r1, [r0]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3972:\n"
    "    subs r3, #1\n"
    "    adds r2, #0x10\n"
    "    cmp r3, #0\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3956\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3980:\n"
    "    adds r5, r2, #0\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3982:\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r1, [r6]\n"
    "    adds r0, r1, #0\n"
    "    cmp r1, r2\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3998\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3992:\n"
    "    adds r0, #0x10\n"
    "    cmp r0, r2\n"
    "    bne .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3992\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_3998:\n"
    "    cmp r1, #0\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4008\n"
    "    adds r0, r1, #0\n"
    "    bl free\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4008:\n"
    "    ldr r0, [sp, #0x190]\n"
    "    add r0, sb\n"
    "    ldr r7, [sp, #0x190]\n"
    "    str r7, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4020:\n"
    "    ldr r0, [sp, #0x160]\n"
    "    cmp r0, #0xa\n"
    "    beq .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4070\n"
    "    ldr r0, [sp, #8]\n"
    "    ldr r1, [sp, #0x160]\n"
    "    bl GetFarmDegreeScore\n"
    "    adds r4, r0, #0\n"
    "    ldr r2, [sp, #0x150]\n"
    "    ldr r1, [r2, #0x18]\n"
    "    ldr r3, [sp, #0x174]\n"
    "    adds r1, r1, r3\n"
    "    adds r1, #0x2e\n"
    "    movs r2, #0x90\n"
    "    lsls r2, r2, #1\n"
    "    movs r0, #0x20\n"
    "    str r0, [sp]\n"
    "    adds r0, r4, #0\n"
    "    movs r3, #0\n"
#if defined(REGION_JP)
    "    bl DrawDecimalTo2x2Tilemap\n"
#elif defined(REGION_US)
    "    bl DrawDecimalTo1x2Tilemap\n"
#endif
    "    ldr r5, [sp, #0x158]\n"
    "    adds r5, r5, r4\n"
    "    str r5, [sp, #0x158]\n"
    "    b .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4096\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4070:\n"
    "    ldr r7, [sp, #0x150]\n"
    "    ldr r1, [r7, #0x18]\n"
    "    ldr r0, [sp, #0x174]\n"
    "    adds r1, r1, r0\n"
    "    adds r1, #0x2e\n"
    "    movs r2, #0x90\n"
    "    lsls r2, r2, #1\n"
    "    movs r0, #0x20\n"
    "    str r0, [sp]\n"
    "    ldr r0, [sp, #0x158]\n"
    "    movs r3, #0\n"
#if defined(REGION_JP)
    "    bl DrawDecimalTo2x2Tilemap\n"
#elif defined(REGION_US)
    "    bl DrawDecimalTo1x2Tilemap\n"
#endif
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4096:\n"
    "    ldr r1, [sp, #0x150]\n"
    "    ldr r0, [r1, #0x18]\n"
    "    ldr r2, [sp, #0x174]\n"
    "    adds r0, r0, r2\n"
    "    adds r0, #0x30\n"
    "    movs r1, #0\n"
    "    str r1, [sp]\n"
    "    movs r1, #0x20\n"
    "    str r1, [sp, #4]\n"
    "    movs r1, #0x38\n"
    "    movs r2, #4\n"
    "    movs r3, #2\n"
    "    bl Fill2DGfxTilemapRect\n"
    "    ldr r3, [sp, #0x168]\n"
    "    mov sb, r3\n"
    "    ldr r4, [sp, #0x164]\n"
    "    str r4, [sp, #0x154]\n"
    "    ldr r5, [sp, #0x16c]\n"
    "    str r5, [sp, #0x15c]\n"
    "    cmp r5, #0xa\n"
    "    bgt .L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4144\n"
    "    bl .LDegreeBranch466\n"
    ".L__21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage_4144:\n"
    "    ldr r7, [sp, #0x14c]\n"
    "    ldr r0, [r7, #4]\n"
    "    lsls r1, r3, #0x13\n"
    "    asrs r1, r1, #0x10\n"
    "    bl SetScrollBottomLimit\n"
    "    ldr r0, [sp, #8]\n"
    "    bl __builtin_delete\n"
    "    ldr r0, .LDegreeWord40\n"
    "    str r0, [sp, #0x18]\n"
    "    ldr r0, [sp, #0x14c]\n"
    "    add sp, #0x194\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    ".LDegreeWord40:\n"
    "    .word __vt_23IndexedResourceProvider\n"
    "    .size __21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage, . - __21FarmDegreeRecordsPageP10ScrollMenuP18GameStateSaveImage\n"
);

u32 FarmDegreeRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

ShippingRecordsPage::ShippingRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 416, gText_Records_NumberShipped)
{
    enum {
        SuffixTile = 56,
        NumberTile = 288,
        TextTile   = 384
    };

    shipped_count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), shipped_count_suffix.TileData(),
        BG_VRAM_TILES[SuffixTile], shipped_count_suffix.TileBytes());

    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ScrollState * state = scroll.Get();
    i32 y = 4;
    u32 text_index = 0;
    for (i32 i = 0; i < NUM_PRODUCTS; ++i) {
        // Keep the product ID live across the icon lookup and row insertion.
        i32 const product_id = i;
        if (!save_image->farm.shipping_bin.IsDisplayEnabled(product_id))
            continue;

        ScrollMenuSpriteRow sprite;
        sprite.y = y * 8;
        sprite.x = 8;
        u16 const icon = Product(i).GetIconId();
        IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
        sprite.tiles = group.tiles.GetData()->bytes;
        sprite.palette = group.palettes.GetData()->colors;
        sprites.PushBack(sprite);

        RecordsScreenTextRow row;
        row.y = y * 8;
        row.text = Product(product_id).GetName();
        u32 const buffer_index = text_index & 7;
        row.buffer_index = buffer_index;
        text_rows[text_index] = row;

        ScrollMenuTransferRow transfer;
        transfer.y = y * 8;
        transfer.source = text_buffers[buffer_index].TileData();
        u32 const tile = TextTile + buffer_index * RecordsScreenTextTileBuffer::TileCount;
        Fill2DGfxTilemapRect(&state->rows[y][4],
            tile, RecordsScreenTextTileBuffer::TileWidth, 2, 0, 32);
        transfer.destination = BG_VRAM_TILES[tile];
        transfer.size = text_buffers[buffer_index].TileBytes();
        transfers.PushBack(transfer);

        u32 shipped = 0;
        if (save_image->farm.shipping_bin.IsDisplayEnabled(product_id))
            shipped = save_image->farm.shipping_bin.GetAmountShipped(product_id);
#if defined(REGION_JP)
        DrawDecimalTo2x2Tilemap(shipped, &state->rows[y + 2][25], NumberTile, 0, 32);
#elif defined(REGION_US)
        DrawDecimalTo1x2Tilemap(shipped, &state->rows[y + 2][25], NumberTile, 0, 32);
#endif
        Fill2DGfxTilemapRect(&state->rows[y + 2][26],
            SuffixTile, shipped_count_suffix.TileWidth, 2, 0, 32);
        y += 4;
        ++text_index;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(y * 8));
}

u32 ShippingRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

FishingRecordsPage::FishingRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 417, gText_Records_Fishing)
{
    enum {
        NameTile           = 56,
        MaximumSizeTile    = NameTile + name_heading.TileCount,
        ResultsTile        = MaximumSizeTile + maximum_size_heading.TileCount,
        FishUnitTile       = ResultsTile + results_heading.TileCount,
        MeterUnitTile      = FishUnitTile + fish_unit.TileCount,
        CentimeterUnitTile = MeterUnitTile + meter_unit.TileCount,
        CountSuffixTile    = CentimeterUnitTile + centimeter_unit.TileCount,
        FishUnitColumn     = 26,
        NumberTile         = 288,
        FishNameTile       = 384,
        NameColumnWidth    = 17
    };

    name_heading.DrawLabel(gText_Records_Name);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), name_heading.TileData(),
        BG_VRAM_TILES[NameTile], name_heading.TileBytes());

    maximum_size_heading.DrawLabel(gText_Records_MaximumSize);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), maximum_size_heading.TileData(),
        BG_VRAM_TILES[MaximumSizeTile], maximum_size_heading.TileBytes());

    results_heading.DrawLabel(gText_Records_Results);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), results_heading.TileData(),
        BG_VRAM_TILES[ResultsTile], results_heading.TileBytes());

    fish_unit.DrawLabel(gText_Records_FishUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), fish_unit.TileData(),
        BG_VRAM_TILES[FishUnitTile], fish_unit.TileBytes());

    meter_unit.DrawLabel(gText_Records_MeterUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), meter_unit.TileData(),
        BG_VRAM_TILES[MeterUnitTile], meter_unit.TileBytes());

    centimeter_unit.DrawLabel(gText_Records_CentimeterUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), centimeter_unit.TileData(),
        BG_VRAM_TILES[CentimeterUnitTile], centimeter_unit.TileBytes());

    count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), count_suffix.TileData(),
        BG_VRAM_TILES[CountSuffixTile], count_suffix.TileBytes());

    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    i32 y = 4;
    u32 text_index = 0;
    for (i32 i = 0; i < FISHING_RECORD_COUNT; ++i) {
        ScrollState * state = scroll.Get();
        // Keep the record ID live across the sprite and text queue updates.
        i32 const fish = i;
        if (save_image->fishing_records.GetCatchCount(fish) == 0)
            continue;

        if (i >= FISHING_RECORD_JAPANESE_HUCHEN) {
            ScrollMenuSpriteRow sprite;
            sprite.y = y * 8;
            sprite.x = 16;
            u16 const icon = save_image->fishing_records.GetKingFishIconId(fish);
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            AppendReportRow(&sprites, sprite);
        } else {
            Fill2DGfxTilemapRect(&state->rows[y][2], NameTile, name_heading.TileWidth, 2, 0, 32);
        }

        RecordsScreenTextRow label;
        label.y = y * 8;
        FixedStr<20> const name(save_image->fishing_records.GetName(fish));
        // A separate pointer lets agbcp address the name directly in the padding loop.
        char const * text = name;
        for (u32 pad = 0; pad < NameColumnWidth - strlen(text); ++pad)
            label.text += gText_Records_Separator;
        label.text += name;
        u32 const buffer_index = text_index & 7;
        label.buffer_index = buffer_index;
        text_rows[text_index] = label;

        ScrollMenuTransferRow transfer;
        transfer.y = y * 8;
        transfer.source = text_buffers[buffer_index].TileData();
        u32 const tile = FishNameTile + buffer_index * RecordsScreenTextTileBuffer::TileCount;
        Fill2DGfxTilemapRect(&state->rows[y][11],
            tile, RecordsScreenTextTileBuffer::TileWidth, 2, 0, 32);
        transfer.destination = BG_VRAM_TILES[tile];
        transfer.size = text_buffers[buffer_index].TileBytes();
        AppendReportRow(&transfers, transfer);

        i32 const middle = y + 2;
        Fill2DGfxTilemapRect(&state->rows[middle][2],
            MaximumSizeTile, maximum_size_heading.TileWidth, 2, 0, 32);
        u32 length = save_image->fishing_records.GetMaximumSize(fish);
        if (length != 0) {
            i32 column = 24;
            u32 const centimeters = length % 100;
            if (centimeters != 0) {
#if defined(REGION_JP)
                DrawDecimalTo2x2Tilemap(centimeters, &state->rows[middle][column - 1], NumberTile, 0, 32);
#elif defined(REGION_US)
                DrawDecimalTo1x2Tilemap(centimeters, &state->rows[middle][column - 1], NumberTile, 0, 32);
#endif
                Fill2DGfxTilemapRect(&state->rows[middle][column],
                    CentimeterUnitTile, centimeter_unit.TileWidth, 2, 0, 32);
                column = 18;
            }
            u32 const meters = length / 100;
            if (meters != 0) {
#if defined(REGION_JP)
                DrawDecimalTo2x2Tilemap(meters, &state->rows[middle][column - 1], NumberTile, 0, 32);
#elif defined(REGION_US)
                DrawDecimalTo1x2Tilemap(meters, &state->rows[middle][column - 1], NumberTile, 0, 32);
#endif
                Fill2DGfxTilemapRect(&state->rows[middle][column],
                    MeterUnitTile, meter_unit.TileWidth, 2, 0, 32);
            }
        }

        i32 const bottom = y + 4;
        Fill2DGfxTilemapRect(&state->rows[bottom][2],
            ResultsTile, results_heading.TileWidth, 2, 0, 32);
        u32 const count = save_image->fishing_records.GetCatchCount(fish);
#if defined(REGION_JP)
        DrawDecimalTo2x2Tilemap(count, &state->rows[bottom][FishUnitColumn - 1], NumberTile, 0, 32);
#elif defined(REGION_US)
        DrawDecimalTo1x2Tilemap(count, &state->rows[bottom][FishUnitColumn - 1], NumberTile, 0, 32);
#endif
        if (i < FISHING_RECORD_ROCK_TROUT)
            Fill2DGfxTilemapRect(&state->rows[bottom][26],
                CountSuffixTile, count_suffix.TileWidth, 2, 0, 32);
        else
            Fill2DGfxTilemapRect(&state->rows[bottom][FishUnitColumn],
                FishUnitTile, fish_unit.TileWidth, 2, 0, 32);

        y += 7;
        ++text_index;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(y * 8));
}

u32 FishingRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

#if defined(REGION_JP)
#define DRAW_RECORD_NUMBER DrawDecimalTo2x2Tilemap
#elif defined(REGION_US)
#define DRAW_RECORD_NUMBER DrawDecimalTo1x2Tilemap
#endif

static inline void AddMoleIcon(RecordsScreenPage * page, i32 y, IndexedResourceGroupResult const & mole)
{
    AppendRecordsScreenSpriteRow(page, 16, y,
        mole.tiles.GetData()->bytes, mole.palettes.GetData()->colors);
}

static inline void WriteLabel(DmaTransferDescriptor & transfer, void const * src, void * dst, u32 size)
{
    transfer.SetCopy(src, dst, size);
}

static inline void AppendBestSprite(RecordsScreenPage * page, i32 y, u32 index)
{
    RecordsScreenTaskResourcePair const & pair = gRecordsScreenMinigameTaskResources[index];
    AppendRecordsScreenSpriteRow(page, 16, y, pair.tiles, pair.palette);
}

// Reuse one descriptor. Stage the queue pointer after the size calculation
// to preserve the order of the DMA arguments.
#define QUEUE_RECORD_LABEL(label, tile) \
    { \
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&this->menu->state); \
        u32 const size = (label).TileBytes(); \
        HardwareDmaQueue * target = queue; \
        WriteLabel(transfer, (label).TileData(), BG_VRAM_TILES[tile], size); \
        InsertDmaDescriptor(target, transfer); \
    }

OtherRecordsPage::OtherRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 120, gText_Records_Other)
{
    enum {
        CountSuffixTile        = 56,
        MeterUnitTile          = CountSuffixTile + count_suffix.TileCount,
        CentimeterUnitTile     = MeterUnitTile + meter_unit.TileCount,
        SecondsUnitTile        = CentimeterUnitTile + centimeter_unit.TileCount,
        GoldUnitTile           = SecondsUnitTile + seconds_unit.TileCount,
        ChickenTile            = GoldUnitTile + gold_unit.TileCount,
        CowTile                = ChickenTile + chicken_label.TileCount,
        SheepTile              = CowTile + cow_label.TileCount,
        YearUnitTile           = SheepTile + sheep_label.TileCount,
        MonthUnitTile          = YearUnitTile + year_unit.TileCount,
        DayUnitTile            = MonthUnitTile + month_unit.TileCount,
#if defined(REGION_JP)
        BelowGroundTile        = DayUnitTile + day_unit.TileCount,
        FloorUnitTile          = BelowGroundTile + below_ground_label.TileCount,
        MoleCountSuffixTile    = FloorUnitTile + floor_unit.TileCount,
#elif defined(REGION_US)
        MineDepthPaddingTile   = DayUnitTile + day_unit.TileCount,
        BelowGroundTile        = MineDepthPaddingTile + mine_depth_padding.TileCount,
        MoleCountSuffixTile    = BelowGroundTile + below_ground_label.TileCount,
#endif
        NumberTile             = 288,
        MiniGameTile           = 384,
        HarvestTile            = MiniGameTile + mini_game_heading.TileCount + 24,
        AnimalCareTile         = HarvestTile + harvest_label.TileCount,
        WateringTile           = AnimalCareTile + animal_care_label.TileCount,
        FrisbeeTile            = WateringTile + watering_label.TileCount,
#if defined(REGION_JP)
        IncomeExpensesTile     = FrisbeeTile + frisbee_label.TileCount + 20,
#elif defined(REGION_US)
        IncomeExpensesTile     = FrisbeeTile + frisbee_label.TileCount,
#endif
        HighestAmountTile      = IncomeExpensesTile + income_expenses_heading.TileCount,
        IncomeTile             = HighestAmountTile + highest_amount_label.TileCount,
        ExpenseTile            = IncomeTile + income_label.TileCount,
        LongestLivedAnimalTile = ExpenseTile + expense_label.TileCount,
        MineDepthTile          = LongestLivedAnimalTile + longest_lived_animal_heading.TileCount,
        MolesTile              = MineDepthTile + mine_depth_heading.TileCount,
        ChickenNameTile        = MolesTile + moles_heading.TileCount,
        CowNameTile            = ChickenNameTile + chicken_name.TileCount,
        SheepNameTile          = CowNameTile + cow_name.TileCount,
#if defined(REGION_JP)
        ChickenNameColumn      = 8,
        CowNameColumn          = 8,
        SheepNameColumn        = 8,
#elif defined(REGION_US)
        ChickenNameColumn      = 4 + chicken_label.TileWidth,
        CowNameColumn          = 4 + cow_label.TileWidth,
        SheepNameColumn        = 4 + sheep_label.TileWidth,
#endif
        DailyLabelColumn       = 4 + day_unit.TileWidth,
        DailyAmountColumn      = DailyLabelColumn + expense_label.TileWidth,
        SeasonalLabelColumn    = 4 + month_unit.TileWidth,
        SeasonalAmountColumn   = SeasonalLabelColumn + expense_label.TileWidth,
        MoleIcon               = 0x8A7
    };

    ScrollState * state = scroll.Get();
    i32 row = 4;
    DmaTransferDescriptor transfer;

    mini_game_heading.DrawLabel(gText_Records_MiniGameRecords);
    QUEUE_RECORD_LABEL(mini_game_heading, MiniGameTile);

    harvest_label.DrawLabel(gText_Records_Harvest);
    QUEUE_RECORD_LABEL(harvest_label, HarvestTile);

    animal_care_label.DrawLabel(gText_Records_AnimalHusbandry);
    QUEUE_RECORD_LABEL(animal_care_label, AnimalCareTile);

    watering_label.DrawLabel(gText_Records_Watering);
    QUEUE_RECORD_LABEL(watering_label, WateringTile);

    frisbee_label.DrawLabel(gText_Records_Frisbee);
    QUEUE_RECORD_LABEL(frisbee_label, FrisbeeTile);

#if defined(REGION_JP)
    count_suffix.DrawLabel(gText_Records_Points);
#elif defined(REGION_US)
    count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
#endif
    QUEUE_RECORD_LABEL(count_suffix, CountSuffixTile);

    meter_unit.DrawLabel(gText_Records_MeterUnit);
    QUEUE_RECORD_LABEL(meter_unit, MeterUnitTile);

    centimeter_unit.DrawLabel(gText_Records_CentimeterUnit);
    QUEUE_RECORD_LABEL(centimeter_unit, CentimeterUnitTile);

    seconds_unit.DrawLabel(gText_Records_SecondsUnit);
    QUEUE_RECORD_LABEL(seconds_unit, SecondsUnitTile);

    IndexedResourceArchive actors(&gActorIndexedResourceArchive);
    IndexedResourceArchive common(&gCommonIndexedResourceArchive);

    Fill2DGfxTilemapRect(&state->rows[row][2], MiniGameTile, mini_game_heading.TileWidth, 2, 0, 32);
    row += 2;

    AppendBestSprite(this, row * 8, GetBestMinigameSprite(HarvestSprite::TASK_HARVEST));
    Fill2DGfxTilemapRect(&state->rows[row][4], HarvestTile, harvest_label.TileWidth, 2, 0, 32);
    DRAW_RECORD_NUMBER(save_image->GetHarvestingMinigameRecord(),
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], CountSuffixTile, count_suffix.TileWidth, 2, 0, 32);
    row += 2;

    AppendBestSprite(this, row * 8, GetBestMinigameSprite(HarvestSprite::TASK_ANIMALS));
    Fill2DGfxTilemapRect(&state->rows[row][4], AnimalCareTile, animal_care_label.TileWidth, 2, 0, 32);
    DRAW_RECORD_NUMBER(save_image->GetAnimalCareMinigameRecord(),
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], CountSuffixTile, count_suffix.TileWidth, 2, 0, 32);
    row += 2;

    AppendBestSprite(this, row * 8, GetBestMinigameSprite(HarvestSprite::TASK_WATER));
    Fill2DGfxTilemapRect(&state->rows[row][4], WateringTile, watering_label.TileWidth, 2, 0, 32);
    DRAW_RECORD_NUMBER(save_image->GetWateringMinigameRecord(),
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], CountSuffixTile, count_suffix.TileWidth, 2, 0, 32);
    row += 2;

    AppendRecordsScreenSpriteRow(this, 16, row * 8,
        gAnimalFestivalIcon09Tiles, gAnimalFestivalIcon09Palette);
    Fill2DGfxTilemapRect(&state->rows[row][4], FrisbeeTile, frisbee_label.TileWidth, 2, 0, 32);
    // The page draws the full distance first, then overlays the split units.
    u32 distance = save_image->dog.frisbee_record * 10;
    Fill2DGfxTilemapRect(&state->rows[row][25],
        CentimeterUnitTile, centimeter_unit.TileWidth, 2, 0, 32);
    DRAW_RECORD_NUMBER(distance, &state->rows[row][24], NumberTile, 0, 32);
    i32 column = 25;
    u32 const centimeters = distance % 100;
    if (centimeters != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][25],
            CentimeterUnitTile, centimeter_unit.TileWidth, 2, 0, 32);
        DRAW_RECORD_NUMBER(centimeters, &state->rows[row][24], NumberTile, 0, 32);
        column = 19;
    }
    u32 const meters = distance / 100;
    if (meters != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][column], MeterUnitTile, meter_unit.TileWidth, 2, 0, 32);
        DRAW_RECORD_NUMBER(meters, &state->rows[row][column - 1], NumberTile, 0, 32);
    }
    row += 3;

    income_expenses_heading.DrawLabel(gText_Records_IncomeExpenses);
    QUEUE_RECORD_LABEL(income_expenses_heading, IncomeExpensesTile);

    highest_amount_label.DrawLabel(gText_Records_HighestAmount);
    QUEUE_RECORD_LABEL(highest_amount_label, HighestAmountTile);

    income_label.DrawLabel(gText_Records_Earned);
    QUEUE_RECORD_LABEL(income_label, IncomeTile);

    expense_label.DrawLabel(gText_Records_Used);
    QUEUE_RECORD_LABEL(expense_label, ExpenseTile);

    gold_unit.DrawLabel(gText_Records_GoldUnit);
    QUEUE_RECORD_LABEL(gold_unit, GoldUnitTile);

    Fill2DGfxTilemapRect(&state->rows[row][2],
        IncomeExpensesTile, income_expenses_heading.TileWidth, 2, 0, 32);
    row += 2;

    DRAW_RECORD_NUMBER(1, &state->rows[row][3], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], DayUnitTile, day_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DailyLabelColumn],
        IncomeTile, income_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DailyAmountColumn],
        HighestAmountTile, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    // Bind the four record amounts by reference to preserve the label buffer spill order.
    u32 const & daily_income = GetMoneyAccountMaximumDailyIncome(&save_image->money_account);
    DRAW_RECORD_NUMBER(daily_income,
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GoldUnitTile, gold_unit.TileWidth, 2, 0, 32);
    row += 2;

    DRAW_RECORD_NUMBER(1, &state->rows[row][3], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], DayUnitTile, day_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DailyLabelColumn],
        ExpenseTile, expense_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DailyAmountColumn],
        HighestAmountTile, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    u32 const & daily_expense = GetMoneyAccountMaximumDailyExpense(&save_image->money_account);
    DRAW_RECORD_NUMBER(daily_expense,
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GoldUnitTile, gold_unit.TileWidth, 2, 0, 32);
    row += 2;

    DRAW_RECORD_NUMBER(1, &state->rows[row][3], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], MonthUnitTile, month_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SeasonalLabelColumn],
        IncomeTile, income_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SeasonalAmountColumn],
        HighestAmountTile, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    u32 const & seasonal_income = GetMoneyAccountMaximumSeasonalIncome(&save_image->money_account);
    DRAW_RECORD_NUMBER(seasonal_income,
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GoldUnitTile, gold_unit.TileWidth, 2, 0, 32);
    row += 2;

    DRAW_RECORD_NUMBER(1, &state->rows[row][3], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], MonthUnitTile, month_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SeasonalLabelColumn],
        ExpenseTile, expense_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SeasonalAmountColumn],
        HighestAmountTile, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    u32 const & seasonal_expense = GetMoneyAccountMaximumSeasonalExpense(&save_image->money_account);
    DRAW_RECORD_NUMBER(seasonal_expense,
        &state->rows[row][25], NumberTile, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GoldUnitTile, gold_unit.TileWidth, 2, 0, 32);
    row += 3;

    longest_lived_animal_heading.DrawLabel(gText_Records_LongestLivingAnimal);
    QUEUE_RECORD_LABEL(longest_lived_animal_heading, LongestLivedAnimalTile);

    chicken_label.DrawLabel(gText_Records_Chicken);
    QUEUE_RECORD_LABEL(chicken_label, ChickenTile);

    cow_label.DrawLabel(gText_Records_Cow);
    QUEUE_RECORD_LABEL(cow_label, CowTile);

    sheep_label.DrawLabel(gText_Records_Sheep);
    QUEUE_RECORD_LABEL(sheep_label, SheepTile);

    year_unit.DrawLabel(gText_Records_YearsUnit);
    QUEUE_RECORD_LABEL(year_unit, YearUnitTile);

    month_unit.DrawLabel(gText_Records_MonthsUnit);
    QUEUE_RECORD_LABEL(month_unit, MonthUnitTile);

    day_unit.DrawLabel(gText_Records_DaysUnit);
    QUEUE_RECORD_LABEL(day_unit, DayUnitTile);

    if (save_image->farm.coop.GetLongestLivedChickenAge() != 0
        || save_image->farm.barn.GetLongestLivedCowAge() != 0
        || save_image->farm.barn.GetLongestLivedSheepAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][2],
            LongestLivedAnimalTile, longest_lived_animal_heading.TileWidth, 2, 0, 32);
        row += 2;
    }

    if (save_image->farm.coop.GetLongestLivedChickenAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], ChickenTile, chicken_label.TileWidth, 2, 0, 32);
        AppendRecordsScreenSpriteRow(this, 16, row * 8,
            gAdultChickenIconTiles, gAdultChickenIconPalette);
        chicken_name.Clear();
        chicken_name.DrawString(0, 0, save_image->farm.coop.GetLongestLivedChickenName());
        QUEUE_RECORD_LABEL(chicken_name, ChickenNameTile);

        Fill2DGfxTilemapRect(&state->rows[row][ChickenNameColumn],
            ChickenNameTile, chicken_name.TileWidth, 2, 0, 32);
        row += 2;
        DrawAnimalLifetime(save_image->farm.coop.GetLongestLivedChickenAge(), row);
        row += 2;
    }

    if (save_image->farm.barn.GetLongestLivedCowAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], CowTile, cow_label.TileWidth, 2, 0, 32);
        AppendRecordsScreenSpriteRow(this, 16, row * 8, gAdultCowIconTiles, gAdultCowIconPalette);
        cow_name.Clear();
        cow_name.DrawString(0, 0, save_image->farm.barn.GetLongestLivedCowName());
        QUEUE_RECORD_LABEL(cow_name, CowNameTile);

        Fill2DGfxTilemapRect(&state->rows[row][CowNameColumn],
            CowNameTile, cow_name.TileWidth, 2, 0, 32);
        row += 2;
        DrawAnimalLifetime(save_image->farm.barn.GetLongestLivedCowAge(), row);
        row += 2;
    }

    if (save_image->farm.barn.GetLongestLivedSheepAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], SheepTile, sheep_label.TileWidth, 2, 0, 32);
        AppendRecordsScreenSpriteRow(this, 16, row * 8, gAdultSheepIconTiles, gAdultSheepIconPalette);
        sheep_name.Clear();
        sheep_name.DrawString(0, 0, save_image->farm.barn.GetLongestLivedSheepName());
        QUEUE_RECORD_LABEL(sheep_name, SheepNameTile);

        Fill2DGfxTilemapRect(&state->rows[row][SheepNameColumn],
            SheepNameTile, sheep_name.TileWidth, 2, 0, 32);
        row += 2;
        DrawAnimalLifetime(save_image->farm.barn.GetLongestLivedSheepAge(), row);
        row += 3;
    }

    mine_depth_heading.DrawLabel(gText_Records_MineDepth);
    QUEUE_RECORD_LABEL(mine_depth_heading, MineDepthTile);

#if defined(REGION_JP)
    below_ground_label.DrawLabel(gText_Records_BelowGround);
    QUEUE_RECORD_LABEL(below_ground_label, BelowGroundTile);

    floor_unit.DrawLabel(gText_Records_FloorUnit);
    QUEUE_RECORD_LABEL(floor_unit, FloorUnitTile);
#elif defined(REGION_US)
    mine_depth_padding.DrawLabel(gText_Records_BelowGround);
    QUEUE_RECORD_LABEL(mine_depth_padding, MineDepthPaddingTile);

    below_ground_label.DrawLabel(gText_Records_FloorUnit);
    QUEUE_RECORD_LABEL(below_ground_label, BelowGroundTile);
#endif
    if (GetDeepestMineFloor(save_image->farmer) != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][2],
            MineDepthTile, mine_depth_heading.TileWidth, 2, 0, 32);
        row += 2;
#if defined(REGION_JP)
        Fill2DGfxTilemapRect(&state->rows[row][16],
            BelowGroundTile, below_ground_label.TileWidth, 2, 0, 32);
        DRAW_RECORD_NUMBER(GetDeepestMineFloor(save_image->farmer),
            &state->rows[row][25], NumberTile, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[row][26], FloorUnitTile, floor_unit.TileWidth, 2, 0, 32);
#elif defined(REGION_US)
        DRAW_RECORD_NUMBER(GetDeepestMineFloor(save_image->farmer),
            &state->rows[row][4], NumberTile, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[row][5],
            BelowGroundTile, below_ground_label.TileWidth, 2, 0, 32);
#endif
        row += 3;
    }

    moles_heading.DrawLabel(gText_Records_MolesWhacked);
    QUEUE_RECORD_LABEL(moles_heading, MolesTile);

#if defined(REGION_JP)
    mole_count_suffix.DrawLabel(gText_Records_FishUnit);
    QUEUE_RECORD_LABEL(mole_count_suffix, MoleCountSuffixTile);
#elif defined(REGION_US)
    mole_count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
    QUEUE_RECORD_LABEL(mole_count_suffix, MoleCountSuffixTile);
#endif

    if (func_0800E988(save_image->farmer) != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], MolesTile, moles_heading.TileWidth, 2, 0, 32);
        AddMoleIcon(this, row * 8, ResolveIndexedResourceGroup(&actors, MoleIcon));
        row += 2;
        DRAW_RECORD_NUMBER(func_0800E988(save_image->farmer), &state->rows[row][25], NumberTile, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[row][26],
            MoleCountSuffixTile, mole_count_suffix.TileWidth, 2, 0, 32);
        row += 3;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(row * 8));
}

#undef QUEUE_RECORD_LABEL
#undef DRAW_RECORD_NUMBER

#if defined(REGION_JP)
void OtherRecordsPage::DrawAnimalLifetime(u32 days, u32 row)
{
    u32 column = 26;
    ScrollState & state = *scroll;
    if (days != 0) {
        u32 days_part = days % 30;
        if (days_part != 0) {
            Fill2DGfxTilemapRect(&state.rows[row][26], 104, 2, 2, 0, 32);
            DrawDecimalTo2x2Tilemap(days_part, &state.rows[row][25], 0x120, 0, 32);
            column = 22;
        }
        u32 seasons = (days / 30) & 3;
        if (seasons != 0) {
            column -= 4;
            Fill2DGfxTilemapRect(&state.rows[row][column], 96, 4, 2, 0, 32);
            DrawDecimalTo2x2Tilemap(seasons, &state.rows[row][column - 1], 0x120, 0, 32);
            column -= 2;
        }
        u32 years = days / 120;
        if (years != 0) {
            column -= 2;
            Fill2DGfxTilemapRect(&state.rows[row][column], 92, 2, 2, 0, 32);
            DrawDecimalTo2x2Tilemap(years, &state.rows[row][column - 1], 0x120, 0, 32);
        }
    }
}
#elif defined(REGION_US)
void OtherRecordsPage::DrawAnimalLifetime(u32 days, u32 row)
{
    u32 column = 26;
    ScrollState & state = *scroll;
    if (days != 0) {
        u32 days_part = days % 30;
        if (days_part != 0) {
            Fill2DGfxTilemapRect(&state.rows[row][26], 136, 2, 2, 0, 32);
            DrawDecimalTo1x2Tilemap(days_part, &state.rows[row][25], 0x120, 0, 32);
            column = 22;
        }
        u32 seasons = (days / 30) & 3;
        if (seasons != 0) {
            column -= 4;
            Fill2DGfxTilemapRect(&state.rows[row][column], 132, 2, 2, 0, 32);
            DrawDecimalTo1x2Tilemap(seasons, &state.rows[row][column - 1], 0x120, 0, 32);
            column -= 6;
        }
        // The retail overseas year field reuses the preceding season seasons.
        u32 years = days / 120;
        if (years != 0) {
            column -= 6;
            Fill2DGfxTilemapRect(&state.rows[row][column], 120, 6, 2, 0, 32);
            DrawDecimalTo1x2Tilemap(seasons, &state.rows[row][column - 1], 0x120, 0, 32);
        }
    }
}
#endif

u32 OtherRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

EC void AppendRecordsScreenSpriteRow(RecordsScreenPage * page, i32 x, i32 y,
    u8 const * tiles, u16 const * palette)
{
    ScrollMenuSpriteRow row;
    row.x = x;
    row.y = y;
    row.tiles = tiles;
    row.palette = palette;
    page->sprites.PushBack(row);
}

u32 RecordsScreenPage::GetBestMinigameSprite(HarvestSprite::Task task) const
{
    u32 experience = 0;
    u32 best = 0;
    for (i32 i = 0; i < 7; ++i) {
        HarvestSprite const * sprite = save_image->npcs.GetHarvestSpriteByIndex(i);
        if (sprite != nullptr) {
            u32 current = sprite->GetMinigameExp(task);
            if (experience < current) {
                best = i;
                experience = current;
            }
        }
    }
    return best;
}

void RecordsScreenCore::SelectPage(u32 page)
{
    ScrollMenuPageOwner selected;

    switch (static_cast<i32>(page))
    {
    case PAGE_FARM_DEGREE:
        selected = new FarmDegreeRecordsPage(this, this->save);
        break;

    case PAGE_SHIPPING:
        selected = new ShippingRecordsPage(this, this->save);
        break;

    case PAGE_FISHING:
        selected = new FishingRecordsPage(this, this->save);
        break;

    case PAGE_OTHER:
        selected = new OtherRecordsPage(this, this->save);
        break;
    }

    SetScrollMenuPage(this, selected);
}


void RecordsScreenCore::ChangePage(i32 direction)
{
    pages[selected_page].scroll_position = GetScrollMenuPosition(this);
    ClearScrollMenuPage(this);
    switch (direction) {
    case 0:
        ++selected_page;
        if (selected_page == pages.count)
            selected_page = 0;
        break;
    case 1:
    {
        u32 previous = selected_page;
        if (previous == 0)
            previous = pages.count;
        selected_page = previous - 1;
        break;
    }
    }
    SelectPage(pages[selected_page].page);
    SetScrollMenuPosition(this, pages[selected_page].scroll_position);
}

RecordsScreenScene::RecordsScreenScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new RecordsScreenCore(image)), continuation(next)
{
}

RecordsScreenScene::~RecordsScreenScene()
{
}

SceneTransitionOwner RecordsScreenScene::Run()
{
    RunScrollMenu(core.Get());
    return continuation;
}

extern "C" void AppendRecordsScreenGroupSpriteRow(RecordsScreenPage * page, i32 x, i32 y, IndexedResourceGroupResult const * group)
{
    IndexedResourceTileUnit const * tiles = group->tiles.GetData();
    IndexedResourcePaletteBank const * palette = group->palettes.GetData();
    AppendRecordsScreenSpriteRow(page, x, y,
        tiles ? tiles->bytes : nullptr, palette ? palette->colors : nullptr);
}

extern "C" void AppendRecordsScreenMinigameSpriteRow(RecordsScreenPage * page, i32 x, i32 y, u32 index, u32 extra)
{
    RecordsScreenTaskResourcePair const * pair =
        &gRecordsScreenMinigameTaskResources[index];
    AppendRecordsScreenSpriteRow(page, x, y, pair->tiles, pair->palette);
}


#include FOMT_TEXT_INCLUDE(records_screen.cc)

// Records-screen callers select entries from this two-word resource table.
// Every row points to a raw 16x16 4bpp icon and its immediately associated
// sixteen-colour BGR555 palette.  The physical resource order remains in ROM
// order; this table is the runtime presentation order.
RecordsScreenTaskResourcePair const gRecordsScreenMinigameTaskResources[] = {
    { gRecordsMinigameTask00Tiles, gRecordsMinigameTask00Palette },
    { gRecordsMinigameTask02Tiles, gRecordsMinigameTask02Palette },
    { gRecordsMinigameTask03Tiles, gRecordsMinigameTask03Palette },
    { gRecordsMinigameTask04Tiles, gRecordsMinigameTask04Palette },
    { gRecordsMinigameTask05Tiles, gRecordsMinigameTask05Palette },
    { gRecordsMinigameTask06Tiles, gRecordsMinigameTask06Palette },
    { gRecordsMinigameTask01Tiles, gRecordsMinigameTask01Palette },
};
