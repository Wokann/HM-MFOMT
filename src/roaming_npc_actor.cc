#pragma implementation "roaming_npc_actor.cc"
#include "constants/animations.h"
#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/weather.h"
#include "barn_animal.hh"
#include "chicken.hh"
#include "mfomt_scripts.h"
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
extern "C" ActorBehaviorTiming const gSouthTownChickenBehaviorTimings[] ALIGN(4) = {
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

extern "C" u16 const gSouthTownChickenBehaviorAnimations[] = {
    ANIMATION_CHICKEN_IDLE,
    ANIMATION_CHICKEN_WALK,
    ANIMATION_CHICKEN_WAITING,
    ANIMATION_CHICKEN_REST,
    ANIMATION_CHICKEN_RETREAT,
    0,
};

extern "C" ActorBehaviorTiming const gSouthTownCowBehaviorTimings[] = {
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

extern "C" u16 const gSouthTownCowBehaviorAnimations[] = {
    ANIMATION_COW_IDLE,
    ANIMATION_COW_WALK,
    ANIMATION_COW_STATIONARY_2,
    ANIMATION_COW_REST,
    ANIMATION_COW_SLEEP,
    ANIMATION_COW_STATIONARY_5,
    ANIMATION_COW_RETREAT,
    0,
};

extern "C" ActorBehaviorTiming const gHannahBehaviorTimings[] = {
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

extern "C" u16 const gHannahBehaviorAnimations[] = {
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
    case FACING_DOWN:
        y_speed = speed;
        break;
    case FACING_UP:
        y_speed = -speed;
        break;
    case FACING_LEFT:
        x_speed = -speed;
        break;
    case FACING_RIGHT:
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

u32 SouthTownChicken::SelectNextBehavior()
{
    u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
    u32 night = 0;
    if (hour - 6 > 14)
        night = 1;
    ActorBehaviorTiming const * table = gSouthTownChickenBehaviorTimings + night * CHICKEN_BEHAVIOR_COUNT;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, CHICKEN_BEHAVIOR_COUNT, behavior);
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

EntityVisualController * SouthTownChicken::CreateVisualController()
{
    return new EntitySpriteController(this, 2, WORLD_PALETTE_CHICKEN,
        ENTITY_AUX_RENDER_SMALL_ANIMAL, ENTITY_EFFECT_OFFSET_CHICKEN,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void SouthTownChicken::ResetLocation()
{
    GameStateClock const & clock = *GetGameWorld(*this)->GetClock();
    u32 hour = clock.calendar.time.clock_hour;
    if (hour - 6 <= 9) {
        GameWeekday weekday = clock.calendar.GetWeekday();
        if (weekday.value != DAY_OF_WEEK_SUNDAY && clock.weather_today == WEATHER_SUNNY) {
            ActorLocation location;
            InitializeSouthTownChickenLocation(&location, index);
            SetLocation(location);
            u32 animation = GetBehaviorAnimation(0);
            if (anim_id != animation)
                SetAnim(animation);
            return;
        }
    }
    PutOutOfTown();
}

u32 SouthTownChicken::GetBehaviorAnimation(u32 behavior) const
{
    return gSouthTownChickenBehaviorAnimations[behavior];
}

i32 SouthTownChicken::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior)
    {
    case CHICKEN_BEHAVIOR_WALK:
        return 0x8000;
    default:
        return 0;
    }
}

u32 SouthTownCow::SelectNextBehavior()
{
    u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
    u32 night = 0;
    if (hour - 6 > 14)
        night = 1;
    ActorBehaviorTiming const * table = gSouthTownCowBehaviorTimings + night * BARN_ANIMAL_BEHAVIOR_COUNT;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, BARN_ANIMAL_BEHAVIOR_COUNT, behavior);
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

EntityVisualController * SouthTownCow::CreateVisualController()
{
    return new EntitySpriteController(this, 4, WORLD_PALETTE_COW,
        ENTITY_AUX_RENDER_LIVESTOCK, ENTITY_EFFECT_OFFSET_COW,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void SouthTownCow::ResetLocation()
{
    GameStateClock const & clock = *GetGameWorld(*this)->GetClock();
    u32 hour = clock.calendar.time.clock_hour;
    if (hour - 6 <= 9) {
        GameWeekday weekday = clock.calendar.GetWeekday();
        if (weekday.value != DAY_OF_WEEK_MONDAY && clock.weather_today == WEATHER_SUNNY) {
            ActorLocation location;
            InitializeSouthTownCowLocation(&location, index);
            SetLocation(location);
            u32 animation = GetBehaviorAnimation(0);
            if (anim_id != animation)
                SetAnim(animation);
            return;
        }
    }
    PutOutOfTown();
}

u32 SouthTownCow::GetBehaviorAnimation(u32 behavior) const
{
    return gSouthTownCowBehaviorAnimations[behavior];
}

i32 SouthTownCow::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior)
    {
    case BARN_ANIMAL_BEHAVIOR_WALK:
        return 0x8000;
    default:
        return 0;
    }
}

u32 HannahActor::SelectNextBehavior()
{
    u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
    u32 night = 0;
    if (hour - 6 > 14)
        night = 1;
    ActorBehaviorTiming const * table = gHannahBehaviorTimings + night * BEHAVIOR_COUNT;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, BEHAVIOR_COUNT, behavior);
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

EntityVisualController * HannahActor::CreateVisualController()
{
    return new EntitySpriteController(this, 2, WORLD_PALETTE_DYNAMIC,
        ENTITY_AUX_RENDER_SMALL_ANIMAL, ENTITY_EFFECT_OFFSET_DOG,
        ACTOR_SPRITE_PRIORITY_UNIFORM, false);
}

void HannahActor::ResetLocation()
{
    ActorLocation location;
    InitializeHannahLocation(&location);
    SetLocation(location);
    u32 animation = GetBehaviorAnimation(0);
    if (anim_id != animation)
        SetAnim(animation);
}

u32 HannahActor::GetBehaviorAnimation(u32 behavior) const
{
    return gHannahBehaviorAnimations[behavior];
}

i32 HannahActor::GetBehaviorSpeed(u32 behavior) const
{
    switch (behavior) {
    case IDLE:
    case STATIONARY_3:
    case STATIONARY_4:
    case STATIONARY_5:
    case STATIONARY_6:
    case STATIONARY_7:
    case SLEEP:
    case STATIONARY_9:
    case STATIONARY_10:
    case JUMP:
    default:
        return 0;
    case WALK:
        return 0x8000;
    case RUN:
    case MOVE_11:
        return 0x10000;
    }
}

u32 InnSecondFloorRoamingNpc::SelectNextBehavior()
{
    ActorBehaviorTiming const * table = gInnSecondFloorRoamingNpcBehaviorTimings;
    u32 behavior;
    ActorBehaviorTiming const & timing = SelectRoamingBehavior(table, BEHAVIOR_COUNT, behavior);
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
    case WALK:
        return 0x8000;
    default:
        return 0;
    }
}

#pragma interface "roaming_npc_actor.cc"
inline SouthTownChicken::SouthTownChicken(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_CHICKEN_IDLE, 0),
      index(index)
{
    SetAvoidanceBox(Box(0, 0, 56, 16, 352, 216));
}

inline SouthTownCow::SouthTownCow(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_COW_IDLE,
          EventScript_0011_FarmEvent_Cow_DoingWellMessage),
      index(index)
{
    SetAvoidanceBox(Box(0, 0, 328, 8, 920, 288));
}

inline HannahActor::HannahActor(GameObject * game_object,
    ActorLocation * saved_location)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_YODEL_RANCH_DOG_IDLE,
          EventScript_0012_FarmEvent_Dog_IntroduceToHannah)
{
}

inline InnSecondFloorRoamingNpc::InnSecondFloorRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location)
    : RoamingNpcActor(game_object, saved_location, ANIMATION_INN_SECOND_FLOOR_VISITOR_IDLE,
          EventScript_0010_FarmEvent_Livestock_StatusNoWorriesMessage)
{
}

RoamingNpcActor * CreateSouthTownChicken(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
{
    return new SouthTownChicken(game_object, saved_location, index);
}

RoamingNpcActor * CreateSouthTownCow(GameObject * game_object,
    ActorLocation * saved_location, u32 index)
{
    return new SouthTownCow(game_object, saved_location, index);
}

RoamingNpcActor * CreateHannahActor(GameObject * game_object,
    ActorLocation * saved_location)
{
    return new HannahActor(game_object, saved_location);
}

RoamingNpcActor * CreateInnSecondFloorRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location)
{
    return new InnSecondFloorRoamingNpc(game_object, saved_location);
}
