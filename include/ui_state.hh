#ifndef UI_STATE_HH
#define UI_STATE_HH

#include "prelude.h"
#include "constants/dialogue.h"
#include "new.hh"
#include "ui_text_commands.hh"
#include "scene_text_variable_lifetimes.hh"
#include "gbaio.h"
#include "gbasvc.h"
#include "resource_handle.hh"
#include "obj_palette_collection.hh"
#include "hardware_dma.hh"
#include "hardware_display_state.hh"
#include "utility/container_algorithms.hh"
#include "hardware_linked_list.hh"
#include "obj_tile_collection.hh"
#include "utility/fixed_str.hh"
#include "decimal_text.hh"

enum UiChoiceLayout
{
    UI_CHOICE_LAYOUT_2,
    UI_CHOICE_LAYOUT_3,
    UI_CHOICE_LAYOUT_4,
    UI_CHOICE_LAYOUT_5,
    UI_CHOICE_LAYOUT_6,
    UI_CHOICE_LAYOUT_PROMPT_2,
    UI_CHOICE_LAYOUT_PROMPT_3,
    UI_CHOICE_LAYOUT_PROMPT_4,
    UI_CHOICE_LAYOUT_COUNT,
};

enum
{
    UI_CHOICE_PENDING = 0,
    UI_CHOICE_SLOT_COUNT = CHOICE_OPTION_6,
    UI_CHOICE_PROMPT_MAX_BYTES = 28,
    UI_CHOICE_SINGLE_COLUMN_MAX_BYTES = 26,
    UI_CHOICE_DOUBLE_COLUMN_MAX_BYTES = 12,
};

enum
{
    UI_WINDOW_ANIMATION_FRAMES = 9,
    UI_WINDOW_ENABLE_BITS = DISPCNT_WIN0_ON | DISPCNT_WIN1_ON,
    UI_WINDOW_BLEND_ENABLE = WIN_COLOR_EFFECT | (WIN_COLOR_EFFECT << 8),
};

enum
{
    UI_NAMEPLATE_SPRITE_COUNT = 3,
    UI_NAMEPLATE_COLUMNS_PER_SPRITE = 4,
    UI_NAMEPLATE_CHUNK_BYTES = 4,
    UI_NAMEPLATE_TEXT_MAX_BYTES = UI_NAMEPLATE_SPRITE_COUNT * UI_NAMEPLATE_CHUNK_BYTES,

    // Portrait, nameplate and heart share one contiguous object tile allocation.
    UI_PORTRAIT_TILE_COUNT = 96,
    UI_PORTRAIT_TILE_BYTES = UI_PORTRAIT_TILE_COUNT * TILE_SIZE_4BPP,
    UI_PANEL_TILE_COUNT = UI_NAMEPLATE_COLUMNS_PER_SPRITE * 2,
    UI_PANEL_TILE_BYTES = UI_PANEL_TILE_COUNT * TILE_SIZE_4BPP,
    UI_NAMEPLATE_FIRST_TILE = UI_PORTRAIT_TILE_COUNT,
    UI_HEART_FIRST_TILE = UI_NAMEPLATE_FIRST_TILE + UI_NAMEPLATE_SPRITE_COUNT * UI_PANEL_TILE_COUNT,
};

// Stage the value before resolving the destination register.
#define WRITE_UI_DISPLAY_HALFWORD(destination, flags) \
    { \
        HardwareDisplayRegisterValue temporary; \
        u16 & staged = temporary.value; \
        staged = (flags); \
        u16 & output = (destination); \
        output = staged; \
    }

enum UiWindowPhase
{
    UI_WINDOW_HIDDEN,
    UI_WINDOW_OPENING,
    UI_WINDOW_CLOSING,
    UI_WINDOW_READY,
    UI_WINDOW_PRINTING,
    UI_WINDOW_WAITING,
    UI_WINDOW_CHOICES,
};

struct HardwareInputState;
struct HardwareSpriteBufferState;
struct HardwareDisplayState;
struct HardwareMusicPlayerSlot;
struct HardwareInterruptList;

struct UiStateOwner;

enum UiWindowSound
{
    UI_SOUND_OPEN = 1 << 0,
    UI_SOUND_UNUSED = 1 << 1, // Toggled by menus without a corresponding sound check.
    UI_SOUND_TEXT = 1 << 2,
    UI_SOUND_WAIT = 1 << 3,
    UI_SOUND_MOVE_CHOICE = 1 << 4,
    UI_SOUND_CONFIRM_CHOICE = 1 << 5,
    UI_SOUND_DEFAULT_MASK = UI_SOUND_OPEN | UI_SOUND_UNUSED | UI_SOUND_TEXT | UI_SOUND_WAIT
        | UI_SOUND_MOVE_CHOICE | UI_SOUND_CONFIRM_CHOICE,
};

