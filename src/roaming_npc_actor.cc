#pragma implementation "roaming_npc_actor.cc"
#include "constants/animations.h"
#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "random.hh"
#include "roaming_npc_actor.hh"

#include <new>
#include "npc_locations.hh"
#include "game_object.hh"
#include "time_of_day_types.hh"

extern "C" char const gCppRuntimeError_EntityUiSecond[] =
    "Error";

// These weighted behavior-timing records share the animal-table layout.
// The fourth byte remains unnamed until a caller establishes its meaning.
extern "C" ActorBehaviorTiming const gSouthTownRoamingNpc1BehaviorTimings[] ALIGN(4) = {
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x32, 0x01, 0x02, 0x00 },
    { 0x1E, 0x01, 0x02, 0x00 },
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x64, 0x09, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};

// The following physical ROM range is byte-identical in both revisions.
// Keep address-derived names until a native caller establishes a semantic one.
extern "C" u16 const gSouthTownRoamingNpc1BehaviorAnimations[] = {
    ANIMATION_CHICKEN_IDLE,
    ANIMATION_CHICKEN_WALK,
    ANIMATION_CHICKEN_WAITING,
    ANIMATION_CHICKEN_REST,
    ANIMATION_CHICKEN_RETREAT,
    0,
};

extern "C" ActorBehaviorTiming const gSouthTownRoamingNpc2BehaviorTimings[] = {
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x2D, 0x01, 0x02, 0x00 },
    { 0x1E, 0x01, 0x02, 0x00 },
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x05, 0x01, 0x01, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x64, 0x09, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};

extern "C" u16 const gSouthTownRoamingNpc2BehaviorAnimations[] = {
    ANIMATION_COW_IDLE,
    ANIMATION_COW_WALK,
    ANIMATION_COW_STATIONARY_2,
    ANIMATION_COW_REST,
    ANIMATION_COW_SLEEP,
    ANIMATION_COW_STATIONARY_5,
    ANIMATION_COW_RETREAT,
    0,
};

extern "C" ActorBehaviorTiming const gYodelRanchHouseRoamingNpcBehaviorTimings[] = {
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x1E, 0x01, 0x02, 0x00 },
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x05, 0x01, 0x01, 0x00 },
    { 0x05, 0x01, 0x01, 0x00 },
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x05, 0x01, 0x01, 0x00 },
    { 0x0A, 0x01, 0x02, 0x00 },
    { 0x05, 0x01, 0x04, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x05, 0x01, 0x01, 0x00 },
    { 0x05, 0x01, 0x02, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x05, 0x01, 0x02, 0x00 },
    { 0x19, 0x01, 0x02, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x0A, 0x05, 0x03, 0x00 },
    { 0x3C, 0x08, 0x04, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};

extern "C" u16 const gYodelRanchHouseRoamingNpcBehaviorAnimations[] = {
    ANIMATION_YODEL_RANCH_DOG_IDLE,
    ANIMATION_YODEL_RANCH_DOG_WALK,
    ANIMATION_YODEL_RANCH_DOG_RUN,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_3,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_4,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_5,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_6,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_7,
    ANIMATION_YODEL_RANCH_DOG_SLEEP,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_9,
    ANIMATION_YODEL_RANCH_DOG_STATIONARY_10,
    ANIMATION_YODEL_RANCH_DOG_MOVE_11,
    ANIMATION_YODEL_RANCH_DOG_JUMP,
    0,
};

extern "C" ActorBehaviorTiming const gInnSecondFloorRoamingNpcBehaviorTimings[] = {
    { 0x28, 0x01, 0x02, 0x00 },
    { 0x1E, 0x01, 0x02, 0x00 },
    { 0x1E, 0x01, 0x02, 0x00 },
};

extern "C" u16 const gInnSecondFloorRoamingNpcBehaviorAnimations[] = {
    ANIMATION_INN_SECOND_FLOOR_VISITOR_IDLE,
    ANIMATION_INN_SECOND_FLOOR_VISITOR_WALK,
    ANIMATION_INN_SECOND_FLOOR_VISITOR_STATIONARY_2,
    0,
};

RoamingNpcActor::RoamingNpcActor(GameObject * game_object,
    ActorLocation * saved_location, u32 animation, u32 interaction_script_id)
    : AActorEntity(game_object, *saved_location, 2, animation),
      saved_location(saved_location), avoidance_box(0, 0),
      interaction_script_id(interaction_script_id), behavior_countdown(0), use_saved_location(true)
{
}

