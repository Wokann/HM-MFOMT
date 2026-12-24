#ifndef NEW_GAME_NAME_INPUT_HH
#define NEW_GAME_NAME_INPUT_HH

#include "config.h"
#include "new_game_data.hh"

enum NameInputKeyboardPage {
    NAME_INPUT_PAGE_1,
    NAME_INPUT_PAGE_2,
    NAME_INPUT_PAGE_3,
};

// The input capacity depends on the keyboard encoding.
#if defined(LANGUAGE_JP)
#define NAME_INPUT_CHARACTER_BYTES 2
#else
#define NAME_INPUT_CHARACTER_BYTES 1
#endif

enum {
    NAME_INPUT_BYTES = 12,
    NAME_INPUT_CHARACTERS = NAME_INPUT_BYTES / NAME_INPUT_CHARACTER_BYTES,
    NAME_INPUT_LAST_CHARACTER = NAME_INPUT_CHARACTERS - 1,
    NAME_INPUT_NEXT_PAGE_COLUMN = 2,
    NAME_INPUT_PREVIOUS_PAGE_COLUMN = 7,
    NAME_INPUT_CONFIRM_COLUMN = 12,
};

// Buffer 0 holds the Name label, then each page row has one buffer; the
// final buffer holds the mode/end buttons. The current writer emits two
// tile rows. These dimensions do not change the saved 12-byte name format.
#define NEW_GAME_NAME_INPUT_TILE_WIDTH 30
#define NEW_GAME_NAME_INPUT_TILE_HEIGHT 2
#define NEW_GAME_NAME_INPUT_KEYBOARD_BUFFER_COUNT (NEW_GAME_NAME_ENTRY_ROWS_PER_PAGE + 2)
#define NEW_GAME_NAME_INPUT_BUTTON_BUFFER (NEW_GAME_NAME_INPUT_KEYBOARD_BUFFER_COUNT - 1)
// Foreground tile row shared by the two-row button strip and its OAM cursor.
#define NEW_GAME_NAME_INPUT_BUTTON_ROW 17
#define NEW_GAME_NAME_INPUT_FRAME_TILE 600
#if defined(LANGUAGE_JP)
#define NEW_GAME_NAME_INPUT_PROMPT_WIDTH 6
#define NEW_GAME_NAME_INPUT_PROMPT_TILE_X 4
#define NEW_GAME_NAME_INPUT_LABEL_X 80
#elif defined(LANGUAGE_US)
#define NEW_GAME_NAME_INPUT_PROMPT_WIDTH 9
#define NEW_GAME_NAME_INPUT_PROMPT_TILE_X 1
#define NEW_GAME_NAME_INPUT_LABEL_X 88
#endif

#include "ui_text_rows.hh"
#include "scene.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "ui_state.hh"
#include "utility/fixed_str.hh"

typedef UiTextTileBuffer<NEW_GAME_NAME_INPUT_TILE_WIDTH, NEW_GAME_NAME_INPUT_TILE_HEIGHT> NewGameNameInputKeyboardBuffer;
typedef UiTextTileBuffer<NEW_GAME_NAME_INPUT_PROMPT_WIDTH, NEW_GAME_NAME_INPUT_TILE_HEIGHT> NewGameNameInputPromptBuffer;

// Each name-input sprite has four control bytes before its native OAM record.
// Sprite 0 uses bytes 0/1 for keyboard column/row; sprite 1 uses byte 0 for
// the name-slot caret. The remaining bytes retain their unknown meanings.
// The initializer clears only the OAM record.
struct NewGameNameInputSpriteState {
    u8 column;
    u8 row;
    u8 sprite_unknown_control_bytes[2];
    HardwareSpriteOamSlot attributes;
};

struct NewGameNameInputCore;

// The reusable keyboard and its core have ordinary C++ lifetimes.
// Keyboard raster and screen setup still use their existing native entries.
#pragma interface "new_game_name_input.hh"

