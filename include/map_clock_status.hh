#ifndef MAP_CLOCK_STATUS_HH
#define MAP_CLOCK_STATUS_HH

#include "prelude.h"
#include "ui_text_window.hh"

struct MapClockStatusHudData;

struct MapClockStatusHudContent {
    MapClockStatusHudData * state;
    MapClockStatusHudContent();
    ~MapClockStatusHudContent();
};


struct HardwareSpriteBufferState;

struct GameCalendar;
EXTERN_C
void UpdateMapClockStatusHudCalendar(MapClockStatusHudContent const * hud,
    GameCalendar const & calendar, u8 show_colon);
EXTERN_C_END

#pragma interface "map_clock_status.hh"

// The clock owns its HUD content after the shared eight-byte control base.
struct MapClockStatusHudWidget : ControlWidget {
    MapClockStatusHudWidget(u32 background, u32 screen, u32 palette, u32 mode);
    virtual ~MapClockStatusHudWidget();
    virtual u32 Draw(HardwareSpriteBufferState * sprites, HardwareDisplayState * display,
        HardwareLinkedList * uploads, HardwareLinkedList * commands);
    MapClockStatusHudContent content;
};

#endif // MAP_CLOCK_STATUS_HH