RoamingNpcActor::~RoamingNpcActor()
{
    *saved_location = GetLocation();
}

void RoamingNpcActor::SetRoamingSpeed(i32 speed)
{
    i32 x_speed = 0;
    i32 y_speed = 0;
    u8 direction = facing;

    switch (direction)
    {
    case 0:
        y_speed = speed;
        break;
    case 1:
        y_speed = -speed;
        break;
    case 2:
        x_speed = -speed;
        break;
    case 3:
        x_speed = speed;
        break;
    }

    x_speed_q16 = x_speed;
    y_speed_q16 = y_speed;
}

bool RoamingNpcActor::IsVisualAnimationComplete() const
{
    EntitySpriteController * sprite = static_cast<EntitySpriteController *>(visual_controller.Get());
    if (sprite != 0)
    {
        bool complete = false;
        IndexedResourceHandle const * animation = &sprite->sprite.handle;
        u32 active = 0;
        if (animation->remaining_frames_q8 != 0)
            active = animation->playback_step_q8 != 0;
        if (active == 0 || WouldIndexedResourceHandleWrap(animation))
            complete = true;
        return complete;
    }
    return true;
}

void RoamingNpcActor::ApplyRoamingMovement(ActorMovementBounds * bounds)
{
    ActorMovementBounds & limits = *bounds;
    i32 old_x_q16 = x_q16;
    i32 old_y_q16 = y_q16;
    i32 next_x_q16 = old_x_q16 + x_speed_q16;
    i32 next_y_q16 = old_y_q16 + y_speed_q16;
    i32 old_x = old_x_q16 >> 16;
    i32 old_y = old_y_q16 >> 16;
    i32 dy = (next_y_q16 >> 16) - old_y;
    i32 dx = (next_x_q16 >> 16) - old_x;
    if (dy > 0 && dy > limits.GetDown())
        next_y_q16 = (old_y + limits.GetDown()) << 16;
    if (dy < 0 && dy < limits.GetUp())
        next_y_q16 = (old_y + limits.GetUp()) << 16;
    if (dx < 0 && dx < limits.GetLeft())
        next_x_q16 = (old_x + limits.GetLeft()) << 16;
    if (dx > 0 && dx > limits.GetRight())
        next_x_q16 = (old_x + limits.GetRight()) << 16;
    x_q16 = next_x_q16;
    y_q16 = next_y_q16;
}

void RoamingNpcActor::SetAvoidanceBox(Box const & box)
{
    avoidance_box = box;
}

void RoamingNpcActor::ClearAvoidanceBox()
{
    Box empty(0, 0);
    avoidance_box = empty;
}

void RoamingNpcActor::Update(EntityUpdateContext const & context)
{
    GameObject * world = GetGameWorld(*this);
    u32 map = GetMap();
    if (world->GetCurrentMapId() == map) {
        MapTerrainView const & terrain = world->GetMapTerrain(map);
        Box const & box = GetBox();
        ActorMovementBounds bounds(terrain, box, 32);
        AEntity * player = game_object->GetEntity(ENTITY_PLAYER);
        if (player != nullptr && player->GetMap() == map)
            bounds.ClipAgainstBox(player->GetBox(), 0);
        AEntity * basket = game_object->GetEntity(ENTITY_BASKET);
        if (basket != nullptr && basket->GetMap() == map)
            bounds.ClipAgainstBox(basket->GetBox(), 0);
        Box const & avoidance = avoidance_box;
        if (avoidance.x2 - avoidance.x1 > 0 && avoidance.y2 - avoidance.y1 > 0)
            bounds.ClipAgainstBox(avoidance, 0);
        u32 remaining = behavior_countdown;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            if ((dx < 0 && bounds.GetLeft() >= 0)
                || (dx > 0 && bounds.GetRight() <= 0)
                || (dy < 0 && bounds.GetUp() >= 0)
                || (dy > 0 && bounds.GetDown() <= 0))
                remaining = 0;
            else
                --remaining;
        } else {
            remaining = SelectNextBehavior();
        }
        behavior_countdown = remaining;
        ApplyRoamingMovement(&bounds);
    }
    if (animation_countdown != 0)
        --animation_countdown;
    else
        animation_countdown = animation_reload;
    if (visual_controller.Get() != nullptr)
        visual_controller->Update();
}

u32 RoamingNpcActor::GetInteractionScriptId()
{
    return interaction_script_id;
}

