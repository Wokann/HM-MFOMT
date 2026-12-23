#ifndef ANIMAL_FESTIVAL_SELECTION_HH
#define ANIMAL_FESTIVAL_SELECTION_HH

#include "config.h"
#include "scene.hh"
#include "constants/festivals.h"

#include "prelude.h"

extern char const gText_AnimalStatusScreen_Unavailable[];
extern u16 const gAnimalStatusScreenDigitGlyphs[];
extern char const gText_AnimalStatusScreen_Healthy[];
extern char const gText_AnimalStatusScreen_Unhappy[];
extern char const gText_AnimalStatusScreen_Sick[];
extern char const gText_AnimalStatusScreen_Spring[];
extern char const gText_AnimalStatusScreen_Summer[];
extern char const gText_AnimalStatusScreen_Autumn[];
extern char const gText_AnimalStatusScreen_Winter[];
extern char const gText_AnimalStatusScreen_Age[];
extern char const gText_AnimalStatusScreen_Day[];

extern char const gText_AnimalContest_ChickenConfirmation[];
extern char const gText_AnimalContest_Yes[];
extern char const gText_AnimalContest_No[];
extern char const gText_AnimalContest_CowConfirmation[];
extern char const gText_AnimalContest_SheepConfirmation[];
extern char const gText_AnimalContest_BabyChickIneligible[];
extern char const gText_AnimalContest_AdultCowIneligible[];
extern char const gText_AnimalContest_AdultSheepIneligible[];
extern char const gText_AnimalContest_SickChickenIneligible[];
extern char const gText_AnimalContest_SickCowIneligible[];
extern char const gText_AnimalContest_SickSheepIneligible[];
extern char const gText_AnimalContest_PregnantCowIneligible[];
extern char const gText_AnimalContest_PregnantSheepIneligible[];
extern char const gText_AnimalContest_ShornSheepIneligible[];
extern char const gText_AnimalContest_ChickenSelectionPrompt[];
extern char const gText_AnimalContest_CowSelectionPrompt[];
extern char const gText_AnimalContest_SheepSelectionPrompt[];
extern char const gText_AnimalContest_ChickenEntryDeclinedResponse[];
extern char const gText_AnimalContest_LivestockEntryDeclinedResponse[];

extern char const gText_AnimalContest_ChickenEntryAccepted[];
extern char const gText_AnimalContest_ChickenEntryDeclinedQuestion[];
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
extern char const gText_AnimalContest_CowEntryAccepted[];
extern char const gText_AnimalContest_SheepEntryAccepted[];
extern char const gText_AnimalContest_LivestockEntryDeclinedQuestion[];
#endif

struct GameStateSaveImage;
#include "hardware_context.hh"
#include "smart_ptr.hh"

#include "scroll_state.hh"
#include "hardware_sound.hh"
#include "resource_archive.hh"
#include "resource_handle.hh"
#include "obj_tile_collection.hh"
#include "obj_palette_pool.hh"
#include "ui_state.hh"
#include "ui_text_rows.hh"

template <typename T, u32 Capacity>
struct FestivalSelectionRecords {
    FestivalSelectionRecords() : count(0) {}
    T * Begin() { return storage; }
    T * End() { return storage + count; }
    ~FestivalSelectionRecords()
    {
        destroy_ptrs(Begin(), End());
    }
    u32 count;
    T storage[Capacity];
};

// Portrait rows are positioned in scroll-space pixels and submitted as OBJ.
struct FestivalSelectionPortraitRow {
    i16 y;
    i32 x;
    u8 const * tiles;
    u16 const * palette;
};

// Names upload their tiles to BG VRAM when their row is in range.
struct FestivalSelectionNameRow {
    i16 y;
    u32 const * tiles;
    void * destination;
};

struct FestivalSelectionSprite {
    FestivalSelectionSprite(IndexedResourceProvider * provider, u32 index)
        : x(0), y(0), resource(provider, index, 256), parameters(), visible(0) {}
    i16 x;
    i16 y;
    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    u8 visible;
};

// Up and down select one of three visible rows at these screen Y positions.
struct FestivalSelectionCursorRow {
    enum Position { TOP = 24, MIDDLE = 72, BOTTOM = 120 };
    explicit FestivalSelectionCursorRow(Position initial) : position(initial) {}
    i32 position;
};

struct FestivalSelectionCursor {
    explicit FestivalSelectionCursor(IndexedResourceProvider * provider)
        : x(12), row(FestivalSelectionCursorRow::TOP), resource(provider, 0, 256), parameters(), visible(1),
          scroll_frames(0) {}
    u16 x;
    FestivalSelectionCursorRow row;
    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    u8 visible;
    i32 scroll_frames;
};

// The native selection keeps the requested kind even when no animal is chosen.
struct FestivalAnimalSelectionResult {
    FestivalAnimalSelectionResult() : kind(FESTIVAL_ANIMAL_CHICKEN), animal_index(-1) {}
    i32 kind;
    i32 animal_index; // -1 means the selection was cancelled.
};

// The list stores the original coop or barn slot for each displayed animal.
struct FestivalSelectionAnimalSlots {
    FestivalSelectionAnimalSlots() : count(0) {}
    u32 count;
    u32 slots[16];
};

