#ifndef HORSE_RACE_HH
#define HORSE_RACE_HH

#include "config.h"
#include "horse_race_data.hh"
#include "scene.hh"
#include "smart_ptr.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "resource_archive.hh"
#include "resource_handle.hh"
#include "ui_state.hh"
struct Animal;
struct Horse;

// The first four ranges are indexed by runner. Player races can override them by year.
enum HorseRaceStatRangeIndex {
    HORSE_RACE_RANGE_YEAR_2 = HORSE_RACE_RUNNER_COUNT,
    HORSE_RACE_RANGE_YEAR_4,
    HORSE_RACE_RANGE_OTHER_YEARS,
    HORSE_RACE_RANGE_COUNT,
};

// Each limit is exclusive.
struct HorseRaceStatRange
{
    u32 adequacy_minimum;
    u32 adequacy_limit;
    u32 affection_minimum;
    u32 affection_limit;
};

extern HorseRaceStatRange const gHorseRaceStatRanges[HORSE_RACE_RANGE_COUNT];

enum
{
    HORSE_RACE_PAUSED = 1 << 0,
    HORSE_RACE_PAUSE_ENABLED = 1 << 1,
    HORSE_RACE_TICKET_PRICE = 50,
    HORSE_RACE_TICKET_LIMIT = 99,
    HORSE_RACE_TICKET_CONFIRM = HORSE_RACE_RUNNER_COUNT,
    HORSE_RACE_PLAYER_NAME_ID = 0x80,
    HORSE_RACE_EMPTY_NAME_ID = 0xFF,
    HORSE_RACE_BOOST_PROBABILITY_COUNT = 4,
    HORSE_RACE_BOOST_GAP_INDEX = 1,
    HORSE_RACE_BOOST_FINAL_STRETCH_INDEX = 2,
    HORSE_RACE_BOOST_STAMINA_COST = 40,
    HORSE_RACE_BOOST_DURATION_FRAMES = 60,
    HORSE_RACE_BOOST_ANIMATION_STEP = ANIMATION_STEP_NORMAL * 3 / 2,
    HORSE_RACE_MAX_STAMINA = 255,
    HORSE_RACE_START_X = 1720 << 16,
    HORSE_RACE_FINISH_X = 184 << 16,
    HORSE_RACE_FINAL_STRETCH_X = 768 << 16,
    HORSE_RACE_BOOST_GAP = 32 << 16,
    HORSE_RACE_UNPLACED = 0xFF,
    HORSE_RACE_DUST_SLOTS_PER_RUNNER = 8,
    HORSE_RACE_DUST_SLOT_COUNT = HORSE_RACE_RUNNER_COUNT * HORSE_RACE_DUST_SLOTS_PER_RUNNER,

    ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_COUNT = 40,
    ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_WIDTH = 13,
};

// Direct-indexed fixed-width rows, not a pointer table.
extern char const gText_AnimalFestival_LivestockContestantNames[ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_COUNT][ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_WIDTH];

// Four boost probabilities per contestant, selected by position and gap.
extern u8 const gHorseRaceContestantBoostProbabilities[][HORSE_RACE_BOOST_PROBABILITY_COUNT];
#include "font_decimal.hh"

#include "horse_race_medal_exchange.hh"

