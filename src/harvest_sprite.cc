#include "constants/entities.h"
#include "constants/maps.h"
#include "harvest_sprite.hh"

#include <stdlib.h>
#include <algorithm>

extern template HarvestSpriteWorkTarget const * std::find(
    HarvestSpriteWorkTarget const *, HarvestSpriteWorkTarget const *,
    HarvestSpriteWorkTarget const &);


// Positions inside MAP_HARVEST_SPRITES_HUT, in the native sprite-slot order.
// Each record's trailing byte is supplied by its four-byte type alignment.
extern "C" HarvestSpriteHutPosition const gHarvestSpriteHutPositions[HARVEST_SPRITE_COUNT] = {
    { 200, 104, FACING_LEFT },
    { 80 , 96 , FACING_DOWN },
    { 160, 96 , FACING_DOWN },
    { 40 , 112, FACING_RIGHT },
    { 196, 168, FACING_LEFT },
    { 200, 152, FACING_LEFT },
    { 40 , 152, FACING_RIGHT },
};

HarvestSprite::HarvestSprite(ActorLocation const & location)
    : Npc(location)
{
    current_task = HARVEST_SPRITE_TASK_NONE;
    work_days_left = 0;
    played_minigame = false;
    work_state = WORK_AT_HUT;

    task_experience[HARVEST_SPRITE_TASK_HARVEST] = 0;
    task_experience[HARVEST_SPRITE_TASK_WATER] = 0;
    task_experience[HARVEST_SPRITE_TASK_ANIMALS] = 0;

    minigame_experience[HARVEST_SPRITE_TASK_HARVEST] = 0;
    minigame_experience[HARVEST_SPRITE_TASK_WATER] = 0;
    minigame_experience[HARVEST_SPRITE_TASK_ANIMALS] = 0;
}

HarvestSpriteTask HarvestSprite::GetCurrentTask() const
{
    return current_task;
}

u32 HarvestSprite::GetWorkDaysLeft() const
{
    return work_days_left;
}

u32 HarvestSprite::GetTaskExperience(HarvestSpriteTask task) const
{
    if (task >= 0 && task < HARVEST_SPRITE_TASK_NONE)
        return task_experience[task];
    else
        return 0;
}

bool HarvestSprite::HasPlayedMinigameToday() const
{
    return played_minigame;
}

u32 HarvestSprite::GetMinigameExperience(HarvestSpriteTask task) const
{
    if (task >= 0 && task < HARVEST_SPRITE_TASK_NONE)
        return minigame_experience[task];
    else
        return 0;
}

void HarvestSprite::AddTaskExperience(HarvestSpriteTask task, int amount)
{
    if (task >= 0 && task < HARVEST_SPRITE_TASK_NONE)
    {
        u32 total = task_experience[task] + amount;

        if (static_cast<int>(total) < 0)
            total = 0;
        else if (total > HARVEST_SPRITE_TASK_EXPERIENCE_MAX)
            total = HARVEST_SPRITE_TASK_EXPERIENCE_MAX;

        task_experience[task] = total;
    }
}

void HarvestSprite::StartTask(HarvestSpriteTask task, int days)
{
    current_task = task;
    work_days_left = days;
}

void HarvestSprite::EndTaskAfterToday()
{
    work_days_left = HARVEST_SPRITE_WORK_ONE_DAY;
}

void HarvestSprite::SetPlayedMinigame(HarvestSpriteTask task, bool succeeded)
{
    played_minigame = true;

    if (succeeded && minigame_experience[task] != HARVEST_SPRITE_MINIGAME_EXPERIENCE_MAX)
        minigame_experience[task]++;

    int experience_delta;

    if (minigame_experience[task] < SPRITE_GAME_LEVEL_3_MIN_WINS)
        experience_delta = 1;
    else if (minigame_experience[task] < SPRITE_GAME_LEVEL_5_MIN_WINS)
        experience_delta = 2;
    else if (minigame_experience[task] < SPRITE_GAME_LEVEL_7_MIN_WINS)
        experience_delta = 3;
    else
        experience_delta = 4;

    if (!succeeded)
        experience_delta = -experience_delta;

    AddTaskExperience(task, experience_delta);
    AddFriendship(1);
}

