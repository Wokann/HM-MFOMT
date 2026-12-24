#ifndef SCENE_CHICKEN_FESTIVAL_HH
#define SCENE_CHICKEN_FESTIVAL_HH

#include "config.h"
#include "hardware_blend_owner.hh"
#include "smart_ptr.hh"
#include "utility/fixed_str.hh"
#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "hardware_blend.hh"
#include "scene.hh"
#include "ui_state.hh"
#include "resource_handle.hh"
#include "ui_text_rows.hh"

struct GameStateSaveImage;

// The festival reserves palette banks only after all owners have been constructed.
struct ChickenFestivalPaletteSlot : ObjPaletteCollectionEntry {
    ChickenFestivalPaletteSlot() : ObjPaletteCollectionEntry(false) {}
};

#pragma interface "scene_chicken_festival.hh"

// Copied into the minigame's participant records. The old ARM ABI rounds
// FixedStr<12> to 16 bytes.
struct ChickenFestivalEntrant {
    ChickenFestivalEntrant();
    FixedStr<12> name;
    u8 year;
    u8 affection;
    u8 outfit_color;
};

struct PACKED ChickenFestivalSlotPresentation {
    char name[13];
    u8 effect_active;
};

struct PACKED ALIGN(2) ChickenFestivalPosition {
    u16 x;
    u16 y;
};

// Per-slot record of the minigame's 0x40-byte stride array at +0x6C.
struct ChickenFestivalSlot {
    enum State {
        IDLE,
        MOVING,
        RESTING,
        HIT,
        RESTING_ALTERNATE,
        ATTACKING,
    };

    enum Action {
        ACTION_AI_MOVEMENT,
        ACTION_REST,
        ACTION_ALTERNATE_REST,
        ACTION_IDLE,
    };

    enum Reaction {
        REACTION_NONE,
        REACTION_MISS,
        REACTION_HIT_TARGET,
        REACTION_WON_CLASH,
        REACTION_GOT_HIT,
        REACTION_LOST_CLASH,
    };

    enum Direction {
        DIRECTION_UP = 0,
        DIRECTION_RIGHT = 1,
        DIRECTION_DOWN = 2,
        DIRECTION_LEFT = 3,
    };
    void Move();

    u32 state;
    u32 cached_state;
    u32 direction;
    u32 cached_direction;
    u32 action_choice;
    u32 reaction;
    i32 ring_boundary_result;
    u8 attack_frame;
    u8 attack_check_timer;
    ChickenFestivalPosition position; /* +0x1E, Q8.8 screen coordinates */
    u8 affection;
    u8 movement_step;             /* +0x23, Q8.8 increment */
    u8 reaction_timer;
    u8 action_choice_timer;
    u8 cheer_timer;
    u8 ai_turn_ticks;
    u8 ai_action_ticks;
    u8 sprite_priority;
    u16 sprite_y_q8;              /* +0x2A, attack sprite Y */
    u8 cheer_timer_active;
    u8 attack_active;
    u8 reaction_active;
    u8 won_last_attack;
    u8 allow_action_choice;
    u8 graphics_dirty;
    ChickenFestivalSlotPresentation presentation;
};

extern "C" void UpdateChickenFestivalAttackOffset(ChickenFestivalSlot *);

struct PACKED ChickenFestivalResponseThresholds {
    u8 high_affection;
    u8 low_affection;
};

enum ChickenFestivalLayout
{
    CHICKEN_MAP_ROW_TILES = 60,
    CHICKEN_MAP_CROP_COLUMN = 13,
    CHICKEN_MAP_CROP_ROW = 18,
    CHICKEN_SCREEN_ROW_TILES = 32,
    CHICKEN_SCREEN_ROWS = 32,
    CHICKEN_ARENA_BACK_BLOCK = 29,
    CHICKEN_ARENA_MAP_BLOCK = 30,
    CHICKEN_ARENA_FRONT_BLOCK = 31,

    CHICKEN_NAME_LOWER_BLOCK = 30,
    CHICKEN_NAME_UPPER_BLOCK = 31,
    CHICKEN_NAME_BLANK_TILE = 1535,
    CHICKEN_NAME_PARTS = 3,
    CHICKEN_NAME_PAIRS_PER_PART = 2,

