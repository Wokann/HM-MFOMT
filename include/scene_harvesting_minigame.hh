#ifndef SCENE_HARVESTING_MINIGAME_HH
#define SCENE_HARVESTING_MINIGAME_HH

#include "config.h"
#include "hardware_blend_owner.hh"
#include "scene_minigames.hh"
#include "ui_state.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "hardware_blend.hh"
#include "resource_handle.hh"
#include "smart_ptr.hh"
#include "ui_text_rows.hh"
#include "sprite_oam.h"

enum {
#if defined(LANGUAGE_JP)
    HARVESTING_TARGET_DIGIT_CAPACITY = 8,
    HARVESTING_TARGET_PREFIX_BYTES = 10,
    HARVESTING_TARGET_PREFIX_CAPACITY = 12,
    HARVESTING_TARGET_SUFFIX_BYTES = 18,
    HARVESTING_TARGET_SUFFIX_CAPACITY = 20,
#elif defined(LANGUAGE_US)
    HARVESTING_TARGET_DIGIT_CAPACITY = 4,
    HARVESTING_TARGET_PREFIX_BYTES = 6,
    HARVESTING_TARGET_PREFIX_CAPACITY = 8,
    HARVESTING_TARGET_SUFFIX_BYTES = 18,
    HARVESTING_TARGET_SUFFIX_CAPACITY = 20,
#endif
};

enum HarvestingActivity {
    HARVESTING_ACTIVE = 0,
    HARVESTING_RECOVERING = 1,
    HARVESTING_PAUSED_ACTIVE = 2,
    HARVESTING_PAUSED_RECOVERY = 3,
};

enum HarvestingLesson {
    HARVESTING_LESSON_OFFER_EXPLANATION = 0,
    HARVESTING_LESSON_INTRODUCTION = 1,
    HARVESTING_LESSON_INSTRUCTIONS = 2,
    HARVESTING_LESSON_FATIGUE_WARNING = 3,
    HARVESTING_LESSON_REST_INSTRUCTIONS = 4,
    HARVESTING_LESSON_ASK_TO_REPEAT = 5,
    HARVESTING_LESSON_WAIT_FOR_CHOICE = 6,
    HARVESTING_LESSON_START_MESSAGE = 7,
    HARVESTING_LESSON_FINISHED = 8,
};

enum {
    HARVESTING_EMOTION_PALETTE = 6,
    HARVESTING_SPRITE_PALETTE = 10,
    HARVESTING_RESULT_SPRITE_Y = 80,
};

enum {
    HARVESTING_EFFECT_START_X = 0x85,
    HARVESTING_EFFECT_DELTA_X_Q8 = 0x20,
};

enum HarvestScoreDrawStep {
    HARVESTING_SCORE_INITIALIZE,
    HARVESTING_SCORE_UPDATE,
};

enum {
    HARVESTING_TURNIP_PALETTE = 4,
    HARVESTING_BANNER_PALETTE = 7,
};

enum HarvestingScoreRow {
    HARVESTING_SCORE_HARVESTED,
    HARVESTING_SCORE_MISTAKES,
    HARVESTING_SCORE_TOTAL,
    HARVESTING_SCORE_ROW_COUNT,
};

enum {
    HARVESTING_ROUND_SECONDS = 60,
    HARVESTING_IDLE_FRAMES = 30,
    HARVESTING_RAPID_INTERVAL_FRAMES = 12,
    HARVESTING_RAPID_STREAK = 5,
    HARVESTING_SLOW_STREAK = 3,
    HARVESTING_PRESSES_PER_CROP = 20,
};

enum HarvestingAnimation {
    HARVEST_ANIMATION_SUCCESS = 0,
    HARVEST_ANIMATION_ALTERNATE_FIRST = 1,
    HARVEST_ANIMATION_FATIGUE = 2,
    HARVEST_ANIMATION_ACTION_FIRST = 3,
    HARVEST_ANIMATION_ACTION_STAGES = 4,
    HARVEST_ANIMATION_COUNT = HARVEST_ANIMATION_ACTION_FIRST + 2 * HARVEST_ANIMATION_ACTION_STAGES,
};

struct HarvestSpriteHarvestingSetup {
    HarvestSpriteHarvestingSetup() : sprite_variant(SPRITE_GAME_CHEF), experience(18) {}
    u32 sprite_variant;
    u8 experience;
};

// These are nine individually constructed handles. Their native cleanup
// releases them from +0x40 back to +0x00; they are not a counted container.
struct HarvestingMinigameTileHandles {
    ~HarvestingMinigameTileHandles();
    ObjTileCollectionEntry timer;
    ObjTileCollectionEntry round_banner;
    ObjTileCollectionEntry summary_turnip;
    ObjTileCollectionEntry result_score;
    ObjTileCollectionEntry golden_swirl;
    ObjTileCollectionEntry emotion_bubble;
    ObjTileCollectionEntry result_banner;
    ObjTileCollectionEntry actor_shadow;
    ObjTileCollectionEntry harvesting_sprite;
};

#pragma interface "scene_harvesting_minigame.hh"
// The core owns its UI, archives and sprite allocations. Unrecovered fields
// keep their physical names; member order follows the native cleanup.
struct HarvestSpriteHarvestingCore;

struct HarvestSpriteHarvestingUiScene : AScene {
    HarvestSpriteHarvestingUiScene(HarvestSpriteHarvestingSetup const & setup);
    virtual ~HarvestSpriteHarvestingUiScene();
    virtual SceneTransitionOwner Run();
    bool Succeeded();
    u32 GetScore();
    HarvestSpriteHarvestingCore * core;
};

