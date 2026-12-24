#ifndef FRISBEE_CORE_HH
#define FRISBEE_CORE_HH

#include "scene.hh"
#include "animal_festival_ranking.hh"
#include "graphics/minigame_frisbee_interface_layout.h"

#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "resource_archive.hh"
#include "resource_handle.hh"
#include "ui_state.hh"
#include "smart_ptr.hh"
#include "item.hh"

enum {
    FRISBEE_DISTANCE_PRACTICE = 1,
    FRISBEE_DISTANCE_FIRST_THROW = 2,
    FRISBEE_DISTANCE_SECOND_THROW = 4,
    FRISBEE_DISTANCE_ALL = FRISBEE_DISTANCE_PRACTICE | FRISBEE_DISTANCE_FIRST_THROW | FRISBEE_DISTANCE_SECOND_THROW,
};

enum {
    FRISBEE_GAUGE_TOP_Y = 48,
    FRISBEE_GAUGE_BOTTOM_Y = 143,
    FRISBEE_CURSOR_BAND_HEIGHT = 8,
    FRISBEE_CURSOR_BAND_COUNT = (FRISBEE_GAUGE_BOTTOM_Y - FRISBEE_GAUGE_TOP_Y + 1) / FRISBEE_CURSOR_BAND_HEIGHT,
    FRISBEE_SKILL_BAND_COUNT = FRISBEE_GAUGE_TIER_COUNT + 1, // Includes zero skill.
    FRISBEE_AFFECTION_BAND_WIDTH = 50,
    FRISBEE_AFFECTION_BAND_COUNT = 5,
    FRISBEE_PRACTICE_THROW_CAP = 5,
};

enum FrisbeeRoundBanner {
    FRISBEE_ROUND_BANNER_NONE,
    FRISBEE_ROUND_BANNER_START,
    FRISBEE_ROUND_BANNER_MISS,
    FRISBEE_ROUND_BANNER_GOOD
};

enum FrisbeeDialoguePhase {
    FRISBEE_DIALOGUE_REQUEST_WINDOW = 0,
    FRISBEE_DIALOGUE_CLOSE_WINDOW = 1,
    FRISBEE_DIALOGUE_FINISHED = 2,
    FRISBEE_DIALOGUE_QUEUE_MESSAGE = 3,
    FRISBEE_DIALOGUE_WAIT_FOR_CHOICE = 4,
    FRISBEE_DIALOGUE_MESSAGE_COMPLETE = 5
};

enum FrisbeeRoundPhase {
    FRISBEE_ROUND_OPEN = 0,
    FRISBEE_ROUND_WAIT_FOR_INITIAL_FADE = 1,
    FRISBEE_ROUND_ASK_FOR_EXPLANATION = 2,
    FRISBEE_ROUND_DESCRIBE_TIMING = 3,
    FRISBEE_ROUND_DEMONSTRATE_GAUGE = 4,
    FRISBEE_ROUND_DESCRIBE_GREEN_ZONE = 5,
    FRISBEE_ROUND_DESCRIBE_RED_ZONE = 6,
    FRISBEE_ROUND_DESCRIBE_PRACTICE = 7,
    FRISBEE_ROUND_DESCRIBE_TOURNAMENT = 8,
    FRISBEE_ROUND_REPEAT_EXPLANATION = 9,
    FRISBEE_ROUND_RESTART = 10,
    FRISBEE_ROUND_WAIT_FOR_RESTART_FADE = 11,
    FRISBEE_ROUND_START_COUNTDOWN = 12,
    FRISBEE_ROUND_HIDE_START_BANNER = 13,
    FRISBEE_ROUND_AIM = 14,
    FRISBEE_ROUND_THROW_ACTIVE = 16,
    FRISBEE_ROUND_HOLD_GOOD_BANNER = 17,
    FRISBEE_ROUND_HOLD_DISTANCE = 18,
    FRISBEE_ROUND_HOLD_MISS_BANNER = 19,
    FRISBEE_ROUND_FOUND_ITEM = 20,
    FRISBEE_ROUND_FOUND_NOTHING = 21,
    FRISBEE_ROUND_RECORD_THROW = 22,
    FRISBEE_ROUND_ASK_TO_PLAY_AGAIN = 23,
    FRISBEE_ROUND_ANNOUNCE_NEXT_THROW = 24,
    FRISBEE_ROUND_ANNOUNCE_TOURNAMENT_END = 25,
    FRISBEE_ROUND_ANNOUNCE_DOG_REFUSAL = 26,
    FRISBEE_ROUND_CLOSE = 27,
    FRISBEE_ROUND_WAIT_FOR_FINAL_FADE = 28,
};

