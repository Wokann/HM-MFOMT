#ifndef NEW_GAME_BIRTHDAY_INPUT_HH
#define NEW_GAME_BIRTHDAY_INPUT_HH

#include "constants/calendar.h"
#include "prelude.h"
#include "font_draw.hh"
#include "gbaio.h"
#include "calendar_types.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "obj_tile_collection.hh"
#include "obj_palette_collection.hh"
#include "resource_handle.hh"
#include "scene.hh"
#include "sram_access.hh"
#include "ui_state.hh"
#include "new_game_ui.hh"
#include "utility/fixed_str.hh"

// The cursor advances in columns, while the glyph table stores character codes.
enum {
    BIRTHDAY_FIRST_SEASON = 10,
#if defined(LANGUAGE_JP)
    BIRTHDAY_SEASON_STEP = 1,
    BIRTHDAY_DAY_STEP = 1,
    BIRTHDAY_SEASON_CODES = 1,
#elif defined(LANGUAGE_US)
    BIRTHDAY_SEASON_STEP = 4,
    BIRTHDAY_DAY_STEP = 2,
    BIRTHDAY_SEASON_CODES = 6,
#endif
    BIRTHDAY_FIRST_DAY_COLUMN = BIRTHDAY_DAY_STEP - 1,
    BIRTHDAY_LAST_DAY_COLUMN = DAYS_PER_WEEK * BIRTHDAY_DAY_STEP - 1,
    BIRTHDAY_FINAL_ROW_COLUMN = ((DAYS_PER_SEASON - 1) % DAYS_PER_WEEK + 1) * BIRTHDAY_DAY_STEP - 1,
    BIRTHDAY_SUMMER_GLYPH = BIRTHDAY_FIRST_SEASON + SEASON_SUMMER * BIRTHDAY_SEASON_CODES,
    BIRTHDAY_FALL_GLYPH = BIRTHDAY_FIRST_SEASON + SEASON_FALL * BIRTHDAY_SEASON_CODES,
    BIRTHDAY_WINTER_GLYPH = BIRTHDAY_FIRST_SEASON + SEASON_WINTER * BIRTHDAY_SEASON_CODES,
    BIRTHDAY_SPRING_COLUMN = SEASON_SPRING * BIRTHDAY_SEASON_STEP,
    BIRTHDAY_SUMMER_COLUMN = SEASON_SUMMER * BIRTHDAY_SEASON_STEP,
    BIRTHDAY_FALL_COLUMN = SEASON_FALL * BIRTHDAY_SEASON_STEP,
    BIRTHDAY_WINTER_COLUMN = SEASON_WINTER * BIRTHDAY_SEASON_STEP,
};

#if defined(LANGUAGE_JP)
// The last glyph is reserved for the empty tens place of a single-digit day.
#define BIRTHDAY_BLANK_GLYPH static_cast<i32>(ARRAY_COUNT(gNewGameBirthdayInputGlyphs) - 1)
#elif defined(LANGUAGE_US)
// The English table reuses the first space in the six-slot "Fall  " field.
enum { BIRTHDAY_BLANK_GLYPH = BIRTHDAY_FALL_GLYPH + 4 };
#endif

#if defined(LANGUAGE_JP)
// The day suffix reuses the last character of the birthday caption.
enum {
    BIRTHDAY_CAPTION_START = BIRTHDAY_FIRST_SEASON + NUM_SEASONS,
    BIRTHDAY_DAY_LABEL = BIRTHDAY_CAPTION_START + 2,
    BIRTHDAY_MONTH_LABEL = BIRTHDAY_CAPTION_START + 3,
    BIRTHDAY_PLACEHOLDER = BIRTHDAY_MONTH_LABEL + 2,
};
#elif defined(LANGUAGE_US)
// Digits, four six-slot seasons and the underscore precede the caption.
enum {
    BIRTHDAY_PLACEHOLDER = BIRTHDAY_FIRST_SEASON + NUM_SEASONS * BIRTHDAY_SEASON_CODES,
    BIRTHDAY_CAPTION_START = BIRTHDAY_PLACEHOLDER + 1,
};
#endif

