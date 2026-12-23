#ifndef SCENE_CALENDAR_CORE_HH
#define SCENE_CALENDAR_CORE_HH

#include "constants/calendar.h"
#include "graphics/calendar_interface_layout.h"
#include "scene.hh"

#include "unknown_types.hh"
struct GameStateSaveImage;
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "resource_handle.hh"
#include "obj_tile_collection.hh"
#include "obj_palette_collection.hh"
#include "ui_state.hh"
#include "font_decimal.hh"
// Embedded at +0x21C in the calendar core. F0 supplies the season, F1 the
// one-based day, and F2 the partner name used by the marriage notice.
#pragma interface "scene_calendar.hh"
struct CalendarTextVariables : ScriptTextVariableStore {
    inline CalendarTextVariables();
    virtual ~CalendarTextVariables() {}
    virtual UiTextSubstitution Lookup(u32 code);

    i8 day;
    i8 season;
    char const * partner_name;
};

struct CalendarSprite {
    explicit inline CalendarSprite(IndexedResourceProvider * archive);

    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
};

enum CalendarPhase {
    CALENDAR_PHASE_WAIT_FOR_FADE_IN = 0,
    CALENDAR_PHASE_SELECT_DAY = 1,
    CALENDAR_PHASE_WAIT_FOR_DIALOGUE = 2,
    CALENDAR_PHASE_START_FADE_OUT = 3,
    CALENDAR_PHASE_WAIT_FOR_FADE_OUT = 4,
};

enum CalendarDialoguePhase {
    CALENDAR_DIALOGUE_OPEN = 0,
    CALENDAR_DIALOGUE_CLOSING = 1,
    CALENDAR_DIALOGUE_CLOSED = 2,
    CALENDAR_DIALOGUE_SHOW_MESSAGE = 3,
    CALENDAR_DIALOGUE_WAIT_FOR_DISMISSAL = 5,
};

enum CalendarEventId {
    CALENDAR_EVENT_UNUSED = -1,
    CALENDAR_EVENT_NEW_YEAR_FESTIVAL = 0,
    CALENDAR_EVENT_SPRING_THANKSGIVING = 1,
    CALENDAR_EVENT_SPRING_HORSE_RACE = 2,
    CALENDAR_EVENT_COOKING_FESTIVAL = 3,
    CALENDAR_EVENT_BEACH_DAY = 4,
    CALENDAR_EVENT_CHICKEN_FESTIVAL = 5,
    CALENDAR_EVENT_COW_FESTIVAL = 6,
    CALENDAR_EVENT_FIREWORKS_FESTIVAL = 7,
    CALENDAR_EVENT_MUSIC_FESTIVAL = 8,
    CALENDAR_EVENT_HARVEST_FESTIVAL = 9,
    CALENDAR_EVENT_FULL_MOON_FESTIVAL = 10,
    CALENDAR_EVENT_FALL_HORSE_RACE = 11,
    CALENDAR_EVENT_SHEEP_FESTIVAL = 12,
    CALENDAR_EVENT_PUMPKIN_FESTIVAL = 13,
    CALENDAR_EVENT_WINTER_THANKSGIVING = 14,
    CALENDAR_EVENT_STARRY_NIGHT_FESTIVAL = 15,
    CALENDAR_EVENT_YEAR_END_GATHERING = 16,
    CALENDAR_EVENT_WEDDING = 17,
    CALENDAR_EVENT_WEDDING_ANNIVERSARY = 18,
    CALENDAR_EVENT_NO_PLANS = 99,
};

enum {
    CALENDAR_WEEK_ROWS = 6,
    CALENDAR_EVENT_CAPACITY = 10,
    CALENDAR_FESTIVAL_COUNT = CALENDAR_EVENT_YEAR_END_GATHERING + 1,
};

enum CalendarMarkerIndex {
    CALENDAR_MARKER_FESTIVAL = 1,
    CALENDAR_MARKER_WEDDING = 2,
    CALENDAR_MARKER_WEDDING_ANNIVERSARY = 3,
    CALENDAR_MARKER_COUNT = 4,
};