enum FrisbeeRunState {
    FRISBEE_RUN_FINISH = 0,
    FRISBEE_RUN_RESTART_AFTER_EXPLANATION = 1,
    FRISBEE_RUN_RESTART_EXPLANATION = 2,
};

enum {
    FRISBEE_ROUND_PAUSED = 1,
    FRISBEE_ROUND_PAUSE_AVAILABLE = 2,
    FRISBEE_ROUND_PAUSE_MASK = FRISBEE_ROUND_PAUSED | FRISBEE_ROUND_PAUSE_AVAILABLE,
    FRISBEE_COURSE_FRAMES_PER_BACKGROUND = 20,
};

enum FrisbeeRoundActionPhase {
    FRISBEE_ACTION_LOAD_IDLE = 0,
    FRISBEE_ACTION_HOLD_IDLE = 1,
    FRISBEE_ACTION_READY = 2,
    FRISBEE_ACTION_START_GAUGE = 4,
    FRISBEE_ACTION_SWEEP_GAUGE = 5,
    FRISBEE_ACTION_WAIT_FOR_WINDUP = 7,
    FRISBEE_ACTION_RELEASE = 8,
    FRISBEE_ACTION_FOLLOW_THROUGH = 9,
};

enum FrisbeeDiscPhase {
    FRISBEE_DISC_REST = 0,
    FRISBEE_DISC_FLYING = 1,
    FRISBEE_DISC_CARRIED = 2,
};

enum FrisbeeDogActionPhase {
    FRISBEE_DOG_WAIT_FOR_THROW = 0,
    FRISBEE_DOG_WAIT_FOR_DISC = 1,
    FRISBEE_DOG_CHASE_TO_CATCH = 2,
    FRISBEE_DOG_CARRY_DISC = 3,
    FRISBEE_DOG_FINISH = 4,
    FRISBEE_DOG_APPROACH_JUMP = 5,
    FRISBEE_DOG_JUMP = 6,
    FRISBEE_DOG_RUN_TO_COURSE_END = 7,
    FRISBEE_DOG_WAIT_FOR_REACTION = 8,
    FRISBEE_DOG_HOLD_IDLE = 9,
    FRISBEE_DOG_CHASE_TO_MISS = 10,
    FRISBEE_DOG_SLOW_AFTER_MISS = 11,
    FRISBEE_DOG_HOLD_MISS = 12,
    FRISBEE_DOG_WAIT_FOR_LANDING = 13,
    FRISBEE_DOG_SHOW_SEARCH_CUE = 14,
    FRISBEE_DOG_WAIT_TO_SEARCH = 15,
    FRISBEE_DOG_SEARCH = 16,
    FRISBEE_DOG_SHOW_SEARCH_RESULT = 17,
};

enum FrisbeeThrowOutcome {
    FRISBEE_THROW_NONE = 0,
    FRISBEE_THROW_RUNNING_CATCH = 1,
    FRISBEE_THROW_JUMP_CATCH = 2,
    FRISBEE_THROW_RUNNING_MISS = 3,
    FRISBEE_THROW_JUMP_MISS = 4,
    FRISBEE_THROW_RUN_PAST = 5,
    FRISBEE_THROW_REFUSED = 6,
    FRISBEE_THROW_MINIMUM_POWER = 7,
    FRISBEE_THROW_SEARCH = 8,
    FRISBEE_THROW_SEARCH_EMPTY = 9,
};

enum FrisbeePassedRoll {
    FRISBEE_PASS_NO_ACTION = 0,
    FRISBEE_PASS_RUN = 1,
    FRISBEE_PASS_JUMP = 2,
    FRISBEE_PASS_RUN_OR_JUMP = 3,
};

enum FrisbeeFailedRoll {
    FRISBEE_FAIL_RUN = 1,
    FRISBEE_FAIL_RUN_PAST = 2,
    FRISBEE_FAIL_RUN_OR_JUMP = 3,
};

