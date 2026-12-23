#ifndef MAP_CLOCK_STATUS_HH
#define MAP_CLOCK_STATUS_HH

#include "prelude.h"
#include "ui_text_window.hh"
#include "hardware_dma.hh"
#include "obj_palette_collection.hh"
#include "obj_tile_collection.hh"
#include "resource_archive.hh"
#include <string.h>
#include "map_clock_status_lifetimes.hh"

enum {
    MAP_CLOCK_STATUS_INDICATOR_TILE_COUNT = 4,
    MAP_CLOCK_STATUS_TOOL_BUTTON_GROUP = 5,
};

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

EXTERN_C
void ClearMapClockStatusWidgetToolIcon(MapClockStatusHudWidget const * widget);
void SetMapClockStatusWidgetToolIcon(MapClockStatusHudWidget const * widget, u32 icon_id);
void SetMapClockStatusWidgetWeather(MapClockStatusHudWidget const * widget, u32 weather);
void SetMapClockStatusWidgetMinuteDigits(MapClockStatusHudWidget const * widget, u32 value);
void SetMapClockStatusWidgetColonVisible(MapClockStatusHudWidget const * widget, u8 visible);
void SetMapClockStatusWidgetHour(MapClockStatusHudWidget const * widget, u32 hour);
void SetMapClockStatusWidgetDayAndWeekday(MapClockStatusHudWidget const * widget, u32 day, u32 weekday);
void SetMapClockStatusWidgetSeason(MapClockStatusHudWidget const * widget, int season);
void UpdateMapClockStatusWidgetCalendar(MapClockStatusHudWidget const * widget,
    GameCalendar const & calendar, u8 show_colon);

void DrawMapClockStatusHud(MapClockStatusHudContent const * hud, i32 x, i32 y,
    HardwareSpriteBufferState * buffer, HardwareLinkedList * queue);

// Invalid signed values use the spring tile pair, as in the native switch.
void SetMapClockStatusHudSeason(MapClockStatusHudContent const * hud, int season);
// The day is one-based. JP callers provide weekday 0..6; overseas invalid
// weekday values retain the native Sunday fallback. No day clamp is added.
void SetMapClockStatusHudDayAndWeekday(MapClockStatusHudContent const * hud,
    u32 day, u32 weekday);
// JP stores 31 glyphs. Overseas atlases store 128 glyphs and a four-byte trailer.
extern u8 const gMapClockStatusGlyphTiles[];
// JP and US keep their distinct 12-hour rules.
// Callers own the valid-hour policy: this setter does not clamp or wrap.
void SetMapClockStatusHudHour(MapClockStatusHudContent const * hud, u32 hour);
// Nonzero byte copies the colon glyph; zero clears its entire tile.
void SetMapClockStatusHudColonVisible(MapClockStatusHudContent const * hud, u8 visible);
// Copies both decimal tiles; rounding and range policy belong to callers.
void SetMapClockStatusHudMinuteDigits(MapClockStatusHudContent const * hud, u32 value);
// Weather values outside the five weather groups leave the displayed icon unchanged.
void SetMapClockStatusHudWeather(MapClockStatusHudContent const * hud, u32 weather);
// Compare the full input word before storing its low 16 bits.
void SetMapClockStatusHudToolIcon(MapClockStatusHudContent const * hud, u32 icon_id);
void ClearMapClockStatusHudToolIcon(MapClockStatusHudContent const * hud);
EXTERN_C_END


#endif // MAP_CLOCK_STATUS_HH
