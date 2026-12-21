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
#endif

#endif // UI_TEXT_WINDOW_HH
