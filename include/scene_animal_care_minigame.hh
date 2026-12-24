#ifndef SCENE_ANIMAL_CARE_MINIGAME_HH
#define SCENE_ANIMAL_CARE_MINIGAME_HH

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
    ANIMAL_CARE_TARGET_DIGIT_CAPACITY = 8,
    ANIMAL_CARE_TARGET_PREFIX_BYTES = 10,
    ANIMAL_CARE_TARGET_PREFIX_CAPACITY = 12,
    ANIMAL_CARE_TARGET_SUFFIX_BYTES = 18,
    ANIMAL_CARE_TARGET_SUFFIX_CAPACITY = 20,
#elif defined(LANGUAGE_US)
    ANIMAL_CARE_TARGET_DIGIT_CAPACITY = 4,
    ANIMAL_CARE_TARGET_PREFIX_BYTES = 6,
    ANIMAL_CARE_TARGET_PREFIX_CAPACITY = 8,
    ANIMAL_CARE_TARGET_SUFFIX_BYTES = 19,
    ANIMAL_CARE_TARGET_SUFFIX_CAPACITY = 20,
#endif
};

enum AnimalCareLesson {
    ANIMAL_CARE_LESSON_OFFER_EXPLANATION,
    ANIMAL_CARE_LESSON_OPEN_INTRODUCTION,
    ANIMAL_CARE_LESSON_INTRODUCTION,
    ANIMAL_CARE_LESSON_FEEDING_EXAMPLE,
    ANIMAL_CARE_LESSON_MISSED_FEEDS,
    ANIMAL_CARE_LESSON_TIMED_FEEDS,
    ANIMAL_CARE_LESSON_ASK_TO_REPEAT,
    ANIMAL_CARE_LESSON_OPEN_START_MESSAGE,
    ANIMAL_CARE_LESSON_START_MESSAGE,
};

enum {
    ANIMAL_CARE_SLOT_COUNT = 5,
    ANIMAL_CARE_NUM_SCORE_ROWS = 3,
    ANIMAL_CARE_TILES_PER_SCORE_ROW = UiTextTileBuffer<4>::TileCount,
    ANIMAL_CARE_MAX_DISPLAYED_SCORE = 99,
    ANIMAL_CARE_LEFT_SCORE_SPRITE_TILES = 36,
    ANIMAL_CARE_RIGHT_SCORE_SPRITE_TILES = 40,
};

struct HarvestSpriteAnimalCareSetup {
    HarvestSpriteAnimalCareSetup() : sprite_variant(SPRITE_GAME_NAPPY), experience(18) {}
    u32 sprite_variant;
    u8 experience;
};

// Native construction and cleanup visit these eleven handles individually.
struct AnimalCareMinigameTileHandles {
    AnimalCareMinigameTileHandles() {}
    ~AnimalCareMinigameTileHandles();
    ObjTileCollectionEntry timer;
    ObjTileCollectionEntry round_banner;
    ObjTileCollectionEntry unused_tiles;
    ObjTileCollectionEntry golden_swirl;
    ObjTileCollectionEntry feed_marker;
    ObjTileCollectionEntry feed_cursor;
    ObjTileCollectionEntry feed;
    ObjTileCollectionEntry chicken;
    ObjTileCollectionEntry emotion_bubble;
    ObjTileCollectionEntry result_score;
    ObjTileCollectionEntry reaction;
};

#pragma interface "scene_animal_care_minigame.hh"
struct HarvestSpriteAnimalCareCore;

struct HarvestSpriteAnimalCareUiScene : AScene {
    HarvestSpriteAnimalCareUiScene(HarvestSpriteAnimalCareSetup const & setup);
    virtual ~HarvestSpriteAnimalCareUiScene();
    virtual SceneTransitionOwner Run();
    bool Succeeded();
    u32 GetScore();
    HarvestSpriteAnimalCareCore * core;
};

enum AnimalCareSpriteMotion {
    ANIMAL_CARE_SPRITE_IDLE,
    ANIMAL_CARE_SPRITE_MOVE_LEFT,
    ANIMAL_CARE_SPRITE_MOVE_RIGHT,
    ANIMAL_CARE_SPRITE_FEED,
    ANIMAL_CARE_SPRITE_MOTION_COUNT,
};

enum AnimalCareBubble {
    ANIMAL_CARE_BUBBLE_NONE,
    ANIMAL_CARE_BUBBLE_ANGRY,
    ANIMAL_CARE_BUBBLE_HAPPY,
    ANIMAL_CARE_BUBBLE_COUNT,
};

enum {
    ANIMAL_CARE_BUBBLE_FRAMES = 60,
    ANIMAL_CARE_TUTORIAL_FEED_PAUSE = 30,
};