// Native throw results indexed by the gauge and the dog's saved values.
extern u8 const gFrisbeePracticeRefusalChance[FRISBEE_AFFECTION_BAND_COUNT][FRISBEE_PRACTICE_THROW_CAP + 1];
extern u8 const gFrisbeeThrowFailedRollOutcomes[FRISBEE_CURSOR_BAND_COUNT][FRISBEE_SKILL_BAND_COUNT];
extern u8 const gFrisbeeThrowPassedRollOutcomes[FRISBEE_CURSOR_BAND_COUNT][FRISBEE_SKILL_BAND_COUNT];
extern u16 const gFrisbeeContestMarkerAnimations[];
extern u8 const gAnimalFestivalRewardChanceWeights[];
extern u32 const gAnimalFestivalRewardArticleIds[];

// Compressed background streams and the native palette bank source.
extern u8 const gFrisbeeBackgroundTilemap[];
extern u8 const gFrisbeeOverlayTilemap[];
extern u8 const gFrisbeeOverlayTopTilemap[];
extern u8 const gBeachBackgroundTiles[];
extern u16 const gFrisbeeBackgroundPalettes[];
extern u8 const gFrisbeeBackgroundAnimationTiles[];

// Static UI text used by the Frisbee practice and tournament flow.
extern char const gText_Frisbee_ExplanationQuestion[];
extern char const gText_Frisbee_Yes[];
extern char const gText_Frisbee_No[];
extern char const gText_Frisbee_ExplanationCursorTiming[];
extern char const gText_Frisbee_ExplanationGreenZone[];
extern char const gText_Frisbee_ExplanationRedZone[];
extern char const gText_Frisbee_ExplanationPractice[];
extern char const gText_Frisbee_ExplanationTournament[];
extern char const gText_Frisbee_ExplainAgain[];
extern char const gText_Frisbee_ThrowAgain[];
extern char const gText_Frisbee_TournamentFinished[];
extern char const gText_Frisbee_PlayAgain[];
extern char const gText_Frisbee_DogNoLongerWantsToPlay[];
extern char const gText_Frisbee_FoundItem[];
extern char const gText_Frisbee_FoundNothing[];

struct GameStateSaveImage;

// FF substitutes the Article found by the dog. The native variable store
// owns the 16-bit item ID; the returned substitution is limited to 31 bytes.
#pragma interface "frisbee.hh"
struct FrisbeeTextVariables : ScriptTextVariableStore {
    enum { ARTICLE_NAME = 0xFF };

    inline FrisbeeTextVariables();
    virtual ~FrisbeeTextVariables() {}
    virtual UiTextSubstitution Lookup(u32 code);
    u16 article_id;
};

struct FrisbeeSpriteState {
    inline FrisbeeSpriteState(IndexedResourceProvider * provider, u32 index);
    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    IndexedResourceUpdateResult animation_update;
    u8 visible;
};

struct FrisbeeSpriteTiles {
    inline FrisbeeSpriteTiles();
    ObjTileCollectionEntry tiles;
    ObjPaletteCollectionEntry palette;
};

// Each bank starts empty; the paired owner allocates them after construction.
struct FrisbeePaletteSlot : ObjPaletteCollectionEntry {
    inline FrisbeePaletteSlot();
};

struct FrisbeePalettePairTiles {
    inline FrisbeePalettePairTiles();
    ObjTileCollectionEntry tiles;
    FrisbeePaletteSlot palettes[2];
};

// Sixteen contest sprites: horizontal course position and resource-variant index.
struct FrisbeeContestMarker {
    i16 position;
    u16 kind;
};

#pragma interface "frisbee_core.hh"
// Preserve the native cleanup's archive address allocation.
template <>
inline SmartPtr<UiStateOwner>::~SmartPtr()
{
    uptr const address = reinterpret_cast<uptr>(inner);
    delete reinterpret_cast<UiStateOwner *>(address + (address % 2u) / 2u);
}
#pragma interface "frisbee.hh"