struct HarvestSpriteHarvestingCore : HardwareContext {
    HarvestSpriteHarvestingCore(HarvestSpriteHarvestingSetup const & setup);
    bool Succeeded();
    SceneTransitionOwner Run();
    void PrepareDisplay();
    void WaitForStart();
    void TogglePause();
    void UpdateHarvestCompletion();
    void UpdateHarvestInput();
    void ResetState();
    void ConfigureDifficulty();

    // Four-by-two tile buffers: one timer and the result rows.
    // Drawing starts at +4 in each 0x104-byte buffer; the prefix stays unk.
    UiTextTileBuffer<4> timer_tiles;
    UiTextTileBuffer<4> result_tiles[HARVESTING_SCORE_ROW_COUNT];
    GameSceneTalkWindowOwner ui_state;
    SmartPtr<IndexedResourceArchive> start_banner_archive;
    SmartPtr<IndexedResourceArchive> pause_banner_archive;
    SmartPtr<IndexedResourceArchive> common_sprite_archive;
    SmartPtr<IndexedResourceArchive> golden_swirl_archive;
    SmartPtr<IndexedResourceArchive> actor_archive;
    SmartPtr<IndexedResourceArchive> emotion_bubble_archive;
    SmartPtr<IndexedResourceArchive> clear_banner_archive;
    SmartPtr<IndexedResourceArchive> miss_banner_archive;
    HardwareBlendOwner blend;
    HardwareSpriteOamEntry timer_sprite;
    HardwareSpriteOamEntry result_sprites[HARVESTING_SCORE_ROW_COUNT];
    // Resource handles and drawing parameters own separate allocations. Groups borrow archive data.
    SmartPtr<IndexedResourceHandle> round_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> round_banner_parameters;
    IndexedResourceGroupResult round_banner_group;
    SmartPtr<IndexedResourceHandle> summary_turnip_handle;
    SmartPtr<IndexedResourceSpriteParameters> summary_turnip_parameters;
    IndexedResourceGroupResult summary_turnip_group;
    SmartPtr<IndexedResourceHandle> golden_swirl_handle;
    SmartPtr<IndexedResourceSpriteParameters> golden_swirl_parameters;
    IndexedResourceGroupResult golden_swirl_group;
    SmartPtr<IndexedResourceHandle> harvesting_sprite_handle;
    SmartPtr<IndexedResourceSpriteParameters> harvesting_sprite_parameters;
    IndexedResourceGroupResult harvesting_sprite_group;
    SmartPtr<IndexedResourceHandle> actor_shadow_handle;
    SmartPtr<IndexedResourceSpriteParameters> actor_shadow_parameters;
    IndexedResourceGroupResult actor_shadow_group;
    SmartPtr<IndexedResourceHandle> emotion_bubble_handle;
    SmartPtr<IndexedResourceSpriteParameters> emotion_bubble_parameters;
    IndexedResourceGroupResult emotion_bubble_group;
    SmartPtr<IndexedResourceHandle> result_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> result_banner_parameters;
    IndexedResourceGroupResult result_banner_group;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    HardwareMusicPlayerSlot music_player_3;
    HardwareSoundVSyncCommand sound_vsync;
    HardwareSoundMainCommand sound_main;
    u32 phase;
    i32 activity_state;
    u32 result_stage;
    i32 animation_stage;
    HarvestingMinigameTileHandles tiles;
    u8 rapid_press_count;
    u8 slow_press_count;
    u8 press_count;
    u8 press_interval_frames;
    u8 idle_input_frames;
    u8 seconds_remaining;
    u8 harvested_count;
    u8 mistake_count;
    u8 target_score;
    i32 score;
    u8 result_sprite_x;
    u8 action_active;
    u8 harvest_succeeded;
    u8 show_score_summary;
    u8 show_result_banner;
    u8 show_result_sprite;
    u8 animation_dirty;
    u8 force_idle_animation;
    bool succeeded;
    u8 instruction_fatigue_animation;
    u8 instruction_success_animation;
    u32 sprite_variant;
    u32 instruction_portrait_index;
    u8 experience;
};

extern "C" void UpdateHarvestingCountdown(HarvestSpriteHarvestingCore * core, i32 frame);
extern char const gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Yes[];
extern char const gText_HarvestSpriteMiniGame_Harvest_No[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Introduction[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Instructions[];
extern char const gText_HarvestSpriteMiniGame_Harvest_FatigueWarning[];
extern char const gText_HarvestSpriteMiniGame_Harvest_RestInstructions[];
extern char const gText_HarvestSpriteMiniGame_Harvest_UnderstandQuestion[];
extern char const gText_HarvestSpriteMiniGame_Harvest_UnderstandYes[];
extern char const gText_HarvestSpriteMiniGame_Harvest_UnderstandAgain[];
extern char const gText_HarvestSpriteMiniGame_Harvest_Start[];
extern char const gText_HarvestSpriteMiniGame_Harvest_ScorePrefix[];
extern char const gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix[];
extern char const gText_HarvestSpriteMiniGame_Harvest_ScoreSummary[];
extern u16 const gHarvestingSpriteAnimations[HARVEST_ANIMATION_COUNT];
extern u16 const gHarvestingInstructionPortraits[SPRITE_GAME_VARIANT_COUNT];

extern "C" void LoadHarvestingMinigameGraphics(HarvestSpriteHarvestingCore * core);
extern u8 const gHarvestingMinigameBg2TilemapLz[];
extern u8 const gHarvestingMinigameBg1TilemapLz[];
extern u8 const gHarvestingMinigameBgTilesLz[];
extern u16 const gHarvestingMinigameBgPalettes[];

#endif // SCENE_HARVESTING_MINIGAME_HH
