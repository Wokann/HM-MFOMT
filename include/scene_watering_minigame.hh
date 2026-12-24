#ifndef SCENE_WATERING_MINIGAME_HH
#define SCENE_WATERING_MINIGAME_HH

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
#include "gbaio.h"

enum {
#if defined(LANGUAGE_JP)
    WATERING_TARGET_DIGIT_CAPACITY = 8,
    WATERING_TARGET_PREFIX_BYTES = 10,
    WATERING_TARGET_PREFIX_CAPACITY = 12,
    WATERING_TARGET_SUFFIX_BYTES = 18,
    WATERING_TARGET_SUFFIX_CAPACITY = 20,
#elif defined(LANGUAGE_US)
    WATERING_TARGET_DIGIT_CAPACITY = 4,
    WATERING_TARGET_PREFIX_BYTES = 5,
    WATERING_TARGET_PREFIX_CAPACITY = 8,
    WATERING_TARGET_SUFFIX_BYTES = 18,
    WATERING_TARGET_SUFFIX_CAPACITY = 20,
#endif
};

enum {
    WATERING_TARGET_DISPLAY_FLAGS = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON
        | DISPCNT_BG2_ON | DISPCNT_OBJ_ON,
};

enum WateringMinigamePhase {
    WATERING_INSTRUCTIONS = 0,
    WATERING_TARGET_SCORE = 1,
    WATERING_DEMONSTRATION = 2,
    WATERING_ROUND_SETUP = 3,
    WATERING_PLAYING = 4,
    WATERING_TIME_UP = 5,
    WATERING_RESULTS = 6,
    WATERING_EXIT = 7,
};

enum WateringDemonstrationState {
    WATERING_REVEAL_CELLS,
    WATERING_WAIT_AFTER_REVEAL,
    WATERING_FADE_OUT,
};

enum {
    WATERING_ROUND_BANNER_PALETTE = 3,
    WATERING_CELL_EFFECT_PALETTE = 4,
    WATERING_SEEDLING_PALETTE = 5,
    WATERING_SOIL_PALETTE = 6,
    WATERING_GOLDEN_SWIRL_PALETTE = 7,
    WATERING_EMOTION_PALETTE = 8,
    WATERING_RESULT_BANNER_PALETTE = 9,
    WATERING_SHADOW_PALETTE = 10,
    WATERING_PLAYER_PALETTE = 12,
    WATERING_RESULT_ACTOR_PALETTE = 4,
};

enum WateringLesson {
    WATERING_LESSON_ASK_FOR_INSTRUCTIONS,
    WATERING_LESSON_INTRO_TRANSITION,
    WATERING_LESSON_INTRODUCTION,
    WATERING_LESSON_BASIC_WATERING,
    WATERING_LESSON_ORDERED_WATERING,
    WATERING_LESSON_MISTAKE_DEMO,
    WATERING_LESSON_ASK_TO_REPEAT,
    WATERING_LESSON_START_TRANSITION,
    WATERING_LESSON_START_GAME,
};

enum {
    WATERING_TIME_UP_FRAMES = 180,
    WATERING_ROUND_SECONDS = 25,
};

struct WateringMinigameCellPosition {
    u8 x;
    u8 y;
};

struct HarvestSpriteWateringSetup {
    HarvestSpriteWateringSetup() : sprite_variant(SPRITE_GAME_BOLD), experience(15) {}
    u32 sprite_variant;
    u8 experience;
};

// The native constructor visits twelve independent handles in this order.
// Default construction and reverse destruction follow those real members.
#pragma interface "scene_watering_minigame.hh"
struct WateringMinigameTileHandles {
    WateringMinigameTileHandles();
    ~WateringMinigameTileHandles();
    ObjTileCollectionEntry timer;
    ObjTileCollectionEntry round_banner;
    ObjTileCollectionEntry cell_effect;
    ObjTileCollectionEntry seedlings;
    ObjTileCollectionEntry soil;
    ObjTileCollectionEntry golden_swirl;
    ObjTileCollectionEntry emotion_bubble;
    ObjTileCollectionEntry result_banner;
    ObjTileCollectionEntry player;
    ObjTileCollectionEntry actor_shadow;
    ObjTileCollectionEntry result_score;
    ObjTileCollectionEntry result_actor;
};

// The native constructor calls HardwareContext, stores this class's vptr at
// +4, and owns the resources declared below. Unrecovered RAM fields remain
// explicit unknown storage. Owned members reproduce the native cleanup order.
struct HarvestSpriteWateringCore;

struct HarvestSpriteWateringUiScene : AScene {
    HarvestSpriteWateringUiScene(HarvestSpriteWateringSetup const & setup);
    virtual ~HarvestSpriteWateringUiScene();
    virtual SceneTransitionOwner Run();
    bool Succeeded();
    u32 GetScore();
    HarvestSpriteWateringCore * core;
};

