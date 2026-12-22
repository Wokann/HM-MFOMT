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
    UiTextTileBuffer<28> text_buffer;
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