struct NewGameNameInputScene : AScene {
    NewGameNameInputScene(char const * prompt, char const * initial_name);
    virtual ~NewGameNameInputScene();
    virtual SceneTransitionOwner Run();
    char const * GetName() const;
    NewGameNameInputCore * core;
};

// Each keyboard buffer covers 30 by 2 tiles. The name and optional prompt follow.
struct NewGameNameInputCore : HardwareContext {
    NewGameNameInputCore(char const * prompt, char const * initial_name);
    virtual ~NewGameNameInputCore();
    NewGameNameInputKeyboardBuffer keyboard_buffers[NEW_GAME_NAME_INPUT_KEYBOARD_BUFFER_COUNT];
    NewGameNameInputKeyboardBuffer name_buffer;
    NewGameNameInputPromptBuffer prompt_buffer;
    // The native UI borrows these two adjacent slots, starting with player 1.
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    UiStateOwner * ui_state;
    char const * prompt;
    u32 keyboard_page;
    NewGameNameInputSpriteState sprites[2];
    char name[NAME_INPUT_BYTES + 1];
    // Confirmation uses this separate, terminated copy; editing keeps name intact.
    char normalized_name[NAME_INPUT_BYTES + 1];
    u8 finished;
    u8 keyboard_redraw_pending;
    // The choice is applied after the dialogue has closed.
    u8 resume_editing_pending;
    u8 accept_name_pending;
    u32 confirmation_active;
};

EXTERN_C

// Running and edit operations use the regional layout above.
SceneTransitionOwner RunNameInputCore(NewGameNameInputCore * core);
void InitializeNameInputScreen(NewGameNameInputCore * core);
void InitializeNameInputCursorSprites(NewGameNameInputCore * core, u32 tile_index);
// Reset only the native control fields; sprite OAM and input text are untouched.
void ResetNameInputCore(NewGameNameInputCore * core);
// Clear the name field, render its fixed-width RAM name and queue the tiles.
void RenderNameInputName(NewGameNameInputCore * core);
void RenderNameInputKeyboard(NewGameNameInputCore * core);
void SubmitNameInputCursorSprites(NewGameNameInputCore * core);
// Position both cursors and select the keyboard-cell or bottom-button shape.
void UpdateNameInputCursorSprites(NewGameNameInputCore * core);
// Move the keyboard selection with wrapping and last-row/bottom-button rules.
void MoveNameInputKeyboardCursor(NewGameNameInputCore * core);
// Insert the selected keyboard character and advance the fixed name-slot caret.
void InsertNameInputCharacter(NewGameNameInputCore * core);
// Shift the remaining fixed name slots left and restore the final placeholder.
// JP has six two-byte slots; overseas versions have twelve one-byte slots.
void EraseNameInputCharacter(NewGameNameInputCore * core, u8 index);
// Trim trailing placeholders and replace interior placeholders with spaces.
// Reject names made entirely of placeholders and spaces, without changing name.
bool NormalizeNameInput(NewGameNameInputCore * core);
void ProcessNameInputKeys(NewGameNameInputCore * core);
void UpdateNameInputConfirmation(NewGameNameInputCore * core);
char const * GetNameInputCoreName(NewGameNameInputCore const * core);

EXTERN_C_END

extern NewGameNameEntryCharacterTable const gNewGameNameEntryCharacterRows;
extern char const gText_NewGameNameEntry_Placeholder[] ALIGN(4);
extern char const gText_NewGameNameEntry_NameLabel[];
extern char const gText_NewGameNameEntry_Page1Buttons[];
extern char const gText_NewGameNameEntry_Page2Buttons[];
#if defined(I18N) || defined(LANGUAGE_JP)
extern char const gText_NewGameNameEntry_Page3Buttons[];
#endif
extern char const gText_NewGameNameEntry_Confirm[];
extern char const gText_NewGameNameEntry_Yes[];
extern char const gText_NewGameNameEntry_No[];

#endif // NEW_GAME_NAME_INPUT_HH