enum FestivalSelectionLayout {
#if defined(LANGUAGE_JP)
    FESTIVAL_SELECTION_CONDITION_WIDTH = 6,
    FESTIVAL_SELECTION_SEASON_WIDTH = 2,
    FESTIVAL_SELECTION_DIGIT_WIDTH = 2,
#elif defined(LANGUAGE_US)
    FESTIVAL_SELECTION_CONDITION_WIDTH = 8,
    FESTIVAL_SELECTION_SEASON_WIDTH = 6,
    FESTIVAL_SELECTION_DIGIT_WIDTH = 1,
#endif
    FESTIVAL_SELECTION_DIGIT_TILE = 160,
    FESTIVAL_SELECTION_NAME_TILE = 256,
    FESTIVAL_SELECTION_ROW_HEIGHT = 6,
    FESTIVAL_SELECTION_ROW_HEIGHT_PIXELS = FESTIVAL_SELECTION_ROW_HEIGHT * 8,
    FESTIVAL_SELECTION_SCROLL_STEP = 4,
    FESTIVAL_SELECTION_SCROLL_FRAMES = FESTIVAL_SELECTION_ROW_HEIGHT_PIXELS / FESTIVAL_SELECTION_SCROLL_STEP,
};

enum FestivalSelectionAnswer {
    FESTIVAL_SELECTION_YES = 1,
    FESTIVAL_SELECTION_NO = 2,
};

enum FestivalSelectionEligibility {
    FESTIVAL_SELECTION_UNCHECKED,
    FESTIVAL_SELECTION_ELIGIBLE,
    FESTIVAL_SELECTION_TOO_YOUNG,
    FESTIVAL_SELECTION_SICK,
    FESTIVAL_SELECTION_PREGNANT,
    FESTIVAL_SELECTION_SHEARED,
};

enum FestivalSelectionPhase {
    FESTIVAL_SELECTION_BROWSE,
    FESTIVAL_SELECTION_SHOW_ELIGIBILITY,
    FESTIVAL_SELECTION_DISMISS_INELIGIBLE,
    FESTIVAL_SELECTION_CONFIRM_ANIMAL,
    FESTIVAL_SELECTION_ASK_TO_CANCEL,
    FESTIVAL_SELECTION_CONFIRM_CANCEL,
    FESTIVAL_SELECTION_DISMISS_RETRY,
    FESTIVAL_SELECTION_FINISH_CANCELLED,
    FESTIVAL_SELECTION_FINISH_ACCEPTED,
    FESTIVAL_SELECTION_FADING_OUT,
};

struct FestivalSelectionRowPalette : ObjPaletteCollectionEntry {
    FestivalSelectionRowPalette() : ObjPaletteCollectionEntry(false) {}
};

#pragma interface "animal_festival_selection.hh"

struct FestivalAnimalSelectionCore;

struct FestivalAnimalSelectionScene : AScene {
    FestivalAnimalSelectionScene(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 kind);
    virtual ~FestivalAnimalSelectionScene();
    virtual SceneTransitionOwner Run();
    FestivalAnimalSelectionResult GetSelectionResult() const;
    SmartPtr<FestivalAnimalSelectionCore> core;
};

// Only constructed ranges and owned resources participate in destruction.
struct FestivalAnimalSelectionCore : HardwareContext {
    FestivalAnimalSelectionCore(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 kind);
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 kind;
    FestivalAnimalSelectionResult result;
    SmartPtr<ScrollState> scroll;
    i16 scroll_position;
    IndexedResourceArchive arrow_archive;
    IndexedResourceArchive cursor_archive;
    FestivalSelectionSprite up_arrow;
    FestivalSelectionSprite down_arrow;
    FestivalSelectionCursor cursor;
    UiStateOwner ui;
    FestivalSelectionEligibility eligibility;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<6> healthy_label;
    UiTextTileBuffer<6> unhappy_label;
    UiTextTileBuffer<6> sick_label;
    UiTextTileBuffer<2> spring_label;
    UiTextTileBuffer<2> summer_label;
    UiTextTileBuffer<2> autumn_label;
    UiTextTileBuffer<2> winter_label;
    UiTextTileBuffer<2> age_label;
    UiTextTileBuffer<2> day_label;
#elif defined(LANGUAGE_US)
    UiTextTileBuffer<8> healthy_label;
    UiTextTileBuffer<8> unhappy_label;
    UiTextTileBuffer<8> sick_label;
    UiTextTileBuffer<2> age_label;
    UiTextTileBuffer<2> day_label;
    UiTextTileBuffer<6> spring_label;
    UiTextTileBuffer<6> summer_label;
    UiTextTileBuffer<6> autumn_label;
    UiTextTileBuffer<6> winter_label;
#endif
    UiTextTileBuffer<12> name_tiles[16];
    FestivalSelectionRecords<FestivalSelectionPortraitRow, 16> portrait_rows;
    FestivalSelectionRecords<FestivalSelectionNameRow, 16> name_rows;
    FestivalSelectionAnimalSlots animal_slots;
    u32 selected_row;
    ObjTileCollectionEntry cursor_tiles;
    ObjPaletteCollectionEntry cursor_palette;
    ObjTileCollectionEntry arrow_tiles;
    ObjPaletteCollectionEntry arrow_palette;
    ObjTileCollectionEntry row_tiles[10];
    FestivalSelectionRowPalette row_palettes[10];
    HardwareMusicPlayerSlot music;
    FestivalSelectionPhase phase;
};

#endif // ANIMAL_FESTIVAL_SELECTION_HH
