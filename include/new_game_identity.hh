#ifndef NEW_GAME_IDENTITY_HH
#define NEW_GAME_IDENTITY_HH

#include "config.h"

enum IdentityInputStep {
    IDENTITY_INPUT_WAIT_OPENING,
    IDENTITY_INPUT_CONFIRM,
    IDENTITY_INPUT_START_CLOSING,
    IDENTITY_INPUT_WAIT_CLOSING,
};

// Values and captions occupy two tile rows per field.
#define NEW_GAME_IDENTITY_TILE_HEIGHT 2
#define NEW_GAME_IDENTITY_VALUE_WIDTH 12
#if defined(LANGUAGE_JP)
#define NEW_GAME_IDENTITY_LABEL_WIDTH NEW_GAME_IDENTITY_VALUE_WIDTH
#elif defined(LANGUAGE_US)
#define NEW_GAME_IDENTITY_LABEL_WIDTH 14
#endif

#include "ui_text_rows.hh"
#include "scene.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "ui_state.hh"
#include "calendar_types.hh"
#include "utility/fixed_str.hh"

typedef UiTextTileBuffer<NEW_GAME_IDENTITY_VALUE_WIDTH, NEW_GAME_IDENTITY_TILE_HEIGHT> NewGameIdentityValueBuffer;
typedef UiTextTileBuffer<NEW_GAME_IDENTITY_LABEL_WIDTH, NEW_GAME_IDENTITY_TILE_HEIGHT> NewGameIdentityLabelBuffer;

// Physical field order: player name, birthday, farm name, dog name. Native
// construction bounds each byte string to 15 bytes plus its terminator;
// InitializeNewGameIdentityScreen renders these four values in this order.
enum NewGameIdentityField {
    NEW_GAME_IDENTITY_PLAYER_NAME,
    NEW_GAME_IDENTITY_BIRTHDAY,
    NEW_GAME_IDENTITY_FARM_NAME,
    NEW_GAME_IDENTITY_DOG_NAME,
    NEW_GAME_IDENTITY_FIELD_COUNT,
};

enum {
    IDENTITY_SCREEN_COLUMNS = 32,
    IDENTITY_VISIBLE_COLUMNS = 30,
    IDENTITY_VISIBLE_ROWS = 20,
    IDENTITY_FIRST_LABEL_COLUMN = 2,
    IDENTITY_FIRST_VALUE_COLUMN = 16,
    IDENTITY_FIRST_FIELD_ROW = 1,
    IDENTITY_FIELD_ROW_STRIDE = 3,
    IDENTITY_VALUE_TILES = NEW_GAME_IDENTITY_VALUE_WIDTH * NEW_GAME_IDENTITY_TILE_HEIGHT,
    IDENTITY_LABEL_TILES = NEW_GAME_IDENTITY_LABEL_WIDTH * NEW_GAME_IDENTITY_TILE_HEIGHT,
    IDENTITY_FIRST_LABEL_TILE = NEW_GAME_IDENTITY_FIELD_COUNT * IDENTITY_VALUE_TILES,
    IDENTITY_FRAME_TILE_BASE = IDENTITY_VISIBLE_COLUMNS * IDENTITY_VISIBLE_ROWS,
    IDENTITY_TEXT_BLOCK = 24,
    IDENTITY_FRAME_BLOCK = 31,
    IDENTITY_ROW_BYTES = IDENTITY_SCREEN_COLUMNS * sizeof(u16),
    IDENTITY_FIELD_STRIDE_BYTES = IDENTITY_FIELD_ROW_STRIDE * IDENTITY_ROW_BYTES,
};

#pragma interface "new_game_identity.hh"
struct NewGameIdentityCore;

struct NewGameIdentityScene : AScene {
    NewGameIdentityScene(char const * player_name, GameDate birthday,
        char const * farm_name, char const * dog_name);
    virtual ~NewGameIdentityScene();
    virtual SceneTransitionOwner Run();
    u8 GetConfirmed() const;
    NewGameIdentityCore * core;
};

// JP stores values followed by labels in one equal-width array. Overseas
// labels are wider and form their own array; following members use the
// resulting C++ layout.
// The unknown scalar and control-byte names retain their original US offsets.
struct NewGameIdentityCore : HardwareContext {
    // Birthday stores the season in bits 0-1 and the zero-based day in bits 2-6.
    NewGameIdentityCore(char const * player_name, GameDate birthday,
        char const * farm_name, char const * dog_name);
    virtual ~NewGameIdentityCore();
#if defined(LANGUAGE_JP)
    NewGameIdentityValueBuffer buffers[2 * NEW_GAME_IDENTITY_FIELD_COUNT];
#elif defined(LANGUAGE_US)
    NewGameIdentityValueBuffer value_buffers[NEW_GAME_IDENTITY_FIELD_COUNT];
    NewGameIdentityLabelBuffer label_buffers[NEW_GAME_IDENTITY_FIELD_COUNT];
#endif
    u32 identity_initial_word;
    // Own the confirmation window; it is destroyed before the hardware context.
    GameSceneTalkWindowOwner ui_state;
    HardwareMusicPlayerSlot music;
    FixedStr<15> fields[NEW_GAME_IDENTITY_FIELD_COUNT];
    u8 confirmation_closed;
    u8 choice_made;
    u8 confirmed;
};

EXTERN_C

SceneTransitionOwner RunNewGameIdentityCore(NewGameIdentityCore * core);
void BlankNewGameIdentityDisplay(NewGameIdentityCore * core);
void ResetNewGameIdentityControl(NewGameIdentityCore * core);
// Configure the confirmation screen, draw the four values and labels, queue
// all eight tile buffers, build their BG map, and update the UI owner once.
// JP shares the value width for labels; overseas labels have their own width.
void InitializeNewGameIdentityScreen(NewGameIdentityCore * core);
void UpdateNewGameIdentityDialog(NewGameIdentityCore * core);

u8 GetNewGameIdentityCoreConfirmed(NewGameIdentityCore const * core);

EXTERN_C_END

extern char const gText_NewGameIdentity_BirthMonthSuffix[];
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
extern char const gText_NewGameIdentity_BirthDaySuffix[];
#endif
extern char const gText_NewGameIdentity_PlayerName[];
extern char const gText_NewGameIdentity_PlayerBirthday[];
extern char const gText_NewGameIdentity_FarmName[];
extern char const gText_NewGameIdentity_DogName[];
extern char const gText_NewGameIdentity_Confirm[];
extern char const gText_NewGameIdentity_Yes[];
extern char const gText_NewGameIdentity_No[];

#endif // NEW_GAME_IDENTITY_HH