struct WateringMinigamePlant {
    u8 end_of_list;
    u8 watered;
    u8 cell_index;
    u8 plant_unknown_byte;
};

// Each of the 25 cells keeps separate watered/sparkle animation flags.
struct WateringMinigameCellAnimationState {
    u8 watered;
    u8 sparkling;
    u8 cell_unknown_bytes[2];
};

struct HarvestSpriteWateringCore : HardwareContext {
    enum {
        GRID_WIDTH = 5,
        GRID_CELL_COUNT = GRID_WIDTH * GRID_WIDTH,
        NUM_PLANT_SLOTS = 15,
    };

    enum MotionState {
        MOTION_IDLE_LEFT,
        MOTION_IDLE_RIGHT,
        MOTION_IDLE_UP,
        MOTION_IDLE_DOWN,
        MOTION_LEFT = 4,
        MOTION_RIGHT = 5,
        MOTION_UP = 6,
        MOTION_DOWN = 7,
        MOTION_WATER = 8,
        MOTION_WATER_MISS = 9,
        MOTION_COUNT,
    };

    HarvestSpriteWateringCore(HarvestSpriteWateringSetup const & setup);
    bool Succeeded();
    SceneTransitionOwner Run();
    void PrepareDisplay();
    WateringMinigameCellPosition GetCellPosition(u8 index);
    void TogglePause();
    void ResetState();
    void ConfigureDifficulty();
    void UpdateDirection();
    void HandleWateringInput();
    void UpdateMotion();
    void PrepareRound();

    // Four-by-two tile buffers: one timer and the result rows.
    // Drawing starts at +4 in each 0x104-byte buffer; the prefix stays unk.
    UiTextTileBuffer<4> timer_tiles;
    UiTextTileBuffer<4> result_tiles[4];
    GameSceneTalkWindowOwner ui_state;
    SmartPtr<IndexedResourceArchive> start_banner_archive;
    SmartPtr<IndexedResourceArchive> pause_banner_archive;
    SmartPtr<IndexedResourceArchive> golden_swirl_archive;
    SmartPtr<IndexedResourceArchive> actor_archive;
    SmartPtr<IndexedResourceArchive> soil_tile_archive;
    SmartPtr<IndexedResourceArchive> seedling_archive;
    SmartPtr<IndexedResourceArchive> emotion_bubble_archive;
    SmartPtr<IndexedResourceArchive> clear_banner_archive;
    SmartPtr<IndexedResourceArchive> miss_banner_archive;
    HardwareBlendOwner blend;
    HardwareSpriteOamEntry timer_sprite;
    // Resource handles and drawing parameters own separate allocations. Groups borrow archive data.
    SmartPtr<IndexedResourceHandle> round_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> round_banner_parameters;
    IndexedResourceGroupResult round_banner_group;
    SmartPtr<IndexedResourceHandle> golden_swirl_handle;
    SmartPtr<IndexedResourceSpriteParameters> golden_swirl_parameters;
    IndexedResourceGroupResult golden_swirl_group;
    SmartPtr<IndexedResourceHandle> player_handle;
    SmartPtr<IndexedResourceSpriteParameters> player_parameters;
    IndexedResourceGroupResult player_group;
    SmartPtr<IndexedResourceHandle> actor_shadow_handle;
    SmartPtr<IndexedResourceSpriteParameters> actor_shadow_parameters;
    IndexedResourceGroupResult actor_shadow_group;
    SmartPtr<IndexedResourceHandle> cell_effect_handle;
    SmartPtr<IndexedResourceSpriteParameters> cell_effect_parameters;
    IndexedResourceGroupResult cell_effect_group;
    SmartPtr<IndexedResourceHandle> soil_handle;
    SmartPtr<IndexedResourceSpriteParameters> soil_parameters[GRID_CELL_COUNT];
    IndexedResourceGroupResult soil_group;
    SmartPtr<IndexedResourceHandle> seedling_handle;
    SmartPtr<IndexedResourceSpriteParameters> seedling_parameters[GRID_CELL_COUNT];
    IndexedResourceGroupResult seedling_group;
    SmartPtr<IndexedResourceHandle> emotion_bubble_handle;
    SmartPtr<IndexedResourceSpriteParameters> emotion_bubble_parameters;
    IndexedResourceGroupResult emotion_bubble_group;
    SmartPtr<IndexedResourceHandle> result_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> result_banner_parameters;
    IndexedResourceGroupResult result_banner_group;
    HardwareSpriteOamEntry result_sprites[4];
    SmartPtr<IndexedResourceHandle> result_actor_handle;
    SmartPtr<IndexedResourceSpriteParameters> result_actor_parameters;
    IndexedResourceGroupResult result_actor_group;
    SmartPtr<IndexedResourceHandle> result_seedling_handle;
    SmartPtr<IndexedResourceSpriteParameters> result_seedling_parameters;
    IndexedResourceGroupResult result_seedling_group;
    SmartPtr<IndexedResourceHandle> result_emotion_bubble_handle;
    SmartPtr<IndexedResourceSpriteParameters> result_emotion_bubble_parameters;
    IndexedResourceGroupResult result_emotion_bubble_group;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    HardwareMusicPlayerSlot music_player_3;
    HardwareMusicPlayerSlot music_player_4;
    HardwareSoundVSyncCommand sound_vsync;
    HardwareSoundMainCommand sound_main;
    WateringMinigameTileHandles tiles;
    u32 phase;
    i32 demonstration_state;
    u32 animations_paused;
    u32 result_phase;
    i32 round_index;
    u32 difficulty_index;
    u8 sprite_x;
    u8 sprite_y;
    u8 cursor_column;
    u8 cursor_row;
    i8 cell_offset_x;
    i8 cell_offset_y;
    i32 motion_state;
    u32 watering_motion_state;
    u8 direction_changed;
    u8 show_cell_effect;
    u8 watering_unknown_before_plants[2];
    WateringMinigamePlant plants[NUM_PLANT_SLOTS];
    WateringMinigameCellAnimationState cell_animations[GRID_CELL_COUNT];
    u8 input_enabled;
    u8 watering_order_broken;
    bool succeeded;
    u8 show_score_summary;
    u8 show_actor_shadow;
    u8 show_result_banner;
    u8 total_watering_attempt_count;
    u8 watering_attempt_count;
    u8 ordered_watering_count;
    i32 score;
    u8 mistake_count;
    u8 watering_frame;
    u8 miss_frame;
    u8 seconds_remaining;
    u8 target_score;
    u8 cell_effect_x;
    u8 cell_effect_y;
    u8 watered_count;
    u32 sprite_variant;
    u32 instruction_portrait_index;
    u8 experience;
};