void RoamingNpcActor::RefreshVisualController()
{
    if (!use_saved_location)
        ResetLocation();
    behavior_countdown = 0;
    AEntity::RefreshVisualController();
}

void RoamingNpcActor::ReleaseVisualController()
{
    AEntity::ReleaseVisualController();
    use_saved_location = false;
}

Box RoamingNpcActor::GetBox() const
{
    return Box(-7, -9, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

static inline ActorBehaviorTiming const & SelectRoamingBehavior(
    ActorBehaviorTiming const * table, u32 count, u32 & behavior)
{
    u32 index = SelectActorBehaviorTimingIndex(table, count);
    ActorBehaviorTiming const & timing = table[index];
    behavior = index;
    return timing;
}

u32 SouthTownRoamingNpc1::SelectNextBehavior()
{
    u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
    u32 night = 0;
    if (hour - 6 > 14)
        night = 1;
    ActorBehaviorTiming const * table = gSouthTownRoamingNpc1BehaviorTimings + night * 5;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, 5, behavior);
    u32 duration = timing.SelectDuration(60);
    u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
    if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK) {
        i32 new_facing = GetRelativeFacing(GetFacing(), relative);
        SetFacingIfChanged(new_facing);
    }
    SetRoamingSpeed(GetBehaviorSpeed(behavior));
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    return duration;
}

EntityVisualController * SouthTownRoamingNpc1::CreateVisualController()
{
    return new EntitySpriteController(this, 2, WORLD_PALETTE_CHICKEN,
        ENTITY_AUX_RENDER_SMALL_ANIMAL, ENTITY_EFFECT_OFFSET_CHICKEN,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void SouthTownRoamingNpc1::ResetLocation()
{
    GameStateClock const & clock = *GetGameWorld(*this)->GetClock();
    u32 hour = clock.calendar.time.clock_hour;
    if (hour - 6 <= 9) {
        GameWeekday weekday = clock.calendar.GetWeekday();
        if (weekday.value != DAY_OF_WEEK_SUNDAY && clock.weather_today == WEATHER_SUNNY) {
            ActorLocation location;
            InitializeSouthTownNpcLocation1(&location, index);
            SetLocation(location);
            u32 animation = GetBehaviorAnimation(0);
            if (anim_id != animation)
                SetAnim(animation);
            return;
        }
    }
    PutOutOfTown();
}

u32 SouthTownRoamingNpc1::GetBehaviorAnimation(u32 behavior) const
{
    return gSouthTownRoamingNpc1BehaviorAnimations[behavior];
}

i32 SouthTownRoamingNpc1::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior)
    {
    case 1:
        return 0x8000;
    default:
        return 0;
    }
}

u32 SouthTownRoamingNpc2::SelectNextBehavior()
{
    u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
    u32 night = 0;
    if (hour - 6 > 14)
        night = 1;
    ActorBehaviorTiming const * table = gSouthTownRoamingNpc2BehaviorTimings + night * 7;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, 7, behavior);
    u32 duration = timing.SelectDuration(60);
    u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
    if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK) {
        i32 new_facing = GetRelativeFacing(GetFacing(), relative);
        SetFacingIfChanged(new_facing);
    }
    SetRoamingSpeed(GetBehaviorSpeed(behavior));
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    return duration;
}

EntityVisualController * SouthTownRoamingNpc2::CreateVisualController()
{
    return new EntitySpriteController(this, 4, WORLD_PALETTE_COW,
        ENTITY_AUX_RENDER_LIVESTOCK, ENTITY_EFFECT_OFFSET_COW,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void SouthTownRoamingNpc2::ResetLocation()
{
    GameStateClock const & clock = *GetGameWorld(*this)->GetClock();
    u32 hour = clock.calendar.time.clock_hour;
    if (hour - 6 <= 9) {
        GameWeekday weekday = clock.calendar.GetWeekday();
        if (weekday.value != DAY_OF_WEEK_MONDAY && clock.weather_today == WEATHER_SUNNY) {
            ActorLocation location;
            InitializeSouthTownNpcLocation2(&location, index);
            SetLocation(location);
            u32 animation = GetBehaviorAnimation(0);
            if (anim_id != animation)
                SetAnim(animation);
            return;
        }
    }
    PutOutOfTown();
}

u32 SouthTownRoamingNpc2::GetBehaviorAnimation(u32 behavior) const
{
    return gSouthTownRoamingNpc2BehaviorAnimations[behavior];
}

i32 SouthTownRoamingNpc2::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior)
    {
    case 1:
        return 0x8000;
    default:
        return 0;
    }
}