EXTERN_C
u32 DisableUiWindowSounds(UiStateOwner const &, u32 flag_mask);
u32 EnableUiWindowSounds(UiStateOwner const &, u32 flag_mask);
EXTERN_C_END

struct UiStatePayload;

struct UiStateOwner
{
    UiStateOwner(u32 background, u32 screen, u32 palette_bank, u32 mode,
        ObjTileCollection const & shared, ObjPaletteCollection const & resources);
    ~UiStateOwner();
    i32 GetState() const;
    // Preserve the previous raw gate byte, rather than normalizing it to bool.
    u8 DisableResume() const;
    u8 EnableResume() const;
    // Zero while choosing; otherwise the stored choice index, not a pointer.
    // This is not a completion query for unrelated window phases.
    u32 GetChoiceResult() const;
    i32 Update(HardwareInputState * state, HardwareSpriteBufferState * sprites,
        HardwareDisplayState * display, HardwareLinkedList * links, HardwareInterruptList * manager,
        HardwareMusicPlayerSlot * music) const;
    // These take an archive level index, not a character ID. GameScene owns
    // the love-value to level mapping used by the script-facing operation.
    void ShowPortrait(u32 index) const;
    void ShowHeartIndicator(u32 level) const;
    void HideHeartIndicator() const;

    UiStatePayload * value;
};

struct GameSceneTalkWindowOwner {
    UiStateOwner * value;

    GameSceneTalkWindowOwner() : value(nullptr) {}
    GameSceneTalkWindowOwner(UiStateOwner * window) : value(window) {}
    GameSceneTalkWindowOwner(void * storage, u32 palette, u32 mode,
        ObjTileCollection const & tiles = ObjTileCollection(),
        ObjPaletteCollection const & palettes = ObjPaletteCollection())
        : value(new (InPlace, storage) UiStateOwner(0, 31, palette, mode, tiles, palettes)) {}
    ~GameSceneTalkWindowOwner() { delete value; }
    UiStateOwner * Get() const { return value; }
    UiStateOwner * operator->() const { return value; }
    GameSceneTalkWindowOwner & operator=(UiStateOwner * next)
    {
        if (next != value)
            delete value;
        value = next;
        return *this;
    }
};

EXTERN_C

void CloseUiWindowImmediately(UiStateOwner const * object);
void SetUiWindowText(UiStateOwner const * object, char const * text);

// Existing C adapter ABI. Message adapters pass encoded text, a u16 speed
// and an optional variable store to the typed payload SetText method.
void OpenUiWindow(UiStateOwner const * object);
void OpenUiWindowImmediately(UiStateOwner const * object);
void CloseUiWindow(UiStateOwner const * object);
void SetUiWindowTextWithVariables(UiStateOwner const * object, char const * text,
    ScriptTextVariableStore * variables);
void SetUiWindowTextAtSpeed(UiStateOwner const * object, char const * text, u16 speed);
void SetUiWindowTextAtSpeedWithVariables(UiStateOwner const * object, char const * text, u16 speed,
    ScriptTextVariableStore * variables);
// Selection rows are encoded text pointers, not integer IDs. Both adapters
// receive the same substitution context as the dialogue message renderer.
void SetUiWindowChoices(UiStateOwner const * object, char const * first, char const * second,
    char const * third, char const * fourth, char const * fifth, char const * sixth,
    ScriptTextVariableStore * variables);
void SetUiWindowPromptChoices(UiStateOwner const * object, char const * prompt, char const * first,
    char const * second, char const * third, char const * fourth,
    ScriptTextVariableStore * variables);
void HideUiWindowPortrait(UiStateOwner const * object);
void SetUiWindowNameplate(UiStateOwner const * object, char const * text);
void HideUiWindowNameplate(UiStateOwner const * object);

EXTERN_C_END

static inline void ShowUiTwoChoicePrompt(UiStateOwner const * window, char const * prompt,
    char const * first, char const * second, ScriptTextVariableStore * variables)
{
    SetUiWindowPromptChoices(window, prompt, first, second, nullptr, nullptr, variables);
}

// These adjacent objects are loaded independently by the native UI callers.
// Keep their physical order in ui_state.cc; each has its own real relocation.
extern u32 const gUiSharedTileData[];
extern u16 const gUiSharedPaletteData[];
extern u32 const * const gUiSharedTiles;
extern u32 const gUiSharedTileByteCount;
extern u16 const * const gUiSharedPalette;
extern u32 const gUiSharedPaletteByteCount;

#endif // UI_STATE_HH