extern char const gText_HorseRace_BuyTicketDeclined[];
#if defined(UNIFY_REGIONS) || defined(REGION_US)
extern char const gText_HorseRace_DeclineBet[];
extern char const gText_HorseRace_AcceptBet[];
#endif
extern char const gText_HorseRace_Yes[];
extern char const gText_HorseRace_No[];
extern char const gText_HorseRace_ComeAgain[];
extern char const gText_HorseRace_TakeYourTime[];
extern char const gText_HorseRace_TicketPurchaseConfirmation[];
extern char const gText_HorseRace_TicketPurchaseApproval[];
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
extern char const gText_HorseRace_TicketPurchaseApproval_2[];
#endif
extern char const gText_HorseRace_ChangeMind[];
extern char const gText_HorseRace_ExplanationQuestion[];
extern char const gText_HorseRace_ExplanationBasics[];
extern char const gText_HorseRace_ExplanationGreenStamina[];
extern char const gText_HorseRace_ExplanationYellowStamina[];
extern char const gText_HorseRace_ExplanationRedStamina[];
extern char const gText_HorseRace_ExplanationStaminaRecovery[];
extern char const gText_HorseRace_ExplanationUnderstoodQuestion[];
extern char const gText_HorseRace_ExplanationUnderstood[];
extern char const gText_HorseRace_ExplanationRepeat[];
extern char const gText_HorseRace_StartRace[];
extern char const gText_HorseRace_RaceStartAnnouncement[];
extern char const gText_HorseRace_RaceResults[];
extern char const gText_HorseRace_RacePayouts[];
extern char const gText_HorseRace_MedalExchangeExplanation[];
// This ticket-rendering path reads one encoded glyph value at a time rather
// than a normal NUL-terminated text byte stream.
extern u16 const gHorseRaceTicketCharacterCodes[];

enum HorseRaceTicketLayout {
    HORSE_RACE_TICKET_NAME_TILE = 0x140,
    HORSE_RACE_TICKET_TITLE_TILE = 0x200,
};

// The icon follows the digit, unit and balance glyphs in OBJ tile memory.
#define HORSE_RACE_TICKET_ICON_INDEX (static_cast<i32>(ARRAY_COUNT(gHorseRaceTicketCharacterCodes)))

extern char const gText_HorseRace_TicketPurchaseTitle[];
extern char const gText_HorseRace_TicketPurchaseConfirm[];
extern char const gText_HorseRace_TicketPurchaseMedalsToWin[];
extern char const gText_HorseRace_TicketControls_DPadUpDown[];
extern char const gText_HorseRace_TicketControls_SelectHorse[];
extern char const gText_HorseRace_TicketControls_DPadLeftRight[];
extern char const gText_HorseRace_TicketControls_ChangeQuantity[];
extern char const gText_HorseRace_TicketControls_LRButtons[];
extern char const gText_HorseRace_TicketControls_ChangeQuantityByTen[];
extern char const gText_HorseRace_TicketControls_ChangeQuantityByTen_2[];
extern char const gText_HorseRace_TicketControls_MoveCursorToConfirm[];
extern char const gText_HorseRace_TicketControls_Buy[];
extern char const gText_HorseRace_TicketControls_Cancel[];

extern char const * const gHorseRaceTicketControls[];

struct UiStateOwner;

struct GameStateSaveImage;

// The race uses eighteen 0x38-byte records; the exchange uses three
// 0x34-byte records. They have distinct native trailing fields.
struct HorseRaceSpriteState {
    HorseRaceSpriteState(IndexedResourceProvider * provider, u32 index)
        : resource(provider, index, 256), parameters(), sprite_initial_byte(0) {}

    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    IndexedResourceUpdateResult update_result;
    u8 sprite_initial_byte;
};

// These entries start empty; the enclosing contestant setup allocates them.
struct HorseRaceContestantPaletteEntry : ObjPaletteCollectionEntry {
    HorseRaceContestantPaletteEntry() : ObjPaletteCollectionEntry(false) {}
};

struct HorseRaceContestantTiles {
    HorseRaceContestantTiles();

    ObjTileCollectionEntry tiles;
    HorseRaceContestantPaletteEntry palettes[2];
};

inline HorseRaceContestantTiles::HorseRaceContestantTiles()
    : tiles(5)
{
    for (u32 index = 0; index < 2; ++index)
        palettes[index].Reset();
}

// The four runners share 32 dust positions, with eight ring entries per lane.
// The native initializer updates the two signed 16-bit coordinate fields separately.
typedef i16 HorseRaceDustPoint[2];
enum HorseRaceDustCoordinate { HORSE_RACE_DUST_X, HORSE_RACE_DUST_Y };

