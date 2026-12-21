#ifndef MAIN_MENU_WIDGET_HH
#define MAIN_MENU_WIDGET_HH

#include "ui_text_window.hh"

struct HardwareInputState;
struct HardwareMusicPlayerSlot;
struct HardwareSpriteBufferState;
struct MainMenuData;

#pragma interface "main_menu_widget.hh"
struct MainMenuWidget : ControlWidget {
    MainMenuWidget(u32 background, u32 screen, u32 palette, u32 mode, u32 selection);
    virtual ~MainMenuWidget();
    virtual void Open();
    virtual void OpenImmediate();
    u32 GetSelection() const;
    void DisableInput();

    // Return the window phase; a null music player suppresses menu SFX.
    u32 Update(HardwareInputState const * input, HardwareSpriteBufferState * sprites,
        HardwareDisplayState * display, HardwareLinkedList * uploads,
        HardwareLinkedList * commands);
    u32 Update(HardwareInputState const * input, HardwareSpriteBufferState * sprites,
        HardwareDisplayState * display, HardwareLinkedList * uploads,
        HardwareLinkedList * commands, HardwareMusicPlayerSlot * music);

    MainMenuData * data;
    u8 selection;
    u8 refresh_pending;
    u8 blink_frame;
    u8 input_enabled;

private:
    u32 UpdateImpl(HardwareInputState const * input, HardwareSpriteBufferState * sprites,
        HardwareDisplayState * display, HardwareLinkedList * uploads,
        HardwareLinkedList * commands, HardwareMusicPlayerSlot * music);
};

#endif // MAIN_MENU_WIDGET_HH