u32 YodelRanchHouseRoamingNpc::SelectNextBehavior()
{
    u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
    u32 night = 0;
    if (hour - 6 > 14)
        night = 1;
    ActorBehaviorTiming const * table = gYodelRanchHouseRoamingNpcBehaviorTimings + night * 13;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, 13, behavior);
    u32 duration = timing.SelectDuration(60);
    u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
    if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK) {
        i32 new_facing = GetRelativeFacing(GetFacing(), relative);
        SetFacingIfChanged(new_facing);
    }
    SetRoamingSpeed(GetBehaviorSpeed(behavior));
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    return duration;
}

EntityVisualController * YodelRanchHouseRoamingNpc::CreateVisualController()
{
    return new EntitySpriteController(this, 2, WORLD_PALETTE_DYNAMIC,
        ENTITY_AUX_RENDER_SMALL_ANIMAL, ENTITY_EFFECT_OFFSET_DOG,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void YodelRanchHouseRoamingNpc::ResetLocation()
{
    ActorLocation location;
    InitializeYodelRanchHouseNpcLocation(&location);
    SetLocation(location);
    u32 animation = GetBehaviorAnimation(0);
    if (anim_id != animation)
        SetAnim(animation);
}

u32 YodelRanchHouseRoamingNpc::GetBehaviorAnimation(u32 behavior) const
{
    return gYodelRanchHouseRoamingNpcBehaviorAnimations[behavior];
}

i32 YodelRanchHouseRoamingNpc::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 12:
    default:
        return 0;
    case 1:
        return 0x8000;
    case 2:
    case 11:
        return 0x10000;
    }
}

u32 InnSecondFloorRoamingNpc::SelectNextBehavior()
{
    ActorBehaviorTiming const * table = gInnSecondFloorRoamingNpcBehaviorTimings;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, 3, behavior);
    u32 duration = timing.SelectDuration(60);
    u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
    if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK) {
        i32 new_facing = GetRelativeFacing(GetFacing(), relative);
        SetFacingIfChanged(new_facing);
    }
    SetRoamingSpeed(GetBehaviorSpeed(behavior));
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    return duration;
}

EntityVisualController * InnSecondFloorRoamingNpc::CreateVisualController()
{
    return new EntitySpriteController(this, 2, WORLD_PALETTE_DYNAMIC,
        ENTITY_AUX_RENDER_SMALL_ANIMAL, ENTITY_EFFECT_OFFSET_DOG,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void InnSecondFloorRoamingNpc::ResetLocation()
{
    ActorLocation location;
    InitializeInnSecondFloorNpcLocation(&location);
    SetLocation(location);
    u32 animation = GetBehaviorAnimation(0);
    if (anim_id != animation)
        SetAnim(animation);
}

u32 InnSecondFloorRoamingNpc::GetBehaviorAnimation(u32 behavior) const
{
    return gInnSecondFloorRoamingNpcBehaviorAnimations[behavior];
}

i32 InnSecondFloorRoamingNpc::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior)
    {
    case 1:
        return 0x8000;
    default:
        return 0;
    }
}

#pragma interface "roaming_npc_actor.cc"
inline SouthTownRoamingNpc1::SouthTownRoamingNpc1(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_CHICKEN_IDLE, 0),
      index(index)
{
    SetAvoidanceBox(Box(0, 0, 56, 16, 352, 216));
}

inline SouthTownRoamingNpc2::SouthTownRoamingNpc2(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_COW_IDLE, 11),
      index(index)
{
    SetAvoidanceBox(Box(0, 0, 328, 8, 920, 288));
}

inline YodelRanchHouseRoamingNpc::YodelRanchHouseRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_YODEL_RANCH_DOG_IDLE, 12)
{
}

inline InnSecondFloorRoamingNpc::InnSecondFloorRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_INN_SECOND_FLOOR_VISITOR_IDLE, 10)
{
}

RoamingNpcActor * CreateSouthTownRoamingNpc1(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
{
    return new SouthTownRoamingNpc1(game_object, saved_location, index);
}

RoamingNpcActor * CreateSouthTownRoamingNpc2(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
{
    return new SouthTownRoamingNpc2(game_object, saved_location, index);
}

RoamingNpcActor * CreateYodelRanchHouseRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location)
{
    return new YodelRanchHouseRoamingNpc(game_object, saved_location);
}

RoamingNpcActor * CreateInnSecondFloorRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location)
{
    return new InnSecondFloorRoamingNpc(game_object, saved_location);
}