enum HorseRacePhase {
    HORSE_RACE_PHASE_TICKET_FADE_IN = 0,
    HORSE_RACE_PHASE_SELECT_TICKETS = 1,
    HORSE_RACE_PHASE_CONFIRM_CANCEL = 2,
    HORSE_RACE_PHASE_CANCEL_ACCEPTED = 3,
    HORSE_RACE_PHASE_CANCEL_DECLINED = 4,
    HORSE_RACE_PHASE_START_CANCEL_FADE = 5,
    HORSE_RACE_PHASE_WAIT_CANCEL_FADE = 6,
    HORSE_RACE_PHASE_CONFIRM_PURCHASE = 7,
    HORSE_RACE_PHASE_PURCHASE_ACCEPTED = 8,
    HORSE_RACE_PHASE_PURCHASE_DECLINED = 9,
    HORSE_RACE_PHASE_START_PURCHASE_FADE = 10,
    HORSE_RACE_PHASE_PAY_FOR_TICKETS = 11,
    HORSE_RACE_PHASE_TRACK_FADE_IN = 13,
    HORSE_RACE_PHASE_OFFER_EXPLANATION = 14,
    HORSE_RACE_PHASE_EXPLAIN_BASICS = 15,
    HORSE_RACE_PHASE_EXPLAIN_GREEN_STAMINA = 16,
    HORSE_RACE_PHASE_EXPLAIN_YELLOW_STAMINA = 17,
    HORSE_RACE_PHASE_EXPLAIN_RED_STAMINA = 18,
    HORSE_RACE_PHASE_EXPLAIN_RECOVERY = 19,
    HORSE_RACE_PHASE_CONFIRM_EXPLANATION = 20,
    HORSE_RACE_PHASE_READY_TO_RACE = 21,
    HORSE_RACE_PHASE_ANNOUNCE_START = 22,
    HORSE_RACE_PHASE_COUNTDOWN = 23,
    HORSE_RACE_PHASE_RUNNING = 24,
    HORSE_RACE_PHASE_FINISH_DELAY = 25,
    HORSE_RACE_PHASE_SHOW_RESULTS = 26,
    HORSE_RACE_PHASE_START_TRACK_FADE = 27,
    HORSE_RACE_PHASE_WAIT_TRACK_FADE = 28,
    HORSE_RACE_PHASE_PAYOUT_FADE_IN = 29,
    HORSE_RACE_PHASE_ANNOUNCE_PAYOUT = 30,
    HORSE_RACE_PHASE_AWARD_MEDALS = 31,
    HORSE_RACE_PHASE_PREPARE_EXCHANGE = 32,
    HORSE_RACE_PHASE_EXPLAIN_EXCHANGE = 33,
    HORSE_RACE_PHASE_START_EXIT_FADE = 34,
    HORSE_RACE_PHASE_WAIT_EXIT_FADE = 35,
    HORSE_RACE_PHASE_DONE = 36,
};

enum HorseRaceBoostPhase {
    HORSE_RACE_BOOST_IDLE = 0,
    HORSE_RACE_BOOST_START = 1,
    HORSE_RACE_BOOST_ACCELERATING = 2,
    HORSE_RACE_BOOST_CRUISING = 3,
    HORSE_RACE_BOOST_DECELERATING = 4,
};

struct HorseRaceGlyph {
    i16 x;
    i16 y;
    i16 glyph_index;
    u16 priority;
} PACKED ALIGN(2);

// Race positions and velocities are signed 16.16 fixed-point values.
// The four probability bytes are selected by distance and the gap ahead.
struct HorseRaceRunner {
    i32 normal_speed;
    i32 boosted_speed;
    i32 acceleration;
    i32 deceleration;
    i32 speed;
    i32 x_fixed;
    i16 timer;
    i16 stamina;
    u8 stamina_recovery_ticks;
    u8 adequacy;
    u8 affection;
    u8 finishing_place;
    u16 contestant_name_id;
    u16 boost_phase;
    u8 boost_probabilities[HORSE_RACE_BOOST_PROBABILITY_COUNT];
    i16 odds;
    i16 ticket_count;
};

struct HorseRaceCore;

