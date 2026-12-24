#ifndef STAFF_CREDITS_HH
#define STAFF_CREDITS_HH

#include "scene.hh"

#include "prelude.h"

// fomt-text derives each aligned storage field and shared pointer from the
// visible credit rows. No baseline ROM is needed during compilation.
template <unsigned int Size>
struct StaffCreditsTextStorage
{
    char bytes[Size];
};

// Native scrolling code walks this null-terminated row-pointer table.
extern char const * const gStaffCreditsLines[];

#include "hardware_context.hh"
#include "hardware_input.hh"
#include "hardware_sound.hh"
#include "font_draw.hh"
#include "ui_text_rows.hh"
#include "smart_ptr.hh"
#pragma interface "staff_credits.hh"

enum StaffCreditsPhase
{
    CREDITS_RESET_SCROLL,
    CREDITS_WAIT_FADE_IN,
    CREDITS_SCROLL_TEXT,
    CREDITS_SCROLL_PICTURE,
    CREDITS_HOLD_PICTURE,
    CREDITS_START_FADE_OUT,
    CREDITS_WAIT_FADE_OUT,
};

enum
{
    CREDITS_TEXT_COLUMNS = 28,
    CREDITS_TEXT_LINES = 16,
    CREDITS_SCROLL_STEP_Q16 = 0x8000,
    CREDITS_PICTURE_HOLD_COUNT = 300,
#if defined(LANGUAGE_JP)
    CREDITS_TEXT_ONLY_LAST_ROW = 148,
    CREDITS_PICTURE_START_Y = -112,
    CREDITS_PICTURE_END_Y = 0,
#elif defined(LANGUAGE_US)
    CREDITS_TEXT_ONLY_LAST_ROW = 138,
    CREDITS_PICTURE_START_Y = 256,
    CREDITS_PICTURE_END_Y = 512,
#endif
    CREDITS_TEXT_FIRST_TILE = 96,
    CREDITS_TEXT_TILE_BASE = (2 << 12) | CREDITS_TEXT_FIRST_TILE,
    CREDITS_BLANK_LINES = 2,
    CREDITS_CLEAR_LINES = 9,
    CREDITS_FIRST_SCROLL_LINE = CREDITS_BLANK_LINES + CREDITS_CLEAR_LINES,
};

// Stage each scroll reset in the same halfword as the background controls.
#define RESET_CREDITS_SCROLL(state, halfword, layer, axis) \
    { \
        u16 & offset = GetHardwareDisplayState(state)->registers.background_scroll[layer][axis]; \
        u16 & value = (halfword); \
        value = 0; \
        offset = value; \
    }

struct StaffCreditsCore;

struct StaffCreditsScene : AScene {
    StaffCreditsScene(SceneTransitionOwner next);
    virtual ~StaffCreditsScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<StaffCreditsCore> core;
    SceneTransitionOwner continuation;
};

struct StaffCreditsCore : HardwareContext {
    StaffCreditsCore();
    SceneTransitionOwner Run();
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_1;
    UiTextTileBuffer<CREDITS_TEXT_COLUMNS> text_buffer;
    u16 picture_scroll_y;
    u16 text_scroll_y;
    u16 previous_text_row_y;
    i32 text_row_index;
    i32 phase_counter;
    i32 picture_scroll_q16;
    bool has_more_credit_rows;
    i16 phase;
    char const * const * lines;
};



#endif // STAFF_CREDITS_HH
