#ifndef HORSE_RACE_MEDAL_EXCHANGE_HH
#define HORSE_RACE_MEDAL_EXCHANGE_HH

#include "scene.hh"
#include "smart_ptr.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "resource_archive.hh"
#include "resource_handle.hh"
#include "ui_state.hh"

struct GameStateSaveImage;

enum HorseRaceDialogueState {
    HORSE_RACE_DIALOGUE_OPEN = 0,
    HORSE_RACE_DIALOGUE_CLOSING = 1,
    HORSE_RACE_DIALOGUE_CLOSED = 2,
    HORSE_RACE_DIALOGUE_SHOW_MESSAGE = 3,
    HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE = 4,
    HORSE_RACE_DIALOGUE_WAIT_FOR_DISMISSAL = 5,
};

enum HorseRaceExchangePhase {
    HORSE_RACE_EXCHANGE_FADE_IN = 0,
    HORSE_RACE_EXCHANGE_SELECT_PRIZE = 1,
    HORSE_RACE_EXCHANGE_CONFIRM_EXIT = 2,
    HORSE_RACE_EXCHANGE_EXIT_ACCEPTED = 3,
    HORSE_RACE_EXCHANGE_EXIT_DECLINED = 4,
    HORSE_RACE_EXCHANGE_SCROLL_UP = 5,
    HORSE_RACE_EXCHANGE_SCROLL_DOWN = 6,
    HORSE_RACE_EXCHANGE_INSUFFICIENT_MEDALS = 7,
    HORSE_RACE_EXCHANGE_CONFIRM_PRIZE = 8,
    HORSE_RACE_EXCHANGE_REDEEM_PRIZE = 9,
    HORSE_RACE_EXCHANGE_DECLINE_PRIZE = 10,
    HORSE_RACE_EXCHANGE_START_FADE_OUT = 11,
    HORSE_RACE_EXCHANGE_WAIT_FADE_OUT = 12,
};

enum HorseRacePrizeId {
    HORSE_RACE_PRIZE_JEWEL_OF_TRUTH = 0,
    HORSE_RACE_PRIZE_POWER_BERRY = 1,
    HORSE_RACE_PRIZE_FACIAL_PACK = 2,
    HORSE_RACE_PRIZE_SKIN_LOTION = 3,
    HORSE_RACE_PRIZE_SUNBLOCK = 4,
    HORSE_RACE_PRIZE_NECKLACE = 5,
    HORSE_RACE_PRIZE_BROOCH = 6,
    HORSE_RACE_PRIZE_DIAMOND = 7,
    HORSE_RACE_PRIZE_TRUFFLE = 8,
    HORSE_RACE_PRIZE_ADAMANTITE = 9,
    HORSE_RACE_PRIZE_DRESS = 10,
    HORSE_RACE_PRIZE_PERFUME = 11,
    HORSE_RACE_PRIZE_COUNT
};

enum {
    HORSE_RACE_PRIZE_MENU_COUNT = HORSE_RACE_PRIZE_ADAMANTITE + 1,
    HORSE_RACE_PRIZE_VISIBLE_ROWS = 8,
    HORSE_RACE_PRIZE_ROW_HEIGHT_PIXELS = 16,
};

// The prize name is an inline field in the original 20-byte catalog entry,
// followed by the medal cost.  It is not a pointer to separately stored text.
struct HorseRacePrize {
    char name[16];
    i16 medal_cost;
};

extern HorseRacePrize const gHorseRacePrizeCatalog[HORSE_RACE_PRIZE_COUNT];
extern char const gText_HorseRace_PrizeExchangePrompt[];
extern char const gText_HorseRace_PrizeExchangeYes[];
extern char const gText_HorseRace_PrizeExchangeNo[];
extern char const gText_HorseRace_PrizeExchangeComeAgain[];
extern char const gText_HorseRace_PrizeExchangeTakeYourTime[];
extern char const gText_HorseRace_PrizeSelectionConfirmation[];
extern char const gText_HorseRace_PrizeExchangeLeaveConfirmation[];
extern char const gText_HorseRace_PrizeExchangeInsufficientMedals[];
// Both counters use the ten digits, three units and the medal balance caption.
enum {
    HORSE_RACE_MEDAL_UNIT = 10,
    HORSE_RACE_ODDS_UNIT,
    HORSE_RACE_GOLD_UNIT,
    HORSE_RACE_BALANCE_TITLE,
    HORSE_RACE_BALANCE_X = 8,
    HORSE_RACE_MEDALS_X = 136,
    HORSE_RACE_BALANCE_SPRITES = (HORSE_RACE_MEDALS_X - HORSE_RACE_BALANCE_X) / 16,
};