extern "C" void PrepareHorseRaceEntries(HorseRaceSaveData *, bool, u32);
extern "C" void AdvanceHorseRaceRound(HorseRaceSaveData *, u32);
extern "C" bool AreHorseRacesComplete(HorseRaceSaveData *);
extern "C" void GenerateHorseRaceRoundEntries(HorseRaceSaveData *, u32);
extern "C" void InitializeHorseRaceTicketGraphics(HorseRaceCore *);
extern "C" void RenderHorseRaceTicketPurchaseScreen(HorseRaceCore *, i32);
extern "C" void LoadHorseRaceTicketControls(HorseRaceCore *);
extern "C" void BuildHorseRaceTicketGlyphs(HorseRaceCore *, i32);
extern "C" void AppendHorseRaceNumber(HorseRaceCore *, i32, i32, u32, i32, i32, i32);
extern "C" void AppendHorseRaceGlyph(HorseRaceCore *, i32, i32, i32, u32);
extern "C" void RenderHorseRaceTicketSprites(HorseRaceCore *);
extern "C" void InitializeHorseRaceBackground(HorseRaceCore *);
extern "C" void UpdateHorseRaceBackground(HorseRaceCore *);
extern "C" void LoadHorseRaceSpriteResources(HorseRaceCore *);
extern "C" void RenderHorseRaceSprites(HorseRaceCore *);
extern "C" void DrawHorseRaceContestantSprites(HorseRaceCore *, HardwareSpriteOamRecord const *,
    u32, IndexedResourceSpriteParameters const *, HorseRaceContestantTiles *);
extern "C" i32 UpdateHorseRaceRunners(HorseRaceCore *);

extern "C" i32 AdjustHorseRaceTicketQuantity(HorseRaceCore * core, i32 delta);
extern "C" void UpdateHorseRaceDialogue(HorseRaceCore * core);
extern "C" void InitializeHorseRaceRunners(HorseRaceCore * core);

#pragma interface "horse_race.hh"
struct HorseRaceScene : AScene {
    HorseRaceScene(SceneTransitionOwner next, GameStateSaveImage * image, bool compete);
    virtual ~HorseRaceScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<HorseRaceCore> core;
    SceneTransitionOwner continuation;

private:
    HorseRaceScene(HorseRaceScene const &);
    HorseRaceScene & operator=(HorseRaceScene const &);
};

// FA is the one-based round number, FB the player's horse name, and FC-FF the four
// selected contestant names. Index 0x80 selects the player's horse name.
struct HorseRaceTextVariables : ScriptTextVariableStore {
    enum Code {
        ROUND_NUMBER = 0xFA,
        PLAYER_HORSE_NAME = 0xFB,
        CONTESTANT_NAME_1 = 0xFC,
        CONTESTANT_NAME_2 = 0xFD,
        CONTESTANT_NAME_3 = 0xFE,
        CONTESTANT_NAME_4 = 0xFF,
    };

    virtual ~HorseRaceTextVariables() {}
    virtual UiTextSubstitution Lookup(u32 code);
    u32 contestant_name_ids[HORSE_RACE_RUNNER_COUNT];
    i32 round_number;
    char const * player_horse_name;
};