#pragma interface "new_game_birthday_input.hh"

// Halfword-aligned records written by the append routine and read by OAM
// rendering. Only priority's low two bits are consumed by that renderer.
struct PACKED ALIGN(2) NewGameBirthdayInputGlyph {
    i16 x;
    i16 y;
    i16 glyph_index;
    u16 priority;
};

enum BirthdayDialoguePhase {
    BIRTHDAY_DIALOGUE_OPEN,
    BIRTHDAY_DIALOGUE_CLOSING,
    BIRTHDAY_DIALOGUE_CLOSED,
    BIRTHDAY_DIALOGUE_OPENING,
    BIRTHDAY_DIALOGUE_CHOOSING,
    BIRTHDAY_DIALOGUE_CLOSE,
};

enum BirthdayDialogueChoice {
    BIRTHDAY_ACCEPT_DATE,
    BIRTHDAY_RESELECT_DATE,
};

// Frame phases of the native birthday selector; the stored field remains i16.
enum BirthdayInputStep {
    BIRTHDAY_INPUT_WAIT_OPENING,
    BIRTHDAY_INPUT_CHOOSE_DATE,
    BIRTHDAY_INPUT_CONFIRM_DATE,
    BIRTHDAY_INPUT_START_CLOSING,
    BIRTHDAY_INPUT_WAIT_CLOSING,
};

struct NewGameBirthdayInputCore;

struct NewGameBirthdayInputScene : AScene {
    NewGameBirthdayInputCore * core;

    NewGameBirthdayInputScene(GameDate birthday);
    virtual ~NewGameBirthdayInputScene();
    virtual SceneTransitionOwner Run();
    GameDate GetDate() const;
};

struct NewGameBirthdayInputCore : HardwareContext {
    explicit NewGameBirthdayInputCore(GameDate birthday);
    // The implicit virtual destructor releases members in reverse order.
    u32 window_mode;
    GameSceneTalkWindowOwner ui_state;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    ObjTileCollectionEntry glyph_tiles;
    ObjPaletteCollectionEntry glyph_palette;
    ObjTileCollectionEntry cursor_tiles;
    ObjPaletteCollectionEntry cursor_palette;
    i8 cursor_column;
    i8 cursor_row;
    i8 saved_season_column;
    NewGameMenuSpriteAttributes cursor_attributes;
    u8 cursor_visible;
#if defined(LANGUAGE_JP)
    NewGameBirthdayInputGlyph glyphs[70];
#elif defined(LANGUAGE_US)
    NewGameBirthdayInputGlyph glyphs[128];
#endif
    i16 glyph_count;
    GameDate birthday;
    i8 season_column;
    i8 day;
    i16 step;
    i16 dialogue_state;
    i16 dialogue_choice;
};

extern "C" {
SceneTransitionOwner RunBirthdayInputCore(NewGameBirthdayInputCore *);
void UpdateBirthdayInputUi(NewGameBirthdayInputCore *);
void MoveBirthdayInputCursor(NewGameBirthdayInputCore *);
void UpdateBirthdayInputCursor(NewGameBirthdayInputCore *);
bool ConfirmBirthdayInputSelection(NewGameBirthdayInputCore *);
bool CancelBirthdayInputSelection(NewGameBirthdayInputCore *);
// Prepare the native backgrounds and upload the selected regional glyph set.
void InitializeBirthdayInputGraphics(NewGameBirthdayInputCore *);
void InitializeBirthdayInputCursor(NewGameBirthdayInputCore *);
void BuildBirthdayInputGlyphs(NewGameBirthdayInputCore *);
void AppendBirthdayInputGlyph(NewGameBirthdayInputCore *, i32, i32, i32, i32);
void RenderBirthdayInputSprites(NewGameBirthdayInputCore *);
}

extern u16 const gNewGameBirthdayInputGlyphs[];
extern char const gText_NewGameBirthdayInput_Confirmation[];
extern char const gText_NewGameBirthdayInput_Yes[];
extern char const gText_NewGameBirthdayInput_No[];

#endif // NEW_GAME_BIRTHDAY_INPUT_HH
