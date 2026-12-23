#ifndef UI_TEXT_WINDOW_HH
#define UI_TEXT_WINDOW_HH

#include "prelude.h"

#include "ui_text_window_border.hh"

// Window coordinates retain their low 16 bits. Pixel consumers interpret
// those bits as signed coordinates; Set and Offset retain wrapping behavior.
struct UiPosition {
    u16 x;
    u16 y;
#ifdef __cplusplus
    void Set(u32 x, u32 y);
    void Offset(u32 dx, u32 dy);
#endif
};

#ifdef __cplusplus
#include "hardware_linked_list.hh"
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "gbasvc.h"

// Fill ten rows of 32 tiles. Keep the source word on the stack for the BIOS transfer.
static inline void FillUiTextWindowTilemap(u16 * destination, u32 volatile value)
{
    CpuFastSet(const_cast<u32 const *>(&value), destination, CPUSET_SRC_FIXED | (10 * 32 / 2));
}

#pragma interface "ui_text_window_commands.cc"

struct UiTextWindow;

// The public control owns the window and forwards its state operations.
struct ControlWidget {
    ControlWidget(i32 x, i32 y, u32 width, u32 height, u32 background,
        u32 screen, u32 palette, u32 mode);
    virtual ~ControlWidget();
    virtual void Open();
    virtual void OpenImmediate();
    virtual void Close();
    virtual void CloseImmediate();
    virtual i32 GetX() const;
    virtual i32 GetY() const;
    virtual void SetPosition(u32 x, u32 y);
    virtual void OffsetPosition(u32 x, u32 y);
    u32 GetPhase() const;
    u32 Update(HardwareDisplayState * display, HardwareLinkedList * uploads,
        HardwareLinkedList * commands);
    UiTextWindow * state;
};

// The enabled mode alternates the two pixel-nibble masks on each queued run.
// It requires a nonzero tile count and an initial phase of zero or one.
// Completion copies the original full tile data and removes the command.
struct UiTextWindowTileUploadCommand : HardwareLinkBase {
    inline UiTextWindowTileUploadCommand(u32 const * source, u32 * destination, u32 count, bool dither);

    virtual bool Run();
    u32 const * source;
    u32 * destination;
    u8 tile_count;
    u8 dither;
    u8 phase;
};

// This queued command redraws a BG screen block and installs its palette.
// The drawing callback currently ignores y; the constructor still stores it.
struct UiTextWindowBorderCommand : HardwareLinkBase {
    inline UiTextWindowBorderCommand(i32 x, i32 y, u32 width, u32 height,
        u32 screen, u32 tile, u32 bank);
    virtual bool Run();
    u32 x;
    u32 y;
    u32 width;
    u32 height;
    u8 screen_block : 5;
    u16 first_tile : 10;
    u32 palette : 4;
    u32 : 13;
};

struct HardwareDisplayState;

struct UiTextWindowPresentation {
    u8 background : 2;
    u8 screen_block : 5;
    u16 character_block : 2;
    u32 first_tile : 10;
    u8 palette : 4;
    u16 mode : 8;
    u8 phase : 8 __attribute__((packed));
    u8 : 1;
    u8 frame;
};

// Window geometry and packed BG settings precede the command list.
struct UiTextWindowLayout {
    enum {
        BACKGROUND_MASK = 3,
        SCREEN_BLOCK_MASK = 31,
        PALETTE_MASK = 15,
        SCREEN_BLOCK_SHIFT = 2,
        FIRST_TILE_SHIFT = 9,
        PALETTE_BYTE_SHIFT = 3,
        SHARED_TILE_OFFSET = 20,
    };

    UiPosition position;
    u16 width;
    u16 height;
    UiTextWindowPresentation presentation;

protected:
    inline UiTextWindowLayout(i32 x, i32 y, u32 width, u32 & height_and_tile,
        u32 & background, u32 & screen, u32 & palette, u32 mode);
};

// A BG window owns one pending-upload list and its two concrete commands.
#pragma interface "ui_text_window.hh"
struct UiTextWindow : UiTextWindowLayout {
    UiTextWindow(i32 x, i32 y, u32 width, u32 height, u32 background,
        u32 screen, u32 palette, u32 mode);
    u32 Update(HardwareDisplayState * display, HardwareLinkedList * uploads,
        HardwareLinkedList * commands);
    enum Phase { HIDDEN, OPENING, CLOSING, VISIBLE };
    void Open();
    void OpenImmediate();
    void Close();
    void CloseImmediate();
    HardwareLinkedList pending_uploads;
    UiTextWindowTileUploadCommand upload;
    UiTextWindowBorderCommand border;
};

inline UiTextWindowBorderCommand::UiTextWindowBorderCommand(i32 x, i32 y,
    u32 width, u32 height, u32 screen, u32 tile, u32 bank)
    : x(x), y(y), width(width), height(height), screen_block(screen),
      first_tile(tile), palette(bank)
{
}

#endif

#endif // UI_TEXT_WINDOW_HH