// Owned resources are released in reverse construction order. The remaining
// unknown RAM contains native game state, not invented padding or ROM data.
struct FrisbeeCore : HardwareContext {
    FrisbeeCore(GameStateSaveImage * image, bool contest);
    SceneTransitionOwner Run();
    void UpdatePowerGauge(i32 power);
    GameStateSaveImage * save;
    u32 window_mode;
    SmartPtr<UiStateOwner> ui_state;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_2;
    IndexedResourceArchive actor_archive;
    IndexedResourceArchive interface_archive;
    IndexedResourceArchive direction_arrow_archive;
    IndexedResourceArchive start_banner_archive;
    IndexedResourceArchive pause_banner_archive;
    IndexedResourceArchive miss_banner_archive;
    IndexedResourceArchive common_archive;
    IndexedResourceArchive good_banner_archive;
    IndexedResourceArchive dust_puff_archive;
    IndexedResourceArchive emotion_bubble_archive;
    FrisbeeSpriteState player_sprite;
    FrisbeeSpriteState dog_sprite;
    FrisbeeSpriteState interface_sprite;
    FrisbeeSpriteState direction_arrow_sprite;
    FrisbeeSpriteState shadow_sprite;
    FrisbeeSpriteState disc_sprite;
    FrisbeeSpriteState dog_dust_sprite;
    FrisbeeSpriteState disc_landing_sprite;
    FrisbeeSpriteState contest_marker_sprite;
    FrisbeeSpriteState emotion_bubble_sprite;
    FrisbeeSpriteState reward_sprite;
    ObjTileCollectionEntry dog_tiles;
    ObjPaletteCollectionEntry dog_palette;
    ObjTileCollectionEntry interface_sprite_tiles;
    ObjPaletteCollectionEntry interface_sprite_palette;
    ObjTileCollectionEntry direction_arrow_tiles;
    ObjPaletteCollectionEntry direction_arrow_palette;
    ObjTileCollectionEntry banner_tiles;
    ObjPaletteCollectionEntry banner_palette;
    ObjTileCollectionEntry shadow_tiles;
    ObjPaletteCollectionEntry shadow_palette;
    ObjTileCollectionEntry disc_tiles;
    ObjPaletteCollectionEntry disc_palette;
    ObjTileCollectionEntry dog_dust_tiles;
    ObjTileCollectionEntry disc_landing_tiles;
    ObjPaletteCollectionEntry dust_palette;
    ObjTileCollectionEntry emotion_bubble_tiles;
    ObjPaletteCollectionEntry emotion_bubble_palette;
    ObjTileCollectionEntry reward_tiles;
    ObjPaletteCollectionEntry reward_palette;
    FrisbeeSpriteTiles sprite_tiles[4];
    FrisbeePalettePairTiles palette_pair_tiles;
    u32 background_animation_tiles[4][48 * TILE_SIZE_4BPP / sizeof(u32)];
    u8 background_animation_frame;
    u8 background_animation_tick;
    // Loaded by the background initializer and copied to BG screen block30.
    u16 background_tilemap[20][32];
    u32 round_banner;
    u32 loaded_round_banner;
    i16 dog_gauge_limit;
    i16 dog_affection;
    // Positions use 16.16 fixed point; course_scroll_x is in whole pixels.
    i32 dog_x;
    i32 dog_y;
    i32 throw_distance;
    i32 dog_target_speed;
    i32 dog_initial_target_speed;
    i32 dog_speed;
    i32 dog_jump_velocity;
    i32 dog_action_timer;
    i16 dog_animation_id;
    i16 previous_dog_animation_id;
    u16 reward_icon_rise;
    u16 dog_movement_flags;
    i16 throw_outcome;
    i16 dog_action_phase;
    i32 disc_x;
    i32 disc_y;
    i32 disc_flight_progress;
    i32 disc_flight_distance;
    i32 disc_progress_step;
    i32 disc_progress_decay;
    i32 disc_descent_interval;
    i32 disc_next_descent_progress;
    i32 disc_descent_end_progress;
    i32 disc_next_rise_progress;
    i32 disc_rise_interval;
    i16 disc_phase;
    i16 disc_landing_effect_started;
    i16 best_distance;
    i16 last_distance;
    i16 first_throw_distance;
    i16 second_throw_distance;
    u8 visible_distance_flags;
    u8 distance_flash_mask;
    u8 distance_flash_timer;
    i32 power_gauge_velocity;
    i32 power_gauge_acceleration;
    i16 power_gauge_cursor_y;
    i16 previous_power_gauge_cursor_y;
    u8 power_gauge_endpoint_y;
    i16 power_gauge_sweep_count;
    FrisbeeContestMarker contest_markers[16];
    u8 throw_animation_groups;
    u8 pause_flags;
    i16 countdown_frames;
    bool contest;
    u8 round_throw_count;
    u8 daily_throw_count;
    i16 round_phase;
    i16 round_action_phase;
    i16 dialogue_phase;
    i16 dialogue_choice;
    u16 course_scroll_x;
    u32 interface_sprite_tile_offsets[FRISBEE_INTERFACE_GROUP_COUNT];
    FrisbeeTextVariables text_variables;
};

#endif // FRISBEE_CORE_HH
