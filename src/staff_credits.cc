#include "constants/songs.h"
#include "prelude.h"
#include "staff_credits.hh"
#include <new>
#include "ui_text_commands.hh"
#include "hardware_dma_queue.hh"
#include "hardware_blend_owner.hh"

// This is intentionally not ordinary C++: fomt-text lowers the selected
// regional credit rows into aligned text fields and their shared-pointer row
// table before agbcp compiles this owner.
FOMT_STAFF_CREDITS();


StaffCreditsCore::StaffCreditsCore()
    : HardwareContext(HardwareInputRepeatParameters(30, 1)),
      music_player_0(0), music_player_1(1)
{
    text_buffer.Clear();
#if defined(REGION_JP)
    picture_scroll_y = static_cast<u16>(-112);
#elif defined(REGION_US)
    picture_scroll_y = 256;
#endif
    text_scroll_y = 0;
    previous_text_row_y = 0;
    text_row_index = 0;
    phase_counter = 0;
    picture_scroll_q16 = 0;
    has_more_credit_rows = true;
    phase = 0;
    lines = gStaffCreditsLines;
}

extern "C" void LoadStaffCreditsBackground(StaffCreditsCore *);
extern "C" void ClearStaffCreditsText(StaffCreditsCore *);
extern "C" void DrawStaffCreditsText(StaffCreditsCore *);