extern char const gText_HarvestSpriteMiniGame_Watering_ExplanationQuestion[];
extern char const gText_HarvestSpriteMiniGame_Watering_Yes[];
extern char const gText_HarvestSpriteMiniGame_Watering_No[];
extern char const gText_HarvestSpriteMiniGame_Watering_Introduction[];
extern char const gText_HarvestSpriteMiniGame_Watering_Instructions[];
extern char const gText_HarvestSpriteMiniGame_Watering_SuccessInstructions[];
extern char const gText_HarvestSpriteMiniGame_Watering_MistakeWarning[];
extern char const gText_HarvestSpriteMiniGame_Watering_UnderstandQuestion[];
extern char const gText_HarvestSpriteMiniGame_Watering_UnderstandYes[];
extern char const gText_HarvestSpriteMiniGame_Watering_UnderstandAgain[];
extern char const gText_HarvestSpriteMiniGame_Watering_Start[];
extern char const gText_HarvestSpriteMiniGame_Watering_ScorePrefix[];
extern char const gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix[];
extern char const gText_HarvestSpriteMiniGame_Watering_ScoreSummary[];
extern u16 const gWateringSpriteAnimations[HarvestSpriteWateringCore::MOTION_COUNT];
extern u16 const gWateringInstructionPortraits[SPRITE_GAME_VARIANT_COUNT];

extern u8 const gWateringMinigameBg2TilemapLz[];
extern u8 const gWateringMinigameBg1TilemapLz[];
extern u8 const gWateringMinigameBgTilesLz[];
extern u16 const gWateringMinigameBgPalettes[];

// This backward branch reloads the blend owner inside the wait.
#define RESTART_WATERING_PREVIEW(core, lesson, next_frame, resume_frame) { \
    if (!core->blend.IsQueued()) { \
        core->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1); \
        GetHardwareCommandList(&core->state)->Append(core->blend.object); \
    } \
    u32 fading_out; \
    { \
        uptr link = reinterpret_cast<uptr>(core->blend.object->previous_slot); \
        fading_out = 0 - link; \
        fading_out |= link; \
    } \
    next_frame = resume_frame; \
    if (fading_out >> 31) { \
    wait_out_##lesson: \
        UpdateHardwareFrame(core); \
        DrawWateringMinigameFrame(core); \
        { \
            uptr link = reinterpret_cast<uptr>(core->blend.object->previous_slot); \
            fading_out = 0 - link; \
            fading_out |= link; \
        } \
        if (fading_out >> 31) \
            goto wait_out_##lesson; \
    } \
    HardwareBlendObject * fade_in = core->blend.object; \
    i16 step = BLEND_STEP_NORMAL; \
    fade_in->blend.Begin(step, BLEND_MODE_LIGHTEN, 1); \
    GetHardwareCommandList(&core->state)->Append(core->blend.object); \
    core->sprite_x = 120; \
    core->sprite_y = 81; \
    while (core->blend.IsQueued()) { \
        UpdateHardwareFrame(core); \
        DrawWateringMinigameFrame(core); \
    } \
}

#endif // SCENE_WATERING_MINIGAME_HH