void HarvestSprite::TaskDayUpdate()
{
    if (work_days_left)
    {
        work_days_left--;

        if (work_days_left == 0)
            current_task = HARVEST_SPRITE_TASK_NONE;

        SubtractFriendship(2);
    }
}

void HarvestSprite::DayUpdate()
{
    Npc::DayUpdate(rand() % 100);
    played_minigame = false;
}

void HarvestSprite::SetAtHutState(void const *)
{
    work_state = WORK_AT_HUT;
}

void HarvestSprite::SetEnteringFarmState(void const *)
{
    work_state = WORK_ENTERING_FARM;
}

void HarvestSprite::SetWorkMovementState(HarvestSpriteWorkStateData const & data)
{
    work_state_data = data;
    work_state = WORK_WANDERING;
}

void HarvestSprite::SetWorkTargetState(HarvestSpriteWorkStateData const & data)
{
    work_state_data = data;
    work_state = WORK_APPROACHING_TARGET;
}

void HarvestSprite::SetPostTaskDelayState(HarvestSpriteWorkStateData const & data)
{
    work_state_data = data;
    work_state = WORK_AFTER_TASK_DELAY;
}

void HarvestSprite::SetReturningHomeState(void const *)
{
    work_state = WORK_RETURNING_HOME;
}

ActorLocation * InitializeHarvestSpriteHutLocation(ActorLocation * location, u32 slot)
{
    // Only the six-byte position and facing are assigned. As in the other
    // native location initializers, destination padding is left untouched.
    if (slot < HARVEST_SPRITE_COUNT) {
        HarvestSpriteHutPosition const * positions = gHarvestSpriteHutPositions;
        HarvestSpriteHutPosition const & entry = *(positions + slot);
        Location position(MAP_HARVEST_SPRITES_HUT, entry.x, entry.y);
        u8 facing = entry.facing;
        *static_cast<Location *>(location) = position;
        location->facing = facing;
    } else {
        *static_cast<Location *>(location) = Location(MAP_HARVEST_SPRITES_HUT, 0, 0);
        location->facing = FACING_DOWN;
    }
    return location;
}

bool operator==(HarvestSpriteWorkTarget const & left, HarvestSpriteWorkTarget const & right)
{
    u32 kind = left.kind;
    if (kind != right.kind)
        return false;
    switch (kind) {
    case HARVEST_SPRITE_TARGET_NONE:
        return true;
    case HARVEST_SPRITE_TARGET_WATER_PLOT:
    case HARVEST_SPRITE_TARGET_HARVEST_PLOT:
        return left.x_or_index == right.x_or_index && left.y == right.y;
    case HARVEST_SPRITE_TARGET_CHICKEN_FEED_TROUGH:
    case HARVEST_SPRITE_TARGET_BARN_FEED_TROUGH:
    case HARVEST_SPRITE_TARGET_BARN_ANIMAL:
    case HARVEST_SPRITE_TARGET_CHICKEN:
    case HARVEST_SPRITE_TARGET_EGG:
        return left.x_or_index == right.x_or_index;
    default:
        // The native comparison excludes pregnancy-stall troughs.
        return false;
    }
}

bool HasHarvestSpriteWorkTarget(HarvestSpriteWorkTarget const * targets, HarvestSpriteWorkTarget const & value)
{
    HarvestSpriteWorkTarget const * end = targets + HARVEST_SPRITE_COUNT;
    return std::find(targets, end, value) != end;
}

void SetHarvestSpriteWorkTarget(HarvestSpriteWorkTarget * targets, u32 slot, HarvestSpriteWorkTarget const & value)
{
    // Native callers provide the slot; no bounds clamp is performed here.
    targets[slot] = value;
}

void ClearHarvestSpriteWorkTarget(HarvestSpriteWorkTarget * targets, u32 slot)
{
    // This assigns a new empty record, not an in-place clear of just the nibble.
    // Uninitialized payload/spare bits therefore follow the native temporary.
    targets[slot] = HarvestSpriteWorkTarget();
}
