#ifndef HARVEST_SPRITE_HH
#define HARVEST_SPRITE_HH

#include "constants/harvest_sprites.h"
#include "prelude.h"

#include "npc.hh"
#include "unknown_types.hh"

enum HarvestSpriteIndex {
    HARVEST_SPRITE_STAID = 0,
    HARVEST_SPRITE_NAPPY = 1,
    HARVEST_SPRITE_BOLD = 2,
    HARVEST_SPRITE_CHEF = 3,
    HARVEST_SPRITE_AQUA = 4,
    HARVEST_SPRITE_HOGGY = 5,
    HARVEST_SPRITE_TIMID = 6,
    HARVEST_SPRITE_COUNT,
};

enum {
    HARVEST_SPRITE_TASK_COUNT = HARVEST_SPRITE_TASK_NONE,
    HARVEST_SPRITE_TASK_EXPERIENCE_MAX = 255,
    HARVEST_SPRITE_MINIGAME_EXPERIENCE_MAX = 31,
};

// A win counts toward the next difficulty and the current task experience change.
enum {
    SPRITE_GAME_LEVEL_2_MIN_WINS = 3,
    SPRITE_GAME_LEVEL_3_MIN_WINS = 6,
    SPRITE_GAME_LEVEL_4_MIN_WINS = 9,
    SPRITE_GAME_LEVEL_5_MIN_WINS = 11,
    SPRITE_GAME_LEVEL_6_MIN_WINS = 14,
    SPRITE_GAME_LEVEL_7_MIN_WINS = 17,
    SPRITE_GAME_LEVEL_8_MIN_WINS = 20,
    SPRITE_GAME_LEVEL_COUNT = 8,
};

enum HarvestSpriteWorkTargetKind {
    HARVEST_SPRITE_TARGET_NONE = 0,
    HARVEST_SPRITE_TARGET_WATER_PLOT = 1,
    HARVEST_SPRITE_TARGET_HARVEST_PLOT = 2,
    HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH = 3,
    HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH = 4,
    HARVEST_SPRITE_TARGET_PREGNANCY_STALL_TROUGH = 5,
    HARVEST_SPRITE_TARGET_BARN_ANIMAL = 6,
    HARVEST_SPRITE_TARGET_CHICKEN = 7,
    HARVEST_SPRITE_TARGET_EGG = 8,
};

// Shared reservations used when selecting the seven sprites' work targets.
// Plot targets use bits 8-23 as a coordinate pair; indexed targets use bits
// 8-15 as a slot. Kind and spare bits share the original first byte.
// Construction clears only the kind and leaves all other storage untouched.
struct HarvestSpriteWorkTarget
{
    HarvestSpriteWorkTarget() { kind = HARVEST_SPRITE_TARGET_NONE; }

    HarvestSpriteWorkTargetKind kind : 4;
    u32 : 4;
    u32 x_or_index : 8;
    u32 y : 8;
    u8 work_target_unknown_bytes[5];
};


bool operator==(HarvestSpriteWorkTarget const & left, HarvestSpriteWorkTarget const & right);
bool HasHarvestSpriteWorkTarget(HarvestSpriteWorkTarget const * targets, HarvestSpriteWorkTarget const & value);
void SetHarvestSpriteWorkTarget(HarvestSpriteWorkTarget * targets, u32 slot, HarvestSpriteWorkTarget const & value);
void ClearHarvestSpriteWorkTarget(HarvestSpriteWorkTarget * targets, u32 slot);

// The movement state updates its timer by halfword and its behavior and
// target-attempt countdown by byte. State changes copy the whole word.
struct ALIGN(4) HarvestSpriteWorkStateData
{
    u16 frames_remaining;
    u8 wander_behavior;
    u8 wander_cycles_until_target;
};

struct HarvestSprite : public Npc
{
    enum WorkState
    {
        WORK_AT_HUT,
        WORK_ENTERING_FARM,
        WORK_WANDERING,
        WORK_APPROACHING_TARGET,
        WORK_AFTER_TASK_DELAY,
        WORK_RETURNING_HOME,
    };

    HarvestSprite(ActorLocation const & location);

    HarvestSpriteTask GetCurrentTask(void) const;
    u32 GetWorkDaysLeft(void) const;
    u32 GetTaskExperience(HarvestSpriteTask task) const;
    bool HasPlayedMinigameToday(void) const;
    u32 GetMinigameExperience(HarvestSpriteTask task) const;
    void AddTaskExperience(HarvestSpriteTask task, int amount);
    void StartTask(HarvestSpriteTask task, int days);
    void EndTaskAfterToday(void);
    void SetPlayedMinigame(HarvestSpriteTask task, bool succeeded);
    void TaskDayUpdate(void);
    void DayUpdate(void);
    // Native callers pass opaque stack data. These setters do not read it;
    // retain the pointer ABI without guessing the original tag type.
    void SetAtHutState(void const *);
    void SetEnteringFarmState(void const *);
    void SetWorkMovementState(HarvestSpriteWorkStateData const & data);
    void SetWorkTargetState(HarvestSpriteWorkStateData const & data);
    void SetPostTaskDelayState(HarvestSpriteWorkStateData const & data);
    void SetReturningHomeState(void const *);

    /* +14 */ u8 task_experience[HARVEST_SPRITE_TASK_COUNT];
    /* +17 */ u8 minigame_experience[HARVEST_SPRITE_TASK_COUNT];
    /* +1A */ HarvestSpriteTask current_task : 2;
    /* +1A */ u32 work_days_left : 3;
    /* +1A */ bool played_minigame : 1;
    /* +1C */ u32 work_state;
    /* +20 */ HarvestSpriteWorkStateData work_state_data;
};

// The hut initializer reads three bytes from each four-byte record.
// The last byte is natural record alignment, not a separate runtime field.
struct ALIGN(4) HarvestSpriteHutPosition
{
    u8 x;
    u8 y;
    u8 facing;
};


extern "C" HarvestSpriteHutPosition const gHarvestSpriteHutPositions[HARVEST_SPRITE_COUNT];


// Slots outside the seven native hut positions use (0, 0), facing down.
ActorLocation * InitializeHarvestSpriteHutLocation(ActorLocation * location, u32 slot);

#endif // HARVEST_SPRITE_HH