struct HorseRaceCore : HardwareContext {
    HorseRaceCore(GameStateSaveImage * image, bool compete);
    SceneTransitionOwner Run();
    GameStateSaveImage * save;
    u32 talk_window_mode;
    GameSceneTalkWindowOwner ui_state;
    HardwareMusicPlayerSlot music_1;
    HardwareMusicPlayerSlot music_0;
    HardwareMusicPlayerSlot music_2;
    IndexedResourceArchive lane_marker_archive;
    IndexedResourceArchive track_dust_archive;
    IndexedResourceArchive stamina_archive;
    IndexedResourceArchive ticket_marker_archive;
    IndexedResourceArchive pause_banner_archive;
    IndexedResourceArchive runner_dust_archive;
    IndexedResourceArchive boost_overlay_archive;
    IndexedResourceArchive cursor_archive;
    IndexedResourceArchive actor_archive;
    HorseRaceSpriteState lane_marker;
    HorseRaceSpriteState runner_sprite_1;
    HorseRaceSpriteState runner_sprite_2;
    HorseRaceSpriteState runner_sprite_3;
    HorseRaceSpriteState runner_sprite_4;
    HorseRaceSpriteState player_runner_sprite;
    HorseRaceSpriteState stamina_indicator;
    HorseRaceSpriteState ticket_entry_marker;
    HorseRaceSpriteState runner_effect_1;
    HorseRaceSpriteState runner_effect_2;
    HorseRaceSpriteState runner_effect_3;
    HorseRaceSpriteState runner_effect_4;
    HorseRaceSpriteState boost_overlay_1;
    HorseRaceSpriteState boost_overlay_2;
    HorseRaceSpriteState boost_overlay_3;
    HorseRaceSpriteState boost_overlay_4;
    HorseRaceSpriteState ticket_cursor;
    HorseRaceSpriteState runner_shadow_sprite;
    ObjTileCollectionEntry lane_marker_tiles;
    ObjPaletteCollectionEntry lane_marker_palette;
    ObjTileCollectionEntry track_dust_tiles;
    ObjPaletteCollectionEntry dust_and_shadow_palette;
    ObjTileCollectionEntry stamina_indicator_tiles;
    ObjPaletteCollectionEntry stamina_indicator_palette;
    ObjTileCollectionEntry pause_banner_tiles;
    ObjPaletteCollectionEntry pause_banner_palette;
    ObjTileCollectionEntry ticket_entry_marker_tiles;
    ObjPaletteCollectionEntry ticket_entry_marker_palette;
    ObjTileCollectionEntry ticket_glyph_tiles;
    ObjPaletteCollectionEntry ticket_glyph_palette;
    ObjPaletteCollectionEntry ticket_icon_palette;
    ObjTileCollectionEntry runner_dust_tiles;
    ObjTileCollectionEntry boost_overlay_tiles;
    ObjPaletteCollectionEntry runner_effect_palette;
    ObjTileCollectionEntry ticket_cursor_tiles;
    ObjPaletteCollectionEntry ticket_cursor_palette;
    ObjTileCollectionEntry runner_shadow_tiles;
    HorseRaceContestantTiles contestant_tiles[HORSE_RACE_RUNNER_COUNT];
    HorseRaceDustPoint dust_points[HORSE_RACE_DUST_SLOT_COUNT];
#if defined(LANGUAGE_JP)
    HorseRaceGlyph glyphs[48];
#elif defined(LANGUAGE_US)
    HorseRaceGlyph glyphs[148];
#endif
    i16 glyph_count;
    u16 runner_effect_tile_offsets[HORSE_RACE_RUNNER_COUNT];
    u16 runner_overlay_tile_offsets[HORSE_RACE_RUNNER_COUNT];
    // The ticket screen and the race background reuse this same work area.
    // Race unpack destinations are 0x100 bytes apart; readers can span those
    // destinations, so they are not independent 0x100-byte array objects.
    union PACKED ALIGN(2) {
        u16 ticket[32][32];
        u16 race[32 * 32];
    } background_tilemap;
    u16 background_x[3];
    u16 previous_background_x[3];
    i16 background_column[3];
    i16 finish_count;
    i16 finishing_order[HORSE_RACE_RUNNER_COUNT];
    i16 timer;
    i16 player_stamina_level;
    i16 selected_ticket;
    u16 race_unknown_after_selected_ticket;
    u8 player_competes_this_round;
    u32 money;
    u32 money_after_tickets;
    i32 medals;
    i16 round;
    i16 payout_remaining;
    i16 total_tickets;
    i16 payout_delay;
    i16 phase;
    bool showing_controls;
    u8 pause_flags;
    bool compete;
    u8 dialogue_state;
    u8 dialogue_choice;
    HorseRaceRunner runners[HORSE_RACE_RUNNER_COUNT];
    Horse * player_horse;
    HorseRaceTextVariables text_variables;
};

extern "C" {
extern u8 const gUiThreeLayerBackgroundTilemap0[];
extern u8 const gUiThreeLayerBackgroundTilemap1[];
extern u8 const gUiThreeLayerBackgroundTilemap2[];
extern u8 const gUiThreeLayerBackgroundTilemap3[];
extern u8 const gUiThreeLayerBackgroundTiles[];
extern u16 const gUiThreeLayerBackgroundPalette[];
}

#endif
