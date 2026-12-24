#include "constants/songs.h"
#include "prelude.h"
#include "intro_graphics.h"
#include "staff_credits.hh"
#include "compression.hh"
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
    picture_scroll_y = static_cast<u16>(CREDITS_PICTURE_START_Y);
    text_scroll_y = 0;
    previous_text_row_y = 0;
    text_row_index = 0;
    phase_counter = 0;
    picture_scroll_q16 = 0;
    has_more_credit_rows = true;
    phase = CREDITS_RESET_SCROLL;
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
        i16 step = BLEND_STEP_NORMAL;
        fade.blend.Begin(step, BLEND_MODE_LIGHTEN, 0);
    }
    GetHardwareCommandList(&this->state)->Append(blend.object);
    i32 finished = 0;
    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        switch (phase) {
        case CREDITS_RESET_SCROLL:
            text_scroll_y = 0;
            previous_text_row_y = 0;
            phase_counter = text_scroll_y * 0x10000;
            phase = CREDITS_WAIT_FADE_IN;
            break;
        case CREDITS_WAIT_FADE_IN:
            if (!blend.IsQueued())
                phase = CREDITS_SCROLL_TEXT;
            break;
        case CREDITS_SCROLL_TEXT:
            previous_text_row_y = text_scroll_y & 0xFFF0;
            phase_counter += CREDITS_SCROLL_STEP_Q16;
            text_scroll_y = phase_counter >> 16;
            if (previous_text_row_y != (text_scroll_y & 0xFFF0))
                DrawStaffCreditsText(this);
            if (text_row_index > CREDITS_TEXT_ONLY_LAST_ROW) {
                picture_scroll_q16 = static_cast<u32>(picture_scroll_y) << 16;
                phase = CREDITS_SCROLL_PICTURE;
            }
            break;
        case CREDITS_SCROLL_PICTURE:
            previous_text_row_y = text_scroll_y & 0xFFF0;
            phase_counter += CREDITS_SCROLL_STEP_Q16;
            text_scroll_y = phase_counter >> 16;
            if (previous_text_row_y != (text_scroll_y & 0xFFF0))
                DrawStaffCreditsText(this);
            picture_scroll_q16 += CREDITS_SCROLL_STEP_Q16;
            picture_scroll_y = picture_scroll_q16 >> 16;
            if (picture_scroll_y == CREDITS_PICTURE_END_Y) {
                phase_counter = CREDITS_PICTURE_HOLD_COUNT;
                phase = CREDITS_HOLD_PICTURE;
            }
            break;
        case CREDITS_HOLD_PICTURE:
            if (--phase_counter < 0)
                phase = CREDITS_START_FADE_OUT;
            break;
        case CREDITS_START_FADE_OUT:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = BLEND_STEP_NORMAL;
                fade.blend.End(step, BLEND_MODE_LIGHTEN, 0);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            phase = CREDITS_WAIT_FADE_OUT;
            break;
        case CREDITS_WAIT_FADE_OUT:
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

extern "C" void LoadStaffCreditsBackground(StaffCreditsCore * core)
{
    HardwareCoreState * const * const state_slot = &core->state;
    // Keep the display halfword beside the screen map in the work buffer.
    struct
    {
        u16 display_value;
        u16 tilemap[32][32] ALIGN(4);
    } work;
    u16 tile;

    RESET_CREDITS_SCROLL(state_slot, work.display_value, 1, 0);
    RESET_CREDITS_SCROLL(state_slot, work.display_value, 1, 1);
    RESET_CREDITS_SCROLL(state_slot, work.display_value, 2, 0);
    RESET_CREDITS_SCROLL(state_slot, work.display_value, 2, 1);
    RESET_CREDITS_SCROLL(state_slot, work.display_value, 3, 0);
    RESET_CREDITS_SCROLL(state_slot, work.display_value, 3, 1);

    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[3][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
#if defined(LANGUAGE_JP)
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[29], BG_SCREEN_SIZE);
#elif defined(LANGUAGE_US)
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[25], BG_SCREEN_SIZE);
#endif
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);

    {
        u16 & control = GetHardwareDisplayState(state_slot)->registers.control.dispcnt;
        u16 & value = work.display_value;
#if defined(LANGUAGE_JP)
        value = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON;
#elif defined(LANGUAGE_US)
        value = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON;
#endif
        control = value;
    }

    {
        u16 & control = GetHardwareDisplayState(state_slot)->registers.background_control[2];
        u16 & value = work.display_value;
#if defined(LANGUAGE_JP)
        value = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29);
#elif defined(LANGUAGE_US)
        value = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(25) | BGCNT_SIZE(2);
#endif
        control = value;
    }

    {
        u16 & control = GetHardwareDisplayState(state_slot)->registers.background_control[1];
        u16 & value = work.display_value;
        value = BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30);
        control = value;
    }

    Unpack(gSharedSceneBackgroundTiles, BG_CHAR_BLOCKS[2]);
    CopyHardwareDma3(gSharedSceneBackgroundPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
#if defined(LANGUAGE_JP)
    Unpack(gSharedSceneBackgroundLayer1Tilemap, BG_SCREEN_BLOCKS[29]);
#elif defined(LANGUAGE_US)
    Unpack(gSharedSceneBackgroundLayer0Tilemap, BG_SCREEN_BLOCKS[25]);
#endif
    volatile u16 * const bg_palette = BG_PLTT_BANKS[0];
    bg_palette[0] = RGB(31, 31, 31);
    bg_palette[2 * PLTT_SIZE_4BPP / sizeof(u16) + 1] = RGB(4, 4, 4);
    bg_palette[2 * PLTT_SIZE_4BPP / sizeof(u16) + 2] = RGB(27, 27, 27);

    FillHardwareDma3(~0u, work.tilemap, sizeof(work.tilemap));
    tile = CREDITS_TEXT_TILE_BASE;
    for (i32 row = 0; row < CREDITS_TEXT_LINES; ++row)
    {
        for (i32 column = 0; column < CREDITS_TEXT_COLUMNS; ++column)
        {
            work.tilemap[2 * row][column + 1] = tile + column;
            work.tilemap[2 * row + 1][column + 1] = tile + CREDITS_TEXT_COLUMNS + column;
        }
        tile += 2 * CREDITS_TEXT_COLUMNS;
    }
    CopyHardwareDma3(work.tilemap, BG_SCREEN_BLOCKS[30], sizeof(work.tilemap));
}

extern "C" void ClearStaffCreditsText(StaffCreditsCore * core)
{
    typedef UiTextTileBuffer<CREDITS_TEXT_COLUMNS> TextBuffer;
    typedef u32 TextTileRow[TextBuffer::TileCount * (TILE_SIZE_4BPP / sizeof(u32))];
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[0][CREDITS_TEXT_FIRST_TILE * TILE_SIZE_4BPP],
        CREDITS_BLANK_LINES * sizeof(TextTileRow));
    for (i32 row = 0; row < CREDITS_CLEAR_LINES; ++row) {
        core->text_buffer.Clear();
        CopyHardwareDma3(core->text_buffer.TileData(),
            BG_VRAM_TILES[CREDITS_TEXT_FIRST_TILE + (CREDITS_BLANK_LINES + row) * TextBuffer::TileCount],
            sizeof(TextTileRow));
    }
}

extern "C" void DrawStaffCreditsText(StaffCreditsCore * core)
{
    u32 tile_row = (core->text_row_index + CREDITS_FIRST_SCROLL_LINE) & (CREDITS_TEXT_LINES - 1);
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
                i32 start = (CREDITS_TEXT_COLUMNS - length) >> 1;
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