SceneTransitionOwner StaffCreditsCore::Run()
{
    EnableHardwareForcedBlank(this);
    WriteHardwareDisplayRegister(*GetHardwareDisplayState(&this->state),
        REG_BASE + REG_OFFSET_BLDCNT, BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(
        GetHardwareDisplayState(&this->state)));
    LoadStaffCreditsBackground(this);
    ClearStaffCreditsText(this);
    music_player_0.Start(AUDIO_BGM_CREDITS);
    {
        HardwareBlendObject & fade = *blend.object;
        i16 step = 0x889;
        fade.blend.Begin(step, 1, 0);
    }
    GetHardwareCommandList(&this->state)->Append(blend.object);
    i32 finished = 0;
    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        switch (phase) {
        case 0:
            text_scroll_y = 0;
            previous_text_row_y = 0;
            phase_counter = text_scroll_y * 0x10000;
            phase = 1;
            break;
        case 1:
            if (!blend.IsQueued())
                phase = 2;
            break;
        case 2:
            previous_text_row_y = text_scroll_y & 0xFFF0;
            phase_counter += 0x8000;
            text_scroll_y = phase_counter >> 16;
            if (previous_text_row_y != (text_scroll_y & 0xFFF0))
                DrawStaffCreditsText(this);
#if defined(REGION_JP)
            if (text_row_index > 148) {
#elif defined(REGION_US)
            if (text_row_index > 138) {
#endif
                picture_scroll_q16 = static_cast<u32>(picture_scroll_y) << 16;
                phase = 3;
            }
            break;
        case 3:
            previous_text_row_y = text_scroll_y & 0xFFF0;
            phase_counter += 0x8000;
            text_scroll_y = phase_counter >> 16;
            if (previous_text_row_y != (text_scroll_y & 0xFFF0))
                DrawStaffCreditsText(this);
            picture_scroll_q16 += 0x8000;
            picture_scroll_y = picture_scroll_q16 >> 16;
#if defined(REGION_JP)
            if (picture_scroll_y == 0) {
#elif defined(REGION_US)
            if (picture_scroll_y == 512) {
#endif
                phase_counter = 300;
                phase = 4;
            }
            break;
        case 4:
            if (--phase_counter < 0)
                phase = 5;
            break;
        case 5:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = 0x889;
                fade.blend.End(step, 1, 0);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            phase = 6;
            break;
        case 6:
            if (!blend.IsQueued())
                finished = 1;
            break;
        }
        WriteHardwareDisplayRegister(
            GetHardwareDisplayState(&this->state)->registers.background_scroll[1][1],
            text_scroll_y);
        WriteHardwareDisplayRegister(
            GetHardwareDisplayState(&this->state)->registers.background_scroll[2][1],
            picture_scroll_y);
    } while (finished != 1);
    return SceneTransitionOwner();
}

enum { CREDITS_TEXT_FIRST_TILE = 96 };

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global LoadStaffCreditsBackground\n"
    "    .type LoadStaffCreditsBackground, %function\n"
    "    .thumb_func\n"
    "LoadStaffCreditsBackground:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sb\n"
    "    mov r6, r8\n"
    "    push {r6, r7}\n"
    "    ldr r4, .LLoadStaffCreditsBackgroundWord0\n"
    "    add sp, r4\n"
    "    adds r5, r0, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    movs r4, #0\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x14]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x16]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x18]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x1a]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x1c]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x1e]\n"
    "    ldr r1, .LLoadStaffCreditsBackgroundWord1\n"
    "    movs r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl FillHardwareDma3\n"
    "    ldr r1, .LLoadStaffCreditsBackgroundWord2\n"
    "    movs r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl FillHardwareDma3\n"
    "    movs r6, #1\n"
    "    rsbs r6, r6, #0\n"
    "    ldr r0, .LLoadStaffCreditsBackgroundWord3\n"
    "    mov sb, r0\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #4\n"
    "    mov r8, r1\n"
    "    adds r0, r6, #0\n"
    "    mov r1, sb\n"
    "    mov r2, r8\n"
    "    bl FillHardwareDma3\n"
    "    ldr r1, .LLoadStaffCreditsBackgroundWord4\n"
    "    adds r0, r6, #0\n"
    "    mov r2, r8\n"
    "    bl FillHardwareDma3\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
#if defined(REGION_JP)
    "    movs r3, #0xc8\n"
    "    lsls r3, r3, #3\n"
#elif defined(REGION_US)
    "    movs r3, #0x90\n"
    "    lsls r3, r3, #2\n"
#endif
    "    adds r1, r3, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r7, .LLoadStaffCreditsBackgroundWord5\n"
    "    adds r1, r7, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #0xc]\n"
    "    adds r0, r5, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r3, .LLoadStaffCreditsBackgroundWord6\n"
    "    adds r1, r3, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #0xa]\n"
    "    ldr r0, .LLoadStaffCreditsBackgroundWord7\n"
    "    ldr r1, .LLoadStaffCreditsBackgroundWord8\n"
    "    bl Unpack\n"
    "    ldr r0, .LLoadStaffCreditsBackgroundWord9\n"
    "    movs r4, #0xa0\n"
    "    lsls r4, r4, #0x13\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r0, .LLoadStaffCreditsBackgroundWord10\n"
    "    mov r1, sb\n"
    "    bl Unpack\n"
    "    ldr r7, .LLoadStaffCreditsBackgroundWord11\n"
    "    adds r0, r7, #0\n"
    "    strh r0, [r4]\n"
    "    ldr r1, .LLoadStaffCreditsBackgroundWord12\n"
    "    ldr r2, .LLoadStaffCreditsBackgroundWord13\n"
    "    adds r0, r2, #0\n"
    "    strh r0, [r1]\n"
    "    adds r1, #2\n"
    "    ldr r3, .LLoadStaffCreditsBackgroundWord14\n"
    "    adds r0, r3, #0\n"
    "    strh r0, [r1]\n"
    "    add r4, sp, #4\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r4, #0\n"
    "    mov r2, r8\n"
    "    bl FillHardwareDma3\n"
    "    ldr r6, .LLoadStaffCreditsBackgroundWord15\n"
    "    movs r2, #0\n"
    "    mov sb, r4\n"
    "    movs r7, #6\n"
    "    add r7, sp\n"
    "    mov r8, r7\n"
    ".LLoadStaffCreditsBackground_266:\n"
    "    movs r5, #0\n"
    "    lsls r1, r2, #7\n"
    "    lsls r0, r2, #1\n"
    "    adds r4, r6, #0\n"
    "    adds r4, #0x38\n"
    "    adds r2, #1\n"
    "    mov ip, r2\n"
    "    adds r0, #1\n"
    "    lsls r0, r0, #6\n"
    "    adds r3, r6, #0\n"
    "    adds r3, #0x1c\n"
    "    mov r7, r8\n"
    "    adds r2, r0, r7\n"
    "    add r1, r8\n"
    ".LLoadStaffCreditsBackground_294:\n"
    "    adds r0, r6, r5\n"
    "    strh r0, [r1]\n"
    "    strh r3, [r2]\n"
    "    adds r3, #1\n"
    "    adds r2, #2\n"
    "    adds r1, #2\n"
    "    adds r5, #1\n"
    "    cmp r5, #0x1b\n"
    "    ble .LLoadStaffCreditsBackground_294\n"
    "    lsls r0, r4, #0x10\n"
    "    lsrs r6, r0, #0x10\n"
    "    mov r2, ip\n"
    "    cmp r2, #0xf\n"
    "    ble .LLoadStaffCreditsBackground_266\n"
    "    ldr r1, .LLoadStaffCreditsBackgroundWord4\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #4\n"
    "    mov r0, sb\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r3, .LLoadStaffCreditsBackgroundWord16\n"
    "    add sp, r3\n"
    "    pop {r3, r4}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    movs r0, r0\n"
    ".LLoadStaffCreditsBackgroundWord0:\n"
    "    .word 0xfffff7fc\n"
    ".LLoadStaffCreditsBackgroundWord1:\n"
    "    .word 0x6007fe0\n"
    ".LLoadStaffCreditsBackgroundWord2:\n"
    "    .word 0x600ffe0\n"
    ".LLoadStaffCreditsBackgroundWord3:\n"
#if defined(REGION_JP)
    "    .word 0x600e800\n"
#elif defined(REGION_US)
    "    .word 0x600c800\n"
#endif
    ".LLoadStaffCreditsBackgroundWord4:\n"
    "    .word 0x600f000\n"
    ".LLoadStaffCreditsBackgroundWord5:\n"
#if defined(REGION_JP)
    "    .word 0x1d4a\n"
#elif defined(REGION_US)
    "    .word 0x994a\n"
#endif
    ".LLoadStaffCreditsBackgroundWord6:\n"
    "    .word 0x1e42\n"
    ".LLoadStaffCreditsBackgroundWord7:\n"
    "    .word gSharedSceneBackgroundTiles\n"
    ".LLoadStaffCreditsBackgroundWord8:\n"
    "    .word 0x6008000\n"
    ".LLoadStaffCreditsBackgroundWord9:\n"
    "    .word gSharedSceneBackgroundPalette\n"
    ".LLoadStaffCreditsBackgroundWord10:\n"
#if defined(REGION_JP)
    "    .word gSharedSceneBackgroundLayer1Tilemap\n"
#elif defined(REGION_US)
    "    .word gSharedSceneBackgroundLayer0Tilemap\n"
#endif
    ".LLoadStaffCreditsBackgroundWord11:\n"
    "    .word 0x7fff\n"
    ".LLoadStaffCreditsBackgroundWord12:\n"
    "    .word 0x5000042\n"
    ".LLoadStaffCreditsBackgroundWord13:\n"
    "    .word 0x1084\n"
    ".LLoadStaffCreditsBackgroundWord14:\n"
    "    .word 0x6f7b\n"
    ".LLoadStaffCreditsBackgroundWord15:\n"
    "    .word 0x2060\n"
    ".LLoadStaffCreditsBackgroundWord16:\n"
    "    .word 0x804\n"
    "    .size LoadStaffCreditsBackground, . - LoadStaffCreditsBackground\n"
);