enum AnimalCareChickenPhase {
    ANIMAL_CARE_CHICKEN_IDLE = 0,
    ANIMAL_CARE_CHICKEN_WAITING = 1,
    ANIMAL_CARE_CHICKEN_HUNGRY = 2,
    ANIMAL_CARE_CHICKEN_ENTERING = 3,
    ANIMAL_CARE_CHICKEN_LEAVING = 4,
    ANIMAL_CARE_CHICKEN_OUTSIDE = 5,
    ANIMAL_CARE_CHICKEN_REENTRY_DELAY = 6,
    ANIMAL_CARE_VISIBLE_PHASE_COUNT = ANIMAL_CARE_CHICKEN_OUTSIDE,
};

enum AnimalCareFeedState {
    ANIMAL_CARE_FEED_IDLE = 0,
    ANIMAL_CARE_FEED_REQUESTED = 1,
    ANIMAL_CARE_FEED_HIDDEN = 2,
    ANIMAL_CARE_FEED_STATE_COUNT,
};

// The native constructor calls HardwareContext, stores this class's vptr at
// +4, and owns the resources declared below. Unrecovered RAM fields remain
// explicit unknown storage. Owned members reproduce the native cleanup order.
struct HarvestSpriteAnimalCareCore : HardwareContext {
    HarvestSpriteAnimalCareCore(HarvestSpriteAnimalCareSetup const & setup);
    bool Succeeded();
    SceneTransitionOwner Run();
    void RunInstructions();
    void WaitForStart();
    void ResetState();
    void ConfigureDifficulty();