    // Spectators, both contestants and Rick share the arena palette and position tables.
    CHICKEN_PARTICIPANT_COUNT = 2,
    CHICKEN_SPECTATOR_COUNT = 5,
    CHICKEN_FIRST_CONTESTANT = CHICKEN_SPECTATOR_COUNT,
    CHICKEN_REFEREE = CHICKEN_FIRST_CONTESTANT + CHICKEN_PARTICIPANT_COUNT,
    CHICKEN_DECORATION_COUNT = CHICKEN_REFEREE + 1,
    CHICKEN_SHADOW_COUNT = CHICKEN_DECORATION_COUNT + CHICKEN_PARTICIPANT_COUNT,
    CHICKEN_DECORATION_TILES = 15,
    CHICKEN_CONTESTANT_TILE_OFFSET = CHICKEN_FIRST_CONTESTANT * CHICKEN_DECORATION_TILES,
    CHICKEN_REFEREE_TILE_OFFSET = CHICKEN_REFEREE * CHICKEN_DECORATION_TILES,
};

enum {
    CHICKEN_CHEER_FRAMES = 60,
    CHICKEN_WINNER_RESUME_DELAY_FRAMES = 180,
};

enum ChickenFestivalRound
{
    CHICKEN_ROUND_FIRST,
    CHICKEN_ROUND_SEMIFINAL,
    CHICKEN_ROUND_FINAL,
    CHICKEN_ROUND_COUNT,
};

enum ChickenFestivalContestantPose
{
    CHICKEN_CONTESTANT_IDLE,
    CHICKEN_CONTESTANT_WATCH,
    CHICKEN_CONTESTANT_CHEER,
    CHICKEN_CONTESTANT_WIN,
    CHICKEN_CONTESTANT_POSE_COUNT,
};

enum ChickenFestivalInstruction
{
    CHICKEN_INSTRUCTION_INTRODUCTION = 1,
    CHICKEN_INSTRUCTION_RULES,
    CHICKEN_INSTRUCTION_ENCOURAGEMENT,
    CHICKEN_INSTRUCTION_RING_EDGE,
    CHICKEN_INSTRUCTION_LEAVING_RING,
    CHICKEN_INSTRUCTION_CONFIRMATION,
};

enum ChickenFestivalTargetDirection
{
    CHICKEN_TARGET_AHEAD,
    CHICKEN_TARGET_RIGHT,
    CHICKEN_TARGET_BEHIND,
    CHICKEN_TARGET_LEFT,
    CHICKEN_TARGET_AHEAD_RIGHT,
    CHICKEN_TARGET_BEHIND_RIGHT,
    CHICKEN_TARGET_BEHIND_LEFT,
    CHICKEN_TARGET_AHEAD_LEFT,
};

enum ChickenFestivalRefereePose
{
    CHICKEN_REFEREE_IDLE,
    CHICKEN_REFEREE_SIGNAL,
};

enum ChickenFestivalSpriteKind
{
    CHICKEN_SPRITE_SPECTATOR,
    CHICKEN_SPRITE_CONTESTANT,
    CHICKEN_SPRITE_REFEREE,
};

enum ChickenFestivalResultStep
{
    CHICKEN_RESULT_STOP,
    CHICKEN_RESULT_WINNER,
    CHICKEN_RESULT_FINISHED,
};

struct ChickenFestivalMinigameCore;

struct ChickenFestivalMinigameScene : AScene {
    ChickenFestivalMinigameScene(ChickenFestivalEntrant const & entrant);
    virtual ~ChickenFestivalMinigameScene();
    virtual SceneTransitionOwner Run();
    bool HasWon() const;

    ChickenFestivalMinigameCore * core;
};

struct ChickenFestivalMinigameCore : HardwareContext {
    enum RoundPhase {
        ROUND_PREVIEW,
        ROUND_INTRODUCTION,
        ROUND_ACTIVE,
        ROUND_RESULT,
    };

    ChickenFestivalMinigameCore(ChickenFestivalEntrant const & entrant);
    bool HasWon() const;
    SceneTransitionOwner Run();
    void PrepareDisplay();
    void UpdateParticipantSlots();
    u16 GetSpriteAnimationIndex(i32 kind, u32 index, u32 frame) const;
    void ResetRun();
    void SelectRoundOpponent();
    u8 GetRelativeTargetDirection(u8 origin, u8 target) const;
    void PrepareRoundDisplay();
    void SetRandomRestFacing(u8 index);
    void SetRandomAlternateRestFacing(u8 index);
    void UpdateRoundPreview();
    void UpdateRoundIntroduction();
    void UpdateActiveRound();
    void UpdateRoundResult();