extern "C" void ClearStaffCreditsText(StaffCreditsCore * core)
{
    typedef UiTextTileBuffer<28> TextBuffer;
    typedef u32 TextTileRow[TextBuffer::TileCount * (TILE_SIZE_4BPP / sizeof(u32))];
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[0][96 * TILE_SIZE_4BPP],
        2 * sizeof(TextTileRow));
    for (i32 row = 0; row < 9; ++row) {
        core->text_buffer.Clear();
        CopyHardwareDma3(core->text_buffer.TileData(),
            BG_VRAM_TILES[208 + row * TextBuffer::TileCount], sizeof(TextTileRow));
    }
}

extern "C" void DrawStaffCreditsText(StaffCreditsCore * core)
{
    u32 tile_row = (core->text_row_index + 11) & 15;
    char centered[33];
    core->text_buffer.Clear();
    if (core->has_more_credit_rows) {
        if (core->lines[core->text_row_index]) {
            for (i32 i = 0; i < 31; ++i)
                centered[i] = ' ';
            centered[32] = 0;
            i32 length = 0;
            while (core->lines[core->text_row_index][length])
                ++length;
            if (length > 0) {
                i32 start = (28 - length) >> 1;
                for (i32 i = 0; i < length; ++i)
                    centered[start + i] = core->lines[core->text_row_index][i];
            }
            core->text_buffer.DrawStringExt(0, 0, centered, 0, 1);
        } else {
            core->has_more_credit_rows = false;
        }
    }
    ++core->text_row_index;
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
        core->text_buffer.TileData(),
        BG_VRAM_TILES[CREDITS_TEXT_FIRST_TILE
            + tile_row * (sizeof(core->text_buffer.tiles) / TILE_SIZE_4BPP)],
        sizeof(core->text_buffer.tiles));
}



StaffCreditsScene::StaffCreditsScene(SceneTransitionOwner next)
    : core(new StaffCreditsCore), continuation(next)
{
}

StaffCreditsScene::~StaffCreditsScene()
{
}

SceneTransitionOwner StaffCreditsScene::Run()
{
    core->Run();
    return continuation;
}