    // Four-by-two tile buffers: one timer and the result rows.
    // Drawing starts at +4 in each 0x104-byte buffer; the prefix stays unk.
    UiTextTileBuffer<4> timer_tiles;
    UiTextTileBuffer<4> result_tiles[ANIMAL_CARE_NUM_SCORE_ROWS];
    GameSceneTalkWindowOwner ui_state;
    SmartPtr<IndexedResourceArchive> start_banner_archive;
    SmartPtr<IndexedResourceArchive> pause_banner_archive;
    SmartPtr<IndexedResourceArchive> golden_swirl_archive;
    SmartPtr<IndexedResourceArchive> actor_archive;
    SmartPtr<IndexedResourceArchive> feed_archive;
    SmartPtr<IndexedResourceArchive> emotion_bubble_archive;
    SmartPtr<IndexedResourceArchive> clear_banner_archive;
    SmartPtr<IndexedResourceArchive> miss_banner_archive;
    HardwareBlendOwner blend;
    HardwareSpriteOamEntry timer_sprite;
    HardwareSpriteOamEntry result_sprites[ANIMAL_CARE_NUM_SCORE_ROWS];
    // Resource handles and drawing parameters own separate allocations. Groups borrow archive data.
    SmartPtr<IndexedResourceHandle> feed_icon_handle;
    SmartPtr<IndexedResourceSpriteParameters> feed_icon_parameters;
    IndexedResourceGroupResult feed_icon_group;
    SmartPtr<IndexedResourceHandle> mistake_icon_handle;
    SmartPtr<IndexedResourceSpriteParameters> mistake_icon_parameters;
    IndexedResourceGroupResult mistake_icon_group;
    SmartPtr<IndexedResourceHandle> round_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> round_banner_parameters;
    IndexedResourceGroupResult round_banner_group;
    SmartPtr<IndexedResourceHandle> golden_swirl_handle;
    SmartPtr<IndexedResourceSpriteParameters> golden_swirl_parameters;
    IndexedResourceGroupResult golden_swirl_group;
    SmartPtr<IndexedResourceHandle> feed_cursor_handle;
    SmartPtr<IndexedResourceSpriteParameters> feed_cursor_parameters;
    IndexedResourceGroupResult feed_cursor_group;
    SmartPtr<IndexedResourceHandle> feed_marker_handle;
    SmartPtr<IndexedResourceSpriteParameters> feed_marker_parameters;
    IndexedResourceGroupResult feed_marker_group;
    SmartPtr<IndexedResourceHandle> feed_handles[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> feed_parameters[ANIMAL_CARE_SLOT_COUNT];
    IndexedResourceGroupResult feed_groups[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceHandle> chicken_handles[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> chicken_parameters[ANIMAL_CARE_SLOT_COUNT];
    IndexedResourceGroupResult chicken_groups[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> slot_marker_parameters[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceHandle> emotion_bubble_handles[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> emotion_bubble_parameters[ANIMAL_CARE_SLOT_COUNT];
    IndexedResourceGroupResult emotion_bubble_groups[ANIMAL_CARE_SLOT_COUNT];
    SmartPtr<IndexedResourceHandle> unused_sprite_handle;
    SmartPtr<IndexedResourceSpriteParameters> unused_sprite_parameters;
    IndexedResourceGroupResult unused_sprite_group;
    SmartPtr<IndexedResourceHandle> reaction_handle;
    SmartPtr<IndexedResourceSpriteParameters> reaction_parameters;
    IndexedResourceGroupResult reaction_group;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    HardwareMusicPlayerSlot music_player_3;
    HardwareMusicPlayerSlot music_player_4;
    HardwareSoundVSyncCommand sound_vsync;
    HardwareSoundMainCommand sound_main;
    u32 phase;
    u32 animations_paused;
    u32 result_phase;
    i32 sprite_motion;        /* +0x844 */
    AnimalCareChickenPhase chicken_phases[ANIMAL_CARE_SLOT_COUNT];
    i32 bubble_states[ANIMAL_CARE_SLOT_COUNT];
    AnimalCareFeedState feed_states[ANIMAL_CARE_SLOT_COUNT];
    u32 feed_slot_index; // feeding slot index (5 = none)
    AnimalCareMinigameTileHandles tiles;
    u8 feed_cursor_x; // horizontal position of the feeding cursor
    u8 chicken_y[ANIMAL_CARE_SLOT_COUNT];
    u16 wait_intervals[ANIMAL_CARE_SLOT_COUNT];
    u16 chicken_phase_frames[ANIMAL_CARE_SLOT_COUNT];
    u8 feed_action_frames;               /* +0x8FA */
    u16 chicken_reentry_frames[ANIMAL_CARE_SLOT_COUNT];
    u8 bubble_frames[ANIMAL_CARE_SLOT_COUNT];
    u8 seconds_remaining;
    // The round subtracts the five initial arrivals before displaying the count.
    u8 feeds_counted;
    u8 feeding_mistakes;
    u8 target_score;
    i32 score;
    u8 feed_action_ready;               /* +0x914 */
    bool needs_wait_interval[ANIMAL_CARE_SLOT_COUNT];
    u8 chicken_graphics_dirty[ANIMAL_CARE_SLOT_COUNT];
    u8 bubble_graphics_dirty[ANIMAL_CARE_SLOT_COUNT];
    u8 feed_count_pending[ANIMAL_CARE_SLOT_COUNT];
    u8 animation_dirty;
    u8 show_score_summary;
    u8 show_result_sprite;
    bool succeeded;
    u32 sprite_variant;
    u32 instruction_portrait_index;
    u8 experience;
};

struct AnimalCareSpritePosition {
    u32 x;
    u32 y;
};

extern u32 const gAnimalCareInitialSpriteXPositions[ANIMAL_CARE_SLOT_COUNT];
extern AnimalCareSpritePosition const gAnimalCareInitialFeedPositions[ANIMAL_CARE_SLOT_COUNT];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_ExplanationQuestion[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_Yes[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_No[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_Introduction[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_FeedingInstructions[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_ChickenBehaviorInstructions[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_WatchInstructions[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandQuestion[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandYes[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandAgain[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_Start[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_ScorePrefix[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreResultSuffix[];
extern char const gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreSummary[];
extern u8 const gAnimalCareFeedSlotXPositions[ANIMAL_CARE_SLOT_COUNT];
extern u16 const gAnimalCareSpriteAnimations[ANIMAL_CARE_SPRITE_MOTION_COUNT];

extern "C" void UpdateAnimalCareCountdown(HarvestSpriteAnimalCareCore * core, i32 frame);
extern "C" void ApplyAnimalCareFeedAction(HarvestSpriteAnimalCareCore * core);
extern "C" void UpdateAnimalCareInput(HarvestSpriteAnimalCareCore * core);
extern "C" void ToggleAnimalCareAnimationPause(HarvestSpriteAnimalCareCore * core);
extern "C" void PauseAnimalCareAnimations(HarvestSpriteAnimalCareCore * core);
extern "C" void ResumeAnimalCareAnimations(HarvestSpriteAnimalCareCore * core);

extern "C" u16 GetAnimalCareSpriteResourceIndex(HarvestSpriteAnimalCareCore * self);
extern u16 const gAnimalCareFeedResourceIndices[ANIMAL_CARE_FEED_STATE_COUNT];
extern u16 const gAnimalCareChickenResourceIndices[ANIMAL_CARE_VISIBLE_PHASE_COUNT];
extern u16 const gAnimalCareBubbleResourceIndices[ANIMAL_CARE_BUBBLE_COUNT];
extern u16 const gAnimalCareInstructionPortraits[SPRITE_GAME_VARIANT_COUNT];

extern "C" void LoadAnimalCareMinigameGraphics(HarvestSpriteAnimalCareCore * core);
extern u8 const gUiResourcePageMap0[];
extern u8 const gUiResourcePageMap1[];
extern u8 const gUiResourcePageTiles[];
extern u16 const gUiResourcePagePalette[];

// Index the scene before selecting the field. The Thumb loops keep one byte
// offset per stride and reload each range separately for its address and count.
#define ANIMAL_CARE_ELEMENT(core, table, index, field) \
    ({ \
        uptr row = (index) * sizeof(core->table[0]) + reinterpret_cast<uptr>(core); \
        row += offsetof(HarvestSpriteAnimalCareCore, field); \
        reinterpret_cast<__typeof__(core->field) *>(row); \
    })
#define ANIMAL_CARE_SLOT(core, table, index) \
    ANIMAL_CARE_ELEMENT(core, table, index, table[0])
#define ANIMAL_CARE_GROUP_RANGE(core, table, index, field) \
    ANIMAL_CARE_ELEMENT(core, table, index, table[0].field)

#endif // SCENE_ANIMAL_CARE_MINIGAME_HH