    FixedStr<99> winner_message;
    ChickenFestivalSlot slots[CHICKEN_PARTICIPANT_COUNT];
    // Each participant's twelve name bytes are drawn in three four-byte parts.
    UiTextTileBuffer<4> name_tiles[CHICKEN_PARTICIPANT_COUNT * CHICKEN_NAME_PARTS];
    HardwareMusicPlayerSlot festival_audio;
    HardwareMusicPlayerSlot dialogue_audio;
    HardwareMusicPlayerSlot chicken_audio;
    HardwareMusicPlayerSlot round_audio;
    HardwareMusicPlayerSlot attention_audio;
    GameSceneTalkWindowOwner ui_state;
    ObjPaletteCollectionEntry effect_palette;
    ObjPaletteCollectionEntry pause_palette;
    ChickenFestivalPaletteSlot participant_palettes[CHICKEN_PARTICIPANT_COUNT];
    ChickenFestivalPaletteSlot arena_palettes[CHICKEN_DECORATION_COUNT];
    SmartPtr<IndexedResourceArchive> actor_archive;
    SmartPtr<IndexedResourceArchive> pause_banner_archive;
    SmartPtr<IndexedResourceArchive> effect_archive;
    SmartPtr<IndexedResourceArchive> round_label_archive;
    SmartPtr<IndexedResourceArchive> right_portrait_archive;
    SmartPtr<IndexedResourceArchive> left_portrait_archive;
    SmartPtr<IndexedResourceArchive> chicken_icon_archive;
    SmartPtr<IndexedResourceArchive> backdrop_archive;
    SmartPtr<IndexedResourceArchive> versus_badge_archive;
    HardwareBlendOwner blend;
    SmartPtr<IndexedResourceHandle> participant_handles[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> participant_parameters[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceHandle> spectator_handles[CHICKEN_SPECTATOR_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> spectator_parameters[CHICKEN_SPECTATOR_COUNT];
    IndexedResourceGroupResult spectator_groups[CHICKEN_SPECTATOR_COUNT];
    SmartPtr<IndexedResourceHandle> contestant_handles[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> contestant_parameters[CHICKEN_PARTICIPANT_COUNT];
    IndexedResourceGroupResult contestant_groups[CHICKEN_PARTICIPANT_COUNT];
    // Each handle and parameter block is owned separately. Resource groups borrow archive data.
    SmartPtr<IndexedResourceHandle> referee_handle;
    SmartPtr<IndexedResourceSpriteParameters> referee_parameters;
    IndexedResourceGroupResult referee_group;
    SmartPtr<IndexedResourceHandle> pause_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> pause_banner_parameters;
    IndexedResourceGroupResult pause_banner_group;
    SmartPtr<IndexedResourceHandle> effect_handles[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceSpriteParameters> effect_parameters[CHICKEN_PARTICIPANT_COUNT];
    IndexedResourceGroupResult effect_groups[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceHandle> round_label_handle;
    SmartPtr<IndexedResourceSpriteParameters> round_label_parameters;
    IndexedResourceGroupResult round_label_group;
    SmartPtr<IndexedResourceHandle> right_portrait_handle;
    SmartPtr<IndexedResourceSpriteParameters> right_portrait_parameters;
    IndexedResourceGroupResult right_portrait_group;
    SmartPtr<IndexedResourceHandle> left_portrait_handle;
    SmartPtr<IndexedResourceSpriteParameters> left_portrait_parameters;
    IndexedResourceGroupResult left_portrait_group;
    SmartPtr<IndexedResourceHandle> chicken_icon_handle;
    SmartPtr<IndexedResourceSpriteParameters> chicken_icon_parameters[CHICKEN_PARTICIPANT_COUNT];
    IndexedResourceGroupResult chicken_icon_groups[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceHandle> backdrop_handle;
    SmartPtr<IndexedResourceSpriteParameters> backdrop_parameters[CHICKEN_PARTICIPANT_COUNT];
    IndexedResourceGroupResult backdrop_groups[CHICKEN_PARTICIPANT_COUNT];
    SmartPtr<IndexedResourceHandle> versus_badge_handle;
    SmartPtr<IndexedResourceSpriteParameters> versus_badge_parameters;
    IndexedResourceGroupResult versus_badge_group;
    SmartPtr<IndexedResourceHandle> participant_shadow_handle;
    IndexedResourceGroupResult participant_shadow_group;
    SmartPtr<IndexedResourceHandle> default_shadow_handle;
    IndexedResourceGroupResult default_shadow_group;
    SmartPtr<IndexedResourceSpriteParameters> shadow_parameters[CHICKEN_SHADOW_COUNT];
    i32 phase;
    i32 round_index;
    ChickenFestivalEntrant player_entrant;
    bool won;
    u8 paused;
    bool finished;
    u8 show_instructions;
    u8 introduction_finished;
    char name_part[2 * CHICKEN_NAME_PAIRS_PER_PART + 1];
    u8 opponent_response_ticks;
    u8 demonstration_frame;
    u8 instruction_page;
    u8 opponent_indices[CHICKEN_ROUND_COUNT];
    // The arena renderer resolves a new animation when a requested frame changes.
    u32 contestant_frames[CHICKEN_PARTICIPANT_COUNT];
    u32 cached_contestant_frames[CHICKEN_PARTICIPANT_COUNT];
    u32 referee_frame;
    u32 cached_referee_frame;
    u8 starting_round;
    u8 action_choice_interval;
    u8 opponent_response_interval;
    u8 ai_turn_interval;
    u8 attack_check_limit;
    u8 attack_radius_pixels;
    u8 default_movement_step;
    u16 miss_step;
    u16 successful_attack_step;
    u16 knockback_step;
    u16 initial_hit_step;
    u16 clash_knockback_step;
    ChickenFestivalResponseThresholds response_thresholds[4];
    u16 cone_half_angle;
    u8 hit_duration;
    u8 miss_duration;
    u8 clash_win_duration;
    u8 clash_loss_duration;
};

extern "C" void UpdateChickenFestivalOpponentResponse(ChickenFestivalMinigameCore *);
extern "C" void TryStartChickenFestivalOpponentAttack(ChickenFestivalMinigameCore *);

extern "C" void UpdateChickenFestivalAttack(ChickenFestivalMinigameCore *, u8 index, u8 target_index);
extern "C" void ResolveChickenFestivalClash(ChickenFestivalMinigameCore *);

extern "C" void SelectChickenFestivalParticipantAction(ChickenFestivalSlot *);
extern "C" void UpdateChickenFestivalParticipantAction(ChickenFestivalMinigameCore *, u8 index);
extern "C" void ResetChickenFestivalParticipants(ChickenFestivalMinigameCore *);

extern "C" bool IsChickenFestivalTargetInCone(ChickenFestivalMinigameCore const *,
    u16 origin_x, u16 origin_y, i32 direction, u16 target_x, u16 target_y,
    u8 radius, u16 half_angle);

enum
{
    CHICKEN_FESTIVAL_CONTESTANT_NAME_COUNT = 20,
    CHICKEN_FESTIVAL_CONTESTANT_NAME_WIDTH = 13,
};

extern char const gText_ChickenFestival_EmptyEntrantName[];
// Contestant names have twenty fixed-width thirteen-byte rows.
extern char const gText_ChickenFestival_ContestantNames[CHICKEN_FESTIVAL_CONTESTANT_NAME_COUNT][CHICKEN_FESTIVAL_CONTESTANT_NAME_WIDTH];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsAnnouncement[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_FinalRoundAnnouncement[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationQuestion[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationNo[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_Start[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_Stop[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_WinnerSuffix[];
extern u16 const gChickenFestivalParticipantAnimations[4][6];
extern u8 const gChickenFestivalDirectionOffsets[4];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandQuestion[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandYes[];
#if defined(UNIFY_REGIONS) || defined(REGION_US)
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandAgain[];
#endif
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_Introduction[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_Rules[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_Encouragement[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_CautionAtRingEdge[];
extern char const gText_HarvestSpriteMiniGame_ChickenFestival_CautionLeavingRing[];
struct ChickenFestivalDecorationPosition {
    u32 x;
    u32 y;
};

extern ChickenFestivalDecorationPosition const gChickenFestivalArenaDecorationPositions[CHICKEN_DECORATION_COUNT];
extern u16 const gChickenFestivalSpectatorAnimations[CHICKEN_SPECTATOR_COUNT];
extern u16 const gChickenFestivalContestantAnimations[CHICKEN_ROUND_COUNT + 1][CHICKEN_CONTESTANT_POSE_COUNT];
extern u16 const gChickenFestivalRefereeAnimations[3];
extern ChickenFestivalDecorationPosition const gChickenFestivalResultDecorationPositions[CHICKEN_DECORATION_COUNT];

EXTERN_C
void ShowChickenFestivalInstruction(ChickenFestivalMinigameCore * core, u32 instruction);
EXTERN_C_END

#endif // SCENE_CHICKEN_FESTIVAL_HH