// Four-byte records consumed by month-grid selection and marker drawing.
// The builder leaves slot zero unused and fills subsequent slots.
struct CalendarEventMarker {
    i8 event_id;
    u8 day;

    struct PACKED Icon {
        u8 index : 4;
        u8 column : 4;
    } icon;

    struct PACKED Position {
        u8 row : 4;
        u8 : 4;
    } position;
};

struct CalendarSceneCore : HardwareContext {
    explicit CalendarSceneCore(GameStateSaveImage * image);
    // The implicit virtual destructor releases the native members in reverse order.
    SceneTransitionOwner Run();
    void UpdateDialogue();
    void LoadGraphics();
    void BuildMonthGrid();
    void Draw();
    void DrawNumber(i32 x, i32 y, i32 value, i32 width, i32 palette);
    void DrawGlyph(i32 x, i32 y, i32 glyph, i32 palette);

    GameStateSaveImage * image;
    u32 dialogue_mode;
    GameSceneTalkWindowOwner ui;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_2;
    IndexedResourceArchive glyph_archive;
    IndexedResourceArchive marker_archive;
    IndexedResourceArchive cursor_archive;
    CalendarSprite glyph_sprite;
    CalendarSprite marker_sprite;
    CalendarSprite cursor_sprite;
    // Digits, year/season labels and weekday labels share this glyph archive.
    u16 glyph_tile_offsets[CALENDAR_GLYPH_COUNT];
    u16 marker_tile_offsets[CALENDAR_MARKER_COUNT];
    ObjTileCollectionEntry glyph_tiles;
    ObjPaletteCollectionEntry weekday_palette;
    ObjPaletteCollectionEntry sunday_palette;
    ObjPaletteCollectionEntry saturday_palette;
    ObjTileCollectionEntry marker_tiles;
    ObjPaletteCollectionEntry marker_palette;
    ObjTileCollectionEntry cursor_tiles;
    ObjPaletteCollectionEntry cursor_palette;
    u8 days[CALENDAR_WEEK_ROWS][DAYS_PER_WEEK];
    GameDate date;
    i16 year;
    i16 season;
    u8 cursor_column;
    u8 cursor_row;
    i16 wedding_year;
    i16 wedding_season;
    i16 wedding_day;
    CalendarEventMarker events[CALENDAR_EVENT_CAPACITY];
    i16 phase;
    i8 dialogue_phase;
    u16 selected_event;
    CalendarTextVariables text_variables;
};

// One-based day, unlike the packed zero-based GameDate save value.
struct PACKED CalendarFestivalDate
{
    u8 season;
    u8 day;
};

extern CalendarFestivalDate const gCalendarFestivalDates[CALENDAR_FESTIVAL_COUNT];
extern char const gText_Calendar_Spring[];
extern char const gText_Calendar_Summer[];
extern char const gText_Calendar_Autumn[];
extern char const gText_Calendar_Winter[];

extern char const gText_Calendar_Festival_NewYearFestival[];
extern char const gText_Calendar_Festival_SpringThanksgiving[];
extern char const gText_Calendar_Festival_SpringHorseRace[];
extern char const gText_Calendar_Festival_CookingFestival[];
extern char const gText_Calendar_Festival_BeachDay[];
extern char const gText_Calendar_Festival_ChickenFestival[];
extern char const gText_Calendar_Festival_CowFestival[];
extern char const gText_Calendar_Festival_FireworksFestival[];
extern char const gText_Calendar_Festival_MusicFestival[];
extern char const gText_Calendar_Festival_HarvestFestival[];
extern char const gText_Calendar_Festival_FullMoonFestival[];
extern char const gText_Calendar_Festival_FallHorseRace[];
extern char const gText_Calendar_Festival_SheepFestival[];
extern char const gText_Calendar_Festival_PumpkinFestival[];
extern char const gText_Calendar_Festival_WinterThanksgiving[];
extern char const gText_Calendar_Festival_StarryNightFestival[];
extern char const gText_Calendar_Festival_YearEndGathering[];
extern char const gText_Calendar_Festival_Marriage[];
extern char const gText_Calendar_Festival_WeddingAnniversary[];
extern char const gText_Calendar_Festival_NoPlans[];

#endif // SCENE_CALENDAR_CORE_HH
