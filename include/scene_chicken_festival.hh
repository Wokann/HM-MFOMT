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

    enum Direction {
        DIRECTION_UP = 0,
        DIRECTION_RIGHT = 1,
        DIRECTION_DOWN = 2,
        DIRECTION_LEFT = 3,
    };
    void Move();

    u32 state;                    /* +0x00 */
    u32 cached_state;             /* +0x04 */
    u32 direction;                /* +0x08 */
    u32 cached_direction;         /* +0x0C */
    u32 action_choice;            /* +0x10 */
    u32 flags;                    /* +0x14 */
    i32 ring_boundary_result;      /* +0x18 */
    u8 attack_frame;              /* +0x1C */
    u8 attack_check_timer;        /* +0x1D */
    ChickenFestivalPosition position; /* +0x1E, Q8.8 screen coordinates */
    u8 affection;                 /* +0x22 */
    u8 movement_step;             /* +0x23, Q8.8 increment */
    u8 reaction_timer;            /* +0x24 */
    u8 action_choice_timer;       /* +0x25 */
    u8 round_sprite_timer;        /* +0x26 */
    u8 ai_turn_ticks;             /* +0x27 */
    u8 ai_action_ticks;           /* +0x28 */
    u8 sprite_priority;           /* +0x29 */
    u16 sprite_y_q8;              /* +0x2A, state 5 sprite Y */
    u8 unk_2C[3];                 /* +0x2C, +0x2D used by the phase updater */
    u8 unk_2F;                    /* +0x2F */
    u8 unk_30;                    /* +0x30 */
    u8 unk_31;                    /* +0x31 */
    ChickenFestivalSlotPresentation presentation; /* +0x32 */
};

extern "C" void UpdateChickenFestivalAttackOffset(ChickenFestivalSlot *);

struct PACKED ChickenFestivalResponseThresholds {
    u8 high_affection;
    u8 low_affection;
};

struct ChickenFestivalMinigameCore;

struct ChickenFestivalMinigameScene : AScene {
    ChickenFestivalMinigameScene(ChickenFestivalEntrant const & entrant);
    virtual ~ChickenFestivalMinigameScene();
    virtual SceneTransitionOwner Run();
    bool HasWon() const;

    ChickenFestivalMinigameCore * core;
};

// Native allocation and constructor/destructor accesses verify this layout.
// Unrecovered fields remain RAM storage, not fabricated semantic objects.
struct ChickenFestivalMinigameCore : HardwareContext {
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
    ChickenFestivalSlot slots[2];
    // Each participant's twelve name bytes are drawn in three four-byte parts.
    UiTextTileBuffer<4> name_tiles[6];
    HardwareMusicPlayerSlot festival_audio;
    HardwareMusicPlayerSlot dialogue_audio;
    HardwareMusicPlayerSlot chicken_audio;
    HardwareMusicPlayerSlot round_audio;
    HardwareMusicPlayerSlot attention_audio;
    GameSceneTalkWindowOwner ui_state;
    ObjPaletteCollectionEntry effect_palette;
    ObjPaletteCollectionEntry pause_palette;
    ChickenFestivalPaletteSlot participant_palettes[2];
    ChickenFestivalPaletteSlot arena_palettes[8];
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
    SmartPtr<IndexedResourceHandle> participant_handles[2];
    SmartPtr<IndexedResourceSpriteParameters> participant_parameters[2];
    SmartPtr<IndexedResourceHandle> arena_handles[5];
    SmartPtr<IndexedResourceSpriteParameters> arena_parameters[5];
    IndexedResourceGroupResult arena_groups[5];
    SmartPtr<IndexedResourceHandle> round_sprite_handles[2];
    SmartPtr<IndexedResourceSpriteParameters> round_sprite_parameters[2];
    IndexedResourceGroupResult round_sprite_groups[2];
    // Each handle and parameter block is owned separately. Resource groups borrow archive data.
    SmartPtr<IndexedResourceHandle> match_sprite_handle;
    SmartPtr<IndexedResourceSpriteParameters> match_sprite_parameters;
    IndexedResourceGroupResult match_sprite_group;
    SmartPtr<IndexedResourceHandle> pause_banner_handle;
    SmartPtr<IndexedResourceSpriteParameters> pause_banner_parameters;
    IndexedResourceGroupResult pause_banner_group;
    SmartPtr<IndexedResourceHandle> effect_handles[2];
    SmartPtr<IndexedResourceSpriteParameters> effect_parameters[2];
    IndexedResourceGroupResult effect_groups[2];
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
    SmartPtr<IndexedResourceSpriteParameters> chicken_icon_parameters[2];
    IndexedResourceGroupResult chicken_icon_groups[2];
    SmartPtr<IndexedResourceHandle> backdrop_handle;
    SmartPtr<IndexedResourceSpriteParameters> backdrop_parameters[2];
    IndexedResourceGroupResult backdrop_groups[2];
    SmartPtr<IndexedResourceHandle> versus_badge_handle;
    SmartPtr<IndexedResourceSpriteParameters> versus_badge_parameters;
    IndexedResourceGroupResult versus_badge_group;
    SmartPtr<IndexedResourceHandle> participant_shadow_handle;
    IndexedResourceGroupResult participant_shadow_group;
    SmartPtr<IndexedResourceHandle> default_shadow_handle;
    IndexedResourceGroupResult default_shadow_group;
    SmartPtr<IndexedResourceSpriteParameters> shadow_parameters[10];
    i32 phase;
    i32 round_index;
    ChickenFestivalEntrant player_entrant;
    bool won;
    u8 paused;
    bool finished;
    u8 unk_B33[0xB35 - 0xB33];
    char name_part[5];
    u8 opponent_response_ticks;        /* +0xB3A */
    u8 unk_B3B[2];            /* +0xB3B */
    u8 opponent_indices[3];   /* +0xB3D */
    // The arena renderer resolves a new animation when a requested frame changes.
    u32 round_sprite_frames[2];        /* +0xB40 */
    u32 cached_round_sprite_frames[2]; /* +0xB48 */
    u32 match_sprite_frame;            /* +0xB50 */
    u32 cached_match_sprite_frame;     /* +0xB54 */
    u8 starting_round;
    u8 action_choice_interval;
    u8 opponent_response_interval;     /* +0xB5A */
    u8 ai_turn_interval;       /* +0xB5B */
    u8 cone_radii[2];            /* +0xB5C */
    u8 default_movement_step;    /* +0xB5E */
    u8 unk_B5F;
    u16 unk_B60;
    u16 unk_B62;
    u16 unk_B64;
    u16 unk_B66;
    u16 unk_B68;
    ChickenFestivalResponseThresholds response_thresholds[4]; /* +0xB6A */
    u16 cone_half_angle;        /* +0xB72 */
    u8 unk_B74;
    u8 unk_B75;
    u8 unk_B76;
    u8 unk_B77;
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

extern ChickenFestivalDecorationPosition const gChickenFestivalArenaDecorationPositions[8];
extern u16 const gChickenFestivalArenaAnimations[5];
extern u16 const gChickenFestivalRoundAnimations[4][4];
extern u16 const gChickenFestivalMatchAnimations[3];
extern ChickenFestivalDecorationPosition const gChickenFestivalResultDecorationPositions[8];

EXTERN_C
void ShowChickenFestivalInstruction(ChickenFestivalMinigameCore * core, u32 instruction);
EXTERN_C_END

#endif // SCENE_CHICKEN_FESTIVAL_HH