extern u16 const gHorseRacePrizeExchangeCharacterCodes[];
// One entry per gHorseRacePrizeCatalog entry. The native path distinguishes
// Article and Food values itself; the Power Berry slot retains its unused
// ITEM_ARTICLE_FLOWER_MOON_DROP placeholder because it has a dedicated branch.
extern u16 const gHorseRacePrizeItemIds[HORSE_RACE_PRIZE_COUNT];

// Both race screens read the current entry directly to preserve the result stack slot.
static inline IndexedResourceGroupResult HorseRaceSpriteGroup(IndexedResourceHandle const & handle)
{
    return handle.resource->GetGroupData(handle.resolved_resource[handle.current_entry_index].group_index);
}

struct HorseRacePrizeSpriteState {
    HorseRacePrizeSpriteState(IndexedResourceProvider * provider, u32 index)
        : resource(provider, index, 256), parameters(), sprite_initial_byte(0) {}

    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    u8 sprite_initial_byte;
};

struct HorseRaceMedalExchangeCore;

#pragma interface "horse_race_medal_exchange.hh"
struct HorseRaceMedalExchangeScene : AScene {
    HorseRaceMedalExchangeScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~HorseRaceMedalExchangeScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<HorseRaceMedalExchangeCore> core;
    SceneTransitionOwner continuation;

private:
    HorseRaceMedalExchangeScene(HorseRaceMedalExchangeScene const &);
    HorseRaceMedalExchangeScene & operator=(HorseRaceMedalExchangeScene const &);
};

struct HorseRacePrizeTextVariables : ScriptTextVariableStore {
    enum { PRIZE_NAME = 0xFF };

    virtual ~HorseRacePrizeTextVariables() {}
    virtual inline UiTextSubstitution Lookup(u32 code);
    u32 prize_index;
};

// Native glyph records are halfword aligned; the tilemap following their
// count is a complete 32-by-32 screen block.
struct PACKED ALIGN(2) HorseRacePrizeGlyph {
    i16 x;
    i16 y;
    i16 glyph_index;
    u16 priority;
};
struct HorseRaceMedalExchangeCore : HardwareContext {
    HorseRaceMedalExchangeCore(GameStateSaveImage * image);
    SceneTransitionOwner Run();
    GameStateSaveImage * save;
    u32 talk_window_mode;
    GameSceneTalkWindowOwner ui_state;
    HardwareMusicPlayerSlot music_1;
    HardwareMusicPlayerSlot music_0;
    HardwareMusicPlayerSlot music_2;
    IndexedResourceArchive arrow_archive;
    IndexedResourceArchive cursor_archive;
    HorseRacePrizeSpriteState up_arrow;
    HorseRacePrizeSpriteState down_arrow;
    HorseRacePrizeSpriteState cursor;
    ObjTileCollectionEntry glyph_tiles;
    ObjPaletteCollectionEntry glyph_palette;
    ObjTileCollectionEntry arrow_tiles;
    ObjPaletteCollectionEntry arrow_palette;
    ObjTileCollectionEntry cursor_tiles;
    ObjPaletteCollectionEntry cursor_palette;
    u16 scroll_y;
    HorseRacePrizeGlyph glyphs[48];
    i16 glyph_count;
    u16 name_tilemap[32][32];
    i32 medals;
    i16 selection;
    i16 first_visible_row;
    i16 selected_prize;
    i16 phase;
    i16 dialogue_state;
    i16 dialogue_choice;
    u8 menu_prize_ids[HORSE_RACE_PRIZE_MENU_COUNT];
    HorseRacePrizeTextVariables text_variables;
};

inline UiTextSubstitution HorseRacePrizeTextVariables::Lookup(u32 code)
{
    if (code == PRIZE_NAME)
        return UiTextSubstitution(true, FixedStr<31>(gHorseRacePrizeCatalog[prize_index].name));
    return UiTextSubstitution(false, FixedStr<31>());
}

EXTERN_C
void UpdateHorseRacePrizeDialogue(HorseRaceMedalExchangeCore * core);
void InitializeHorseRacePrizeGraphics(HorseRaceMedalExchangeCore * core);
void InitializeHorseRacePrizeCatalogGraphics(HorseRaceMedalExchangeCore * core);
void BuildHorseRacePrizeGlyphs(HorseRaceMedalExchangeCore * core);
void AppendHorseRacePrizeNumber(HorseRaceMedalExchangeCore * core, i32 x, i32 y,
    i32 priority, i32 value, i32 digits, i32 suffix);
void AppendHorseRacePrizeGlyph(HorseRaceMedalExchangeCore * core, i32 x, i32 y,
    i32 glyph, i32 priority);
void RenderHorseRacePrizeSprites(HorseRaceMedalExchangeCore * core);
EXTERN_C_END

#endif // HORSE_RACE_MEDAL_EXCHANGE_HH
