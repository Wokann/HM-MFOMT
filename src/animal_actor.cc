#include "constants/animations.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/weather.h"
#include "animal_actor.hh"
#include <stdlib.h>
#include "player_actor.hh"
#include "world_prop_entities.hh"
#include "dog.hh"
#include "cow.hh"
#include "sheep.hh"
#include "chicken.hh"
#include "game_world.hh"
#include "game_scene.hh"
#include "game_scene_state.hh"
#include "game_scene_actions.hh"
#include "random.hh"

extern "C" u32 CalculateAnimalResponseRadius(u32 value)
{
    return 48 + value * value * 432 / 62500;
}

static inline i32 AnimalActorDistance(i32 a, i32 b)
{
    return abs(a - b);
}

static inline u32 GetBarnAnimalBehavior(BarnAnimal const & animal)
{
    switch (static_cast<i32>(animal.state)) {
    default:
        return BARN_ANIMAL_BEHAVIOR_IDLE;
    case BarnAnimal::STATE_MOVEMENT:
        return animal.movement.behavior;
    case BarnAnimal::STATE_REACTION:
        return animal.reaction.bits.retreat_frames ? BARN_ANIMAL_BEHAVIOR_RETREAT : BARN_ANIMAL_BEHAVIOR_WALK;
    case BarnAnimal::STATE_APPROACH:
    case BarnAnimal::STATE_PUSHED:
        return BARN_ANIMAL_BEHAVIOR_WALK;
    }
}

AnimalActor::AnimalActor(GameObject * game_object, ActorLocation const & location, u32 animation)
    : AActorEntity(game_object, location, 2, animation), sound_requested(false)
{
}

bool AActorEntity::IsOnCurrentMap() const
{
    return game_object->GetCurrentMapId() == location_map;
}

void AActorEntity::SetMovementSpeed(i32 speed_q16)
{
    i32 x_speed = 0;
    i32 y_speed = 0;
    if (speed_q16 != 0) {
        fu8 direction = facing;
        switch (direction) {
        case FACING_DOWN: y_speed = speed_q16; break;
        case FACING_UP: y_speed = -speed_q16; break;
        case FACING_LEFT: x_speed = -speed_q16; break;
        case FACING_RIGHT: x_speed = speed_q16; break;
        }
    }
    x_speed_q16 = x_speed;
    y_speed_q16 = y_speed;
}

void AnimalActor::RequestSound(u32 song_id)
{
    if (sound_requested || !IsOnCurrentMap())
        return;
    GameSceneSongPlayerPool & pool =
        static_cast<GameSceneWorld *>(game_object)->GetSongPlayerPool();
    pool.FindAvailable()->Start(song_id);
    sound_requested = true;
}

bool AActorEntity::IsAnimationComplete() const
{
    EntitySpriteController * sprite = static_cast<EntitySpriteController *>(visual_controller.Get());
    if (sprite != 0) {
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

void AActorEntity::ApplyMovement(ActorMovementBounds * bounds)
{
    i32 old_x_q16 = x_q16;
    i32 old_y_q16 = y_q16;
    i32 next_x_q16 = old_x_q16 + x_speed_q16;
    i32 next_y_q16 = old_y_q16 + y_speed_q16;
    if (bounds != 0) {
        ActorMovementBounds & limits = *bounds;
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
    }
    x_q16 = next_x_q16;
    y_q16 = next_y_q16;
}

Box AnimalActor::GetBox() const
{
    return Box(-7, -9, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

// Animal species override the default responses and capabilities below.
void AnimalActor::RespondToBell(Location const & origin)
{
}

void AnimalActor::StopBeingPushed()
{
}

bool AnimalActor::CanBeHit() const
{
    return false;
}

bool AnimalActor::CanReceiveCowMiraclePotion() const
{
    return false;
}

bool AnimalActor::CanReceiveSheepMiraclePotion() const
{
    return false;
}

bool AnimalActor::CanBeBrushed() const
{
    return false;
}

bool AnimalActor::CanBeMilked() const
{
    return false;
}

bool AnimalActor::CanBeSheared() const
{
    return false;
}

bool AnimalActor::IsSick() const
{
    return false;
}

bool AnimalActor::CanBeAttackedByWildDog() const
{
    return false;
}

void AnimalActor::ReactToToolHit()
{
}

void AnimalActor::StartCowPregnancy()
{
}

void AnimalActor::StartSheepPregnancy()
{
}

void AnimalActor::Brush()
{
}

Livestock::ProductRank AnimalActor::Milk()
{
    return Livestock::PRODUCT_RANK_X;
}

Livestock::ProductRank AnimalActor::Shear()
{
    return Livestock::PRODUCT_RANK_X;
}

void AnimalActor::CureSickness()
{
}

void AnimalActor::ReactToDogAttack()
{
}

void AnimalActor::RespondToPush(u32 facing, u32 frames)
{
}

static inline void UpdateAnimalActorVisual(AnimalActor & actor)
{
    actor.sound_requested = false;
    if (actor.animation_countdown != 0)
        --actor.animation_countdown;
    else
        actor.animation_countdown = actor.animation_reload;
    EntityVisualController * visual = actor.visual_controller.Get();
    if (visual != nullptr)
        visual->Update();
}

DogActor::DogActor(GameObject * world, Dog * saved, Location * ball_location)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_FARM_DOG_RUN),
      dog(saved), ball_location(ball_location), jump_in_progress(false)
{
    if (saved->state == Dog::STATE_RETURN_BALL) {
        DogBallEntity * ball = static_cast<DogBallEntity *>(world->GetEntity(ENTITY_BALL));
        if (ball != 0) {
            if (ball->GetMap() == GetMap())
                ball->SetCarriedPosition(GetQ16X(), GetQ16Y(), GetAnim(), facing);
            else
                PauseMovement(0);
        }
    }
    SetBehavior(GetBehavior(), facing);
}

DogActor::~DogActor()
{
    if (jump_in_progress) {
        x_q16 = jump_target_x * 65536;
        y_q16 = jump_target_y * 65536;
    }
    dog->SetLocation(GetLocation());
}

void DogActor::PauseMovement(u32 frames)
{
    if (dog->state == Dog::STATE_RETURN_BALL)
        DropBall();
    DogMovementState command;
    command.frames_remaining = frames;
    command.behavior = DOG_BEHAVIOR_IDLE;
    dog->SetMovementState(&command);
    SetBehavior(DOG_BEHAVIOR_IDLE, facing);
}

bool IsDogActorCarryingBall(DogActor const * actor)
{
    return actor->dog->state == Dog::STATE_RETURN_BALL;
}

void DogActor::Update(EntityUpdateContext const & context)
{
    UpdateBehavior();
    UpdateAnimalActorVisual(*this);
}

void DogActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (IsActorAxisMotionComplete(*this))
        UpdateBehavior();
    AActorEntity::UpdateWhileSuspended(context);
}

static inline bool IsOutdoorAnimalMap(i32 map)
{
    return map < MAP_HORSE_STABLE;
}

void DogActor::UpdateBehavior()
{
    GameObject & world = *GetGameWorld(*this);
    Dog * saved = dog;
    u32 growth = saved->GetGrowthStage();
    u32 map = GetMap();
    MapTerrainView terrain = world.GetMapTerrain(map);
    Box box = GetBox();
    bool can_jump = IsOutdoorAnimalMap(map) && growth == ANIMAL_PET_GROWTH_STAGE_ADULT;
    i32 x_probe = can_jump ? box.x2 - box.x1 + 16 : 0;
    i32 y_probe = can_jump ? box.y2 - box.y1 + 16 : 0;
    ActorMovementBounds bounds(terrain, box, 32, x_probe, y_probe);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    DogBallEntity * ball = nullptr;
    if (jump_in_progress && IsAnimationCountdownZero()) {
        jump_in_progress = false;
        x_q16 = jump_target_x * 65536;
        y_q16 = jump_target_y * 65536;
        box = GetBox();
        i32 landing_x_probe = box.x2 - box.x1 + 16;
        i32 landing_y_probe = box.y2 - box.y1 + 16;
        bounds = ActorMovementBounds(terrain, box, 32, landing_x_probe, landing_y_probe);
        if (player != nullptr && player->GetMap() == map)
            bounds.ClipAgainstBox(player->GetBox(), 1);
        if (basket != nullptr && basket->GetMap() == map)
            bounds.ClipAgainstBox(basket->GetBox(), 0);
        SetBehavior(GetBehavior(), facing);
        if (saved->state == Dog::STATE_RETURN_BALL) {
            if (ball != nullptr || (ball = static_cast<DogBallEntity *>(world.GetEntity(ENTITY_BALL))) != nullptr) {
                if (ball->GetMap() == map)
                    ball->UpdateCarriedAnimation(anim_id, facing);
            }
        }
    } else {
        if (player != nullptr && player->GetMap() == map)
            bounds.ClipAgainstBox(player->GetBox(), 1);
        if (basket != nullptr && basket->GetMap() == map)
            bounds.ClipAgainstBox(basket->GetBox(), 0);
        if (!jump_in_progress && growth == ANIMAL_PET_GROWTH_STAGE_ADULT) {
            i32 x = GetQ16X() >> 16;
            i32 y = GetQ16Y() >> 16;
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            i32 next_x = x;
            i32 next_y = y;
            if (dy > 0 && bounds.GetDown() == 0 && bounds.GetDownProbeFlag())
                next_y += y_probe;
            if (dy < 0 && bounds.GetUp() == 0 && bounds.GetUpProbeFlag())
                next_y -= y_probe;
            if (dx < 0 && bounds.GetLeft() == 0 && bounds.GetLeftProbeFlag())
                next_x -= x_probe;
            if (dx > 0 && bounds.GetRight() == 0 && bounds.GetRightProbeFlag())
                next_x += x_probe;
            if (next_x != x || next_y != y) {
                jump_target_x = next_x;
                jump_target_y = next_y;
                jump_in_progress = true;
                SetBehavior(DOG_BEHAVIOR_JUMP, facing);
                if (saved->state == Dog::STATE_RETURN_BALL) {
                    if (ball != nullptr || (ball = static_cast<DogBallEntity *>(world.GetEntity(ENTITY_BALL))) != nullptr) {
                        if (ball->GetMap() == map)
                            ball->UpdateCarriedAnimation(anim_id, facing);
                    }
                }
            }
        }
        switch (saved->state) {
        case Dog::STATE_MOVEMENT: {
            DogMovementState & movement = saved->state_data.movement;
            u32 remaining = movement.frames_remaining;
            if (remaining != 0) {
                i32 dx = x_speed_q16;
                i32 dy = y_speed_q16;
                bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                    || (dx > 0 && bounds.GetRight() < 16)
                    || (dy < 0 && bounds.GetUp() > -16)
                    || (dy > 0 && bounds.GetDown() < 16);
                if (blocked)
                    remaining = 0;
                else
                    --remaining;
            } else if (!jump_in_progress && IsAnimationComplete()) {
                AnimalActor * visitor;
                if (saved->GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_ADULT
                    && (visitor = static_cast<AnimalActor *>(world.GetEntity(ENTITY_WILD_DOG))) != nullptr
                    && visitor->GetMap() == map) {
                    RequestSound(AUDIO_SFX_DOG_BARK);
                    DogAttackState command;
                    command.retarget_frames = 0;
                    command.attack_animation_active = 0;
                    saved->SetAttackState(&command);
                    SetBehavior(GetBehavior(), facing);
                    break;
                }
                u32 hour = world.GetClock()->calendar.time.clock_hour;
                u32 night = hour - 6 > 14;
                u32 stage = saved->GetGrowthStage();
                ActorBehaviorTiming const * table = gDogBehaviorTimings[night][stage];
                u32 behavior = SelectActorBehaviorTimingIndex(table, DOG_BEHAVIOR_COUNT);
                ActorBehaviorTiming const & timing = table[behavior];
                remaining = timing.SelectDuration(60);
                u32 direction = facing;
                u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
                if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK)
                    direction = GetRelativeFacing(direction, relative);
                movement.behavior = behavior;
                SetBehavior(behavior, direction);
            }
            movement.frames_remaining = remaining;
            break;
        }
        case Dog::STATE_APPROACH: {
            AnimalApproachPayload & approach = saved->state_data.approach;
            u32 remaining = approach.frames_remaining;
            if (remaining != 0)
                --remaining;
            u32 retarget = approach.retarget_frames;
            if (retarget != 0)
                --retarget;
            if (jump_in_progress) {
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
            if (remaining != 0 && player != nullptr && player->GetMap() == map) {
                i32 x = GetQ16X() >> 16;
                i32 y = GetQ16Y() >> 16;
                i32 target_x = player->GetQ16X() >> 16;
                i32 target_y = player->GetQ16Y() >> 16;
                if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                    if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                        && abs(approach.last_target_y - y) < 16)) {
                        u32 direction = GetFacing();
                        direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                        SetBehavior(DOG_BEHAVIOR_RUN, direction);
                        retarget = RandomBelow(30) + 1;
                        approach.last_target_x = target_x;
                        approach.last_target_y = target_y;
                    }
                    approach.frames_remaining = remaining;
                    approach.retarget_frames = retarget;
                    break;
                }
            }
            DogMovementState command;
            command.frames_remaining = 180;
            command.behavior = DOG_BEHAVIOR_IDLE;
            saved->SetMovementState(&command);
            SetBehavior(GetBehavior(), facing);
            break;
        }
        case Dog::STATE_REACTION: {
            AnimalReactionPayload & reaction = saved->state_data.reaction;
            u32 remaining = reaction.bits.frames_remaining;
            if (remaining != 0)
                --remaining;
            AnimalReactionPayload::WordBits const flags = saved->state_data.reaction.word_bits;
            u32 retreat = flags.retreat_frames;
            if (retreat != 0)
                --retreat;
            u32 retarget = reaction.bits.retarget_frames;
            if (retarget != 0)
                --retarget;
            // While airborne, advance the reaction timers without retargeting.
            if (jump_in_progress) {
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
            AEntity * target = nullptr;
            if (remaining != 0
                && (target = flags.target_is_dog ? world.GetEntity(ENTITY_WILD_DOG) : player) != nullptr
                && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = target->GetQ16X() >> 16;
                    i32 target_y = target->GetQ16Y() >> 16;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(DOG_BEHAVIOR_RUN, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
            } else {
                StopActorSpriteEffect(*this);
                DogMovementState command;
                command.frames_remaining = 180;
                command.behavior = DOG_BEHAVIOR_IDLE;
                saved->SetMovementState(&command);
                SetBehavior(GetBehavior(), facing);
            }
            break;
        }
        case Dog::STATE_CHASE_BALL: {
            AnimalApproachPayload & approach = saved->state_data.approach;
            u32 remaining = approach.frames_remaining;
            if (remaining != 0)
                --remaining;
            u32 retarget = approach.retarget_frames;
            if (retarget != 0)
                --retarget;
            if (jump_in_progress) {
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
            if (remaining != 0) {
                ball = static_cast<DogBallEntity *>(world.GetEntity(ENTITY_BALL));
                if (ball != nullptr && ball->GetMap() == map) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = ball->GetQ16X() >> 16;
                    i32 target_y = ball->GetQ16Y() >> 16;
                    if (abs(target_x - x) >= 8 || abs(target_y - y) >= 8) {
                        if (retarget == 0 || (abs(approach.last_target_x - x) < 8
                            && abs(approach.last_target_y - y) < 8)) {
                            u32 direction = GetFacing();
                            direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                            SetBehavior(DOG_BEHAVIOR_RUN, direction);
                            retarget = RandomBelow(30) + 1;
                            approach.last_target_x = target_x;
                            approach.last_target_y = target_y;
                        }
                    } else {
                        DogBallPickupState command;
                        command.frames_remaining = static_cast<u16>(RandomBelow(120));
                        saved->SetBallPickupState(&command);
                        SetBehavior(GetBehavior(), facing);
                        break;
                    }
                    approach.frames_remaining = remaining;
                    approach.retarget_frames = retarget;
                    break;
                }
                if (retarget != 0) {
                    approach.frames_remaining = remaining;
                    approach.retarget_frames = retarget;
                    break;
                }
                RequestSound(AUDIO_SFX_DOG_DISTRESS);
            }
            DogMovementState command;
            command.frames_remaining = 180;
            command.behavior = DOG_BEHAVIOR_IDLE;
            saved->SetMovementState(&command);
            SetBehavior(GetBehavior(), facing);
            break;
        }
        case Dog::STATE_PICK_UP_BALL: {
            DogBallPickupState & pickup = saved->state_data.ball_pickup;
            ball = static_cast<DogBallEntity *>(world.GetEntity(ENTITY_BALL));
            u32 remaining = pickup.frames_remaining;
            if (remaining != 0)
                --remaining;
            if (ball != nullptr && ball->GetMap() == map) {
                if (remaining == 0) {
                    RequestSound(AUDIO_SFX_DOG_BARK);
                    AnimalApproachPayload command;
                    command.frames_remaining = static_cast<u16>(480 + saved->GetAffection() * 960 / 251);
                    command.retarget_frames = 0;
                    dog->SetBallReturnState(&command);
                    SetBehavior(GetBehavior(), facing);
                    ball->SetCarriedPosition(x_q16, y_q16, anim_id, facing);
                } else {
                    pickup.frames_remaining = remaining;
                }
                break;
            }
            RequestSound(AUDIO_SFX_DOG_DISTRESS);
            DogMovementState command;
            command.frames_remaining = 180;
            command.behavior = DOG_BEHAVIOR_IDLE;
            saved->SetMovementState(&command);
            SetBehavior(GetBehavior(), facing);
            break;
        }
        case Dog::STATE_RETURN_BALL: {
            AnimalApproachPayload & approach = saved->state_data.approach;
            ball = static_cast<DogBallEntity *>(world.GetEntity(ENTITY_BALL));
            u32 remaining = approach.frames_remaining;
            if (remaining != 0)
                --remaining;
            u32 retarget = approach.retarget_frames;
            if (retarget != 0)
                --retarget;
            if (jump_in_progress) {
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
            if (ball != nullptr && ball->GetMap() == map) {
                if (remaining != 0 && player != nullptr && player->GetMap() == map) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = player->GetQ16X() >> 16;
                    i32 target_y = player->GetQ16Y() >> 16;
                    if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                        if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                            && abs(approach.last_target_y - y) < 16)) {
                            u32 direction = GetFacing();
                            direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                            SetBehavior(DOG_BEHAVIOR_RUN, direction);
                            ball->UpdateCarriedAnimation(anim_id, facing);
                            retarget = RandomBelow(30) + 1;
                            approach.last_target_x = target_x;
                            approach.last_target_y = target_y;
                        }
                        approach.frames_remaining = remaining;
                        approach.retarget_frames = retarget;
                        break;
                    }
                    RequestSound(AUDIO_SFX_DOG_BARK);
                }
            } else {
                if (retarget != 0) {
                    approach.frames_remaining = remaining;
                    approach.retarget_frames = retarget;
                    break;
                }
                RequestSound(AUDIO_SFX_DOG_DISTRESS);
            }
            DropBall();
            DogMovementState command;
            command.frames_remaining = 180;
            command.behavior = DOG_BEHAVIOR_IDLE;
            saved->SetMovementState(&command);
            SetBehavior(GetBehavior(), facing);
            break;
        }
        case Dog::STATE_ATTACK: {
            DogAttackState & attack = saved->state_data.attack;
            u32 remaining = attack.retarget_frames;
            if (remaining != 0)
                --remaining;
            if (jump_in_progress) {
                attack.retarget_frames = remaining;
                break;
            }
            AnimalActor * visitor = static_cast<AnimalActor *>(world.GetEntity(ENTITY_WILD_DOG));
            if (visitor != nullptr && visitor->GetMap() == map) {
                i32 x = GetQ16X() >> 16;
                i32 y = GetQ16Y() >> 16;
                i32 target_x = visitor->GetQ16X() >> 16;
                i32 target_y = visitor->GetQ16Y() >> 16;
                if (attack.attack_animation_active) {
                    if (remaining == 0) {
                        if (abs(target_x - x) < 16 && abs(target_y - y) < 16
                            && visitor->CanBeHit())
                            visitor->ReactToDogAttack();
                        u32 draw = RandomBelow(251);
                        if (draw < 251 - saved->GetAdequacy()) {
                            DogMovementState command;
                            command.frames_remaining = static_cast<u16>(RandomBelow(180));
                            command.behavior = DOG_BEHAVIOR_IDLE;
                            saved->SetMovementState(&command);
                            SetBehavior(GetBehavior(), facing);
                            break;
                        }
                        attack.attack_animation_active = 0;
                        remaining = RandomBelow(30) + 1;
                    }
                    attack.retarget_frames = remaining;
                } else if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                    if (remaining == 0) {
                        u32 direction = GetFacing();
                        direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                        SetBehavior(DOG_BEHAVIOR_RUN, direction);
                        remaining = RandomBelow(30) + 1;
                    }
                    attack.retarget_frames = remaining;
                } else {
                    RequestSound(AUDIO_SFX_DOG_INTERACTION);
                    SetBehavior(DOG_BEHAVIOR_ATTACK, facing);
                    attack.attack_animation_active = 1;
                    attack.retarget_frames = 36;
                }
                break;
            }
            DogMovementState command;
            command.frames_remaining = 180;
            command.behavior = DOG_BEHAVIOR_IDLE;
            saved->SetMovementState(&command);
            SetBehavior(GetBehavior(), facing);
            break;
        }
        }
    }
    if ((x_speed_q16 != 0 || y_speed_q16 != 0) && (map == MAP_FARM || map == world.GetCurrentMapId())) {
        bool jumping = jump_in_progress;
        ActorMovementBounds * movement_bounds = &bounds;
        if (jumping)
            movement_bounds = nullptr;
        ApplyMovement(movement_bounds);
    }
    if (saved->state == Dog::STATE_RETURN_BALL && ball != nullptr && ball->GetMap() == map) {
        ball->SetQ16X(x_q16);
        ball->SetQ16Y(y_q16);
    }
}

u32 DogActor::GetBehaviorAnimation(u32 behavior) const
{
    return gDogBehaviorAnimations[dog->GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_ADULT ? 1 : 0][behavior];
}

i32 DogActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    default:
    case DOG_BEHAVIOR_IDLE:
    case DOG_BEHAVIOR_PICK_UP_BALL:
    case DOG_BEHAVIOR_STATIONARY_4:
    case DOG_BEHAVIOR_STATIONARY_5:
    case DOG_BEHAVIOR_STATIONARY_6:
    case DOG_BEHAVIOR_STATIONARY_7:
    case DOG_BEHAVIOR_SLEEP:
    case DOG_BEHAVIOR_STATIONARY_9:
    case DOG_BEHAVIOR_STATIONARY_10:
    case DOG_BEHAVIOR_ATTACK:
        return 0;
    case DOG_BEHAVIOR_WALK:
        return 0x8000;
    case DOG_BEHAVIOR_RUN:
        return 0x10000;
    case DOG_BEHAVIOR_JUMP: {
        Box const & box = GetBox();
        i32 distance = 16;
        switch (static_cast<i32>(facing)) {
        default:
            break;
        case FACING_DOWN:
        case FACING_UP:
            distance += box.y2 - box.y1;
            break;
        case FACING_LEFT:
        case FACING_RIGHT:
            distance += box.x2 - box.x1;
            break;
        }
        return (distance << 16) / 30;
    }
    }
}

void DogActor::SetBehavior(u32 behavior, u32 direction)
{
    if (behavior != DOG_BEHAVIOR_JUMP && jump_in_progress)
        behavior = DOG_BEHAVIOR_JUMP;
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        if (behavior == DOG_BEHAVIOR_SLEEP)
            effect = ENTITY_EMOTE_SLEEP;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 DogActor::GetBehavior() const
{
    switch (dog->state) {
    default:
    case Dog::STATE_PICK_UP_BALL:
        return DOG_BEHAVIOR_PICK_UP_BALL;
    case Dog::STATE_MOVEMENT:
        return dog->state_data.movement.behavior;
    case Dog::STATE_APPROACH:
    case Dog::STATE_REACTION:
    case Dog::STATE_CHASE_BALL:
    case Dog::STATE_RETURN_BALL:
        return DOG_BEHAVIOR_RUN;
    case Dog::STATE_ATTACK: {
        return dog->state_data.attack.attack_animation_active ? DOG_BEHAVIOR_ATTACK : DOG_BEHAVIOR_RUN;
    }
    }
}

void DogActor::DropBall()
{
    DogBallEntity * ball = static_cast<DogBallEntity *>(game_object->GetEntity(ENTITY_BALL));
    if (ball != 0 && ball->carried) {
        i32 x = GetQ16X();
        i32 y = GetQ16Y();
        i32 distance = 8;
        u32 map = GetMap();
        GameObject * world = GetGameWorld(*this);
        if (map != world->GetCurrentMapId() && map != MAP_FARM)
            distance = 0;
        MapTerrainView const & terrain = world->GetMapTerrain(map);
        do {
            i32 offset = distance << 16;
            fu8 direction = facing;
            switch (direction) {
            case FACING_DOWN:
                ball->SetQ16X(x);
                ball->SetQ16Y(y + offset);
                break;
            case FACING_UP:
                ball->SetQ16X(x);
                ball->SetQ16Y(y - offset);
                break;
            case FACING_LEFT:
                ball->SetQ16X(x - offset);
                ball->SetQ16Y(y);
                break;
            case FACING_RIGHT:
                ball->SetQ16X(x + offset);
                ball->SetQ16Y(y);
                break;
            }
            --distance;
        } while (distance >= 0 && IsMapTerrainBoxBlocked(terrain, ball->GetBox()));
        ball->StopBeingCarried();
    }
}

bool DogActor::CanBeHit() const
{
    return !jump_in_progress;
}

void DogActor::ReactToToolHit()
{
    if (jump_in_progress)
        return;
    if (dog->state == Dog::STATE_RETURN_BALL)
        DropBall();
    AnimalReactionPayload command;
    command.bits.frames_remaining = 240 + RandomBelow(120);
    command.bits.retreat_frames = 60;
    command.bits.target_is_dog = 0;
    command.bits.retarget_frames = 0;
    dog->SetReaction(&command);
    SetBehavior(GetBehavior(), facing);
    dog->SubtractAffection(10);
    StartActorSpriteEffect(*this, ENTITY_EMOTE_EXCLAMATION, false);
    RequestSound(AUDIO_SFX_DOG_DISTRESS);
}

void DogActor::RespondToCall(Location const & origin)
{
    if (origin.GetMap() == GetMap() && dog->state != Dog::STATE_RETURN_BALL) {
        u32 affection = dog->GetAffection();
        i32 radius = CalculateAnimalResponseRadius(affection);
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            if (dog->state == Dog::STATE_RETURN_BALL)
                DropBall();
            AnimalApproachPayload command;
            command.frames_remaining = static_cast<u16>(480 + affection * 960 / 251);
            command.retarget_frames = 0;
            dog->SetApproachState(&command);
            if (!jump_in_progress)
                SetBehavior(GetBehavior(), facing);
            dog->SetHasTalkedToday();
        }
    }
}

extern "C" void NotifyDogActorBallLanded(DogActor * actor, Location const & origin)
{
    if (actor->dog->GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_ADULT && origin.GetMap() == actor->GetMap()) {
        u32 adequacy = actor->dog->GetAdequacy();
        i32 radius = CalculateAnimalResponseRadius(adequacy);
        i32 pixel_x = actor->GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = actor->GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            actor->RequestSound(AUDIO_SFX_DOG_BARK);
            if (actor->dog->state == Dog::STATE_RETURN_BALL)
                actor->DropBall();
            AnimalApproachPayload command;
            command.frames_remaining = static_cast<u16>(480 + adequacy * 960 / 251);
            command.retarget_frames = 0;
            actor->dog->SetBallChaseState(&command);
            if (!actor->jump_in_progress)
                actor->SetBehavior(actor->GetBehavior(), actor->facing);
            actor->dog->SetHasPlayedToday();
        }
    }
}

Box DogActor::GetBox() const
{
    return Box(-7, -4, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

extern "C" u32 GetDogAuxRenderProfile(u32 growth_stage)
{
    return ENTITY_AUX_RENDER_SMALL_ANIMAL;
}

extern "C" u32 GetDogEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case ANIMAL_PET_GROWTH_STAGE_YOUNG:
        return ENTITY_EFFECT_OFFSET_SMALL_ANIMAL;
    case ANIMAL_PET_GROWTH_STAGE_ADULT:
        return ENTITY_EFFECT_OFFSET_DOG;
    }
    return ENTITY_EFFECT_OFFSET_SMALL_ANIMAL;
}

EntityVisualController * DogActor::CreateVisualController()
{
    u32 growth = dog->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 2, WORLD_PALETTE_DOG,
        GetDogAuxRenderProfile(growth), GetDogEffectOffsetKind(growth), ACTOR_SPRITE_PRIORITY_UNIFORM, false);
    EntityVisualController * visual = controller;
    if (last_behavior == DOG_BEHAVIOR_SLEEP)
        StartEntitySpriteEffect(controller, ENTITY_EMOTE_SLEEP, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}

HorseActor::HorseActor(GameObject * world, Horse * saved)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_FARM_HORSE_RUN), horse(saved), jump_in_progress(false)
{
    PlayerActor * player = static_cast<PlayerActor *>(world->GetEntity(ENTITY_PLAYER));
    rider_mounted = player != 0 && player->IsRidingHorse();
    SetBehavior(GetBehavior(), facing);
}

HorseActor::~HorseActor()
{
    if (jump_in_progress) {
        x_q16 = jump_target_x * 65536;
        y_q16 = jump_target_y * 65536;
    }
    horse->SetLocation(GetLocation());
}

void HorseActor::PauseMovement(u32 frames)
{
    HorseMovementState command;
    command.frames_remaining = frames;
    command.behavior = HORSE_BEHAVIOR_IDLE;
    horse->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

void HorseActor::Update(EntityUpdateContext const & context)
{
    GameObject & world = *GetGameWorld(*this);
    if (!rider_mounted) {
        Horse * saved = horse;
        u32 growth = saved->GetGrowthStage();
        u32 map = GetMap();
        MapTerrainView terrain = world.GetMapTerrain(map);
        Box box = GetBox();
        bool can_jump = IsOutdoorAnimalMap(map) && growth == ANIMAL_PET_GROWTH_STAGE_ADULT;
        i32 x_probe = can_jump ? box.x2 - box.x1 + 16 : 0;
        i32 y_probe = can_jump ? box.y2 - box.y1 + 16 : 0;
        ActorMovementBounds bounds(terrain, box, 32, x_probe, y_probe);
        AEntity * player = world.GetEntity(ENTITY_PLAYER);
        AEntity * basket = world.GetEntity(ENTITY_BASKET);
        if (jump_in_progress && IsAnimationCountdownZero()) {
            jump_in_progress = false;
            x_q16 = jump_target_x * 65536;
            y_q16 = jump_target_y * 65536;
            box = GetBox();
            i32 landing_x_probe = box.x2 - box.x1 + 16;
            i32 landing_y_probe = box.y2 - box.y1 + 16;
            bounds = ActorMovementBounds(terrain, box, 32, landing_x_probe, landing_y_probe);
            if (player != nullptr && player->GetMap() == map)
                bounds.ClipAgainstBox(player->GetBox(), 1);
            if (basket != nullptr && basket->GetMap() == map)
                bounds.ClipAgainstBox(basket->GetBox(), 0);
            SetBehavior(GetBehavior(), facing);
        } else {
            if (player != nullptr && player->GetMap() == map)
                bounds.ClipAgainstBox(player->GetBox(), 1);
            if (basket != nullptr && basket->GetMap() == map)
                bounds.ClipAgainstBox(basket->GetBox(), 0);
            if (!jump_in_progress && growth == ANIMAL_PET_GROWTH_STAGE_ADULT) {
                i32 x = GetQ16X() >> 16;
                i32 y = GetQ16Y() >> 16;
                i32 dx = x_speed_q16;
                i32 dy = y_speed_q16;
                i32 next_x = x;
                i32 next_y = y;
                if (dy > 0 && bounds.GetDown() == 0 && bounds.GetDownProbeFlag())
                    next_y += y_probe;
                if (dy < 0 && bounds.GetUp() == 0 && bounds.GetUpProbeFlag())
                    next_y -= y_probe;
                if (dx < 0 && bounds.GetLeft() == 0 && bounds.GetLeftProbeFlag())
                    next_x -= x_probe;
                if (dx > 0 && bounds.GetRight() == 0 && bounds.GetRightProbeFlag())
                    next_x += x_probe;
                if (next_x != x || next_y != y) {
                    jump_target_x = next_x;
                    jump_target_y = next_y;
                    jump_in_progress = true;
                    SetBehavior(HORSE_BEHAVIOR_JUMP, facing);
                }
            }
            switch (static_cast<i32>(saved->state)) {
            case Horse::STATE_MOVEMENT: {
                HorseMovementState & movement = saved->movement;
                u32 remaining = movement.frames_remaining;
                if (remaining != 0) {
                    i32 dx = x_speed_q16;
                    i32 dy = y_speed_q16;
                    bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                        || (dx > 0 && bounds.GetRight() < 16)
                        || (dy < 0 && bounds.GetUp() > -16)
                        || (dy > 0 && bounds.GetDown() < 16);
                    if (blocked)
                        remaining = 0;
                    else
                        --remaining;
                } else if (!jump_in_progress && IsAnimationComplete()) {
                    u32 hour = world.GetClock()->calendar.time.clock_hour;
                    u32 night = hour - 6 > 14;
                    u32 stage = saved->GetGrowthStage();
                    ActorBehaviorTiming const * table = gHorseBehaviorTimings[night][stage];
                    u32 behavior = SelectActorBehaviorTimingIndex(table, HORSE_BEHAVIOR_COUNT);
                    ActorBehaviorTiming const & timing = table[behavior];
                    remaining = timing.SelectDuration(60);
                    u32 direction = facing;
                    u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
                    if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK)
                        direction = GetRelativeFacing(direction, relative);
                    movement.behavior = behavior;
                    SetBehavior(behavior, direction);
                }
                movement.frames_remaining = remaining;
                break;
            }
            case Horse::STATE_APPROACH: {
                AnimalApproachPayload & approach = saved->approach;
                u32 remaining = approach.frames_remaining;
                if (remaining != 0)
                    --remaining;
                u32 retarget = approach.retarget_frames;
                if (retarget != 0)
                    --retarget;
                if (remaining != 0 && player != nullptr && player->GetMap() == map) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = player->GetQ16X() >> 16;
                    i32 target_y = player->GetQ16Y() >> 16;
                    if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                        if (!jump_in_progress) {
                            if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                                && abs(approach.last_target_y - y) < 16)) {
                                u32 direction = GetFacing();
                                direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                                SetBehavior(HORSE_BEHAVIOR_RUN, direction);
                                retarget = RandomBelow(30) + 1;
                                approach.last_target_x = target_x;
                                approach.last_target_y = target_y;
                            }
                        }
                        approach.frames_remaining = remaining;
                        approach.retarget_frames = retarget;
                        break;
                    }
                }
                HorseMovementState movement;
                movement.frames_remaining = 180;
                movement.behavior = HORSE_BEHAVIOR_IDLE;
                saved->SetMovementState(&movement);
                SetBehavior(GetBehavior(), facing);
                break;
            }
            case Horse::STATE_PUSHED: {
                HorseMovementState & movement = saved->movement;
                u32 direction = facing;
                i32 x = GetQ16X() >> 16;
                i32 y = GetQ16Y() >> 16;
                Vec2 inside(120, 208);
                Vec2 outside(752, 132);
                if (map == MAP_HORSE_STABLE && direction == FACING_DOWN) {
                    if (AnimalActorDistance(inside.y, y - 8) < 8)
                        AEntity::SetLocation(MAP_FARM, outside.x, outside.y + 16);
                } else if (map == MAP_FARM && direction == FACING_UP) {
                    if (abs(outside.x - x) < 16
                        && AnimalActorDistance(outside.y, y + 8) < 8)
                        AEntity::SetLocation(MAP_HORSE_STABLE, inside.x, inside.y - 32);
                }
                u32 remaining = movement.frames_remaining;
                if (remaining != 0)
                    movement.frames_remaining = remaining - 1;
                else {
                    HorseMovementState next;
                    next.frames_remaining = 180;
                    next.behavior = HORSE_BEHAVIOR_IDLE;
                    saved->SetMovementState(&next);
                    SetBehavior(GetBehavior(), facing);
                }
                break;
            }
            }
        }
        u32 jumping = jump_in_progress;
        ActorMovementBounds * movement_bounds = &bounds;
        if (jumping)
            movement_bounds = nullptr;
        ApplyMovement(movement_bounds);
    }
    sound_requested = false;
    u32 countdown = animation_countdown;
    if (countdown != 0)
        --countdown;
    else
        countdown = animation_reload;
    animation_countdown = countdown;
    EntityVisualController * visual = visual_controller.Get();
    if (visual != nullptr)
        visual->Update();
}

void HorseActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (rider_mounted != 0 && static_cast<PlayerActor *>(game_object->GetEntity(ENTITY_PLAYER))
        ->GetUpdateSuspended() != 0)
        return;
    AActorEntity::UpdateWhileSuspended(context);
}

void HorseActor::BeginRiding()
{
    u32 growth = horse->GetGrowthStage();
    if (growth == ANIMAL_PET_GROWTH_STAGE_ADULT) {
        HorseMovementState command;
        command.frames_remaining = 120;
        command.behavior = HORSE_BEHAVIOR_IDLE;
        horse->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
        rider_mounted = true;
        horse->SetHasPlayedToday();
    }
}

void HorseActor::EndRiding()
{
    rider_mounted = 0;
    HorseMovementState command;
    command.frames_remaining = 120;
    command.behavior = HORSE_BEHAVIOR_IDLE;
    horse->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

u32 HorseActor::GetBehaviorAnimation(u32 behavior) const
{
    return gHorseBehaviorAnimations[horse->GetGrowthStage()][behavior];
}

i32 HorseActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    default:
    case HORSE_BEHAVIOR_IDLE:
    case HORSE_BEHAVIOR_STATIONARY_3:
    case HORSE_BEHAVIOR_SLEEP:
    case HORSE_BEHAVIOR_STATIONARY_5:
        return 0;
    case HORSE_BEHAVIOR_WALK:
        return 0x8000;
    case HORSE_BEHAVIOR_RUN:
        return 0x10000;
    case HORSE_BEHAVIOR_JUMP: {
        Box const & box = GetBox();
        i32 distance = 16;
        switch (static_cast<i32>(facing)) {
        default:
            break;
        case FACING_DOWN:
        case FACING_UP:
            distance += box.y2 - box.y1;
            break;
        case FACING_LEFT:
        case FACING_RIGHT:
            distance += box.x2 - box.x1;
            break;
        }
        return (distance << 16) / 12;
    }
    }
}

void HorseActor::SetBehavior(u32 behavior, u32 direction)
{
    if (behavior != HORSE_BEHAVIOR_JUMP && jump_in_progress)
        behavior = HORSE_BEHAVIOR_JUMP;
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior && !rider_mounted) {
        i32 effect = -1;
        if (behavior == HORSE_BEHAVIOR_SLEEP)
            effect = ENTITY_EMOTE_SLEEP;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 HorseActor::GetBehavior() const
{
    switch (static_cast<i32>(horse->state)) {
    default:
        return HORSE_BEHAVIOR_IDLE;
    case Horse::STATE_MOVEMENT:
        return horse->movement.behavior;
    case Horse::STATE_APPROACH:
        return HORSE_BEHAVIOR_RUN;
    case Horse::STATE_PUSHED:
        return HORSE_BEHAVIOR_WALK;
    }
}

void HorseActor::StopBeingPushed()
{
    if (horse->state == Horse::STATE_PUSHED) {
        HorseMovementState command;
        command.frames_remaining = 180;
        command.behavior = HORSE_BEHAVIOR_IDLE;
        horse->SetMovementState(&command);
        if (!jump_in_progress)
            SetBehavior(GetBehavior(), facing);
    }
}

bool HorseActor::CanBeBrushed() const
{
    return !horse->HasBeenBrushedToday();
}

void HorseActor::Brush()
{
    if (!horse->HasBeenBrushedToday()) {
        horse->AddAffection(1);
        horse->SetBrushed();
    }
    StartActorSpriteEffect(*this, ENTITY_EMOTE_HEART, false);
    RequestSound(AUDIO_SFX_FOAL_NEIGH);
}

void HorseActor::RespondToPush(u32 direction, u32 frames)
{
    if (frames >= 60) {
        SetFacingIfChanged(direction);
        AnimalPushCommand command;
        command.frames_remaining = 60;
        horse->SetPushedState(&command);
        if (!jump_in_progress)
            SetBehavior(GetBehavior(), facing);
    }
}

void HorseActor::RespondToCall(Location const & origin)
{
    if (origin.GetMap() == GetMap()) {
        i32 radius = CalculateAnimalResponseRadius(horse->GetAffection());
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            AnimalApproachPayload command;
            command.frames_remaining = static_cast<u16>(480 + horse->GetAffection() * 960 / 256);
            command.retarget_frames = 0;
            horse->SetApproachState(&command);
            if (!jump_in_progress)
                SetBehavior(GetBehavior(), facing);
            horse->SetHasTalkedToday();
        }
    }
}

extern "C" u32 GetHorseAuxRenderProfile(u32 growth_stage);
extern "C" u32 GetHorseEffectOffsetKind(u32 growth_stage);

HorseSpriteController::HorseSpriteController(AActorEntity * owner, u32 growth_stage)
    : EntitySpriteController(owner, 5, WORLD_PALETTE_HORSE, GetHorseAuxRenderProfile(growth_stage),
          GetHorseEffectOffsetKind(growth_stage), ACTOR_SPRITE_PRIORITY_UNIFORM, false)
{
}

void HorseSpriteController::Draw(EntityDrawContext const & context)
{
    priority_mode = GetActorSpritePriorityMode(entity->GetMap(), entity->GetQ16X() >> 16, entity->GetQ16Y() >> 16);
    EntitySpriteController::Draw(context);
}

extern "C" u32 GetHorseAuxRenderProfile(u32 growth_stage)
{
    switch (growth_stage) {
    case ANIMAL_PET_GROWTH_STAGE_YOUNG:
        return ENTITY_AUX_RENDER_DEFAULT;
    case ANIMAL_PET_GROWTH_STAGE_ADULT:
        return ENTITY_AUX_RENDER_LIVESTOCK;
    default:
        return ENTITY_AUX_RENDER_DEFAULT;
    }
}

extern "C" u32 GetHorseEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage) {
    case ANIMAL_PET_GROWTH_STAGE_YOUNG:
        return ENTITY_EFFECT_OFFSET_FOAL;
    case ANIMAL_PET_GROWTH_STAGE_ADULT:
        return ENTITY_EFFECT_OFFSET_HORSE;
    }
    return ENTITY_EFFECT_OFFSET_FOAL;
}

EntityVisualController * HorseActor::CreateVisualController()
{
    HorseSpriteController * controller = new HorseSpriteController(this, horse->GetGrowthStage());
    EntityVisualController * visual = controller;
    if (last_behavior == HORSE_BEHAVIOR_SLEEP)
        StartEntitySpriteEffect(controller, ENTITY_EMOTE_SLEEP, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}

ChickenActor::ChickenActor(GameObject * world, Chicken * saved)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_CHICKEN_WALK)
{
    livestock = saved;

    SetBehavior(GetBehavior(), facing);
}

ChickenActor::~ChickenActor()
{
    livestock->SetLocation(GetLocation());
}

void ChickenActor::PauseMovement(u32 frames)
{
    ChickenMovementState command;
    command.frames_remaining = frames;
    command.behavior = CHICKEN_BEHAVIOR_IDLE;
    livestock->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

void ChickenActor::Update(EntityUpdateContext const & context)
{
    UpdateBehavior(context);
    UpdateAnimalActorVisual(*this);
}

void ChickenActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    if (IsActorAxisMotionComplete(*this))
        UpdateBehavior(context);
    AActorEntity::UpdateWhileSuspended(context);
}

void ChickenActor::UpdateBehavior(EntityUpdateContext const & context)
{
    Chicken * saved = livestock;
    GameObject & world = *GetGameWorld(*this);
    u32 map = GetMap();
    if (map == MAP_FARM && context.minute_advanced) {
        u32 previous = saved->GetCurrentOutdoorMinutes();
        saved->AddOutdoorMinutes(1);
        u32 current = saved->GetCurrentOutdoorMinutes();
        if (previous < 180 && current >= 180
            && world.GetClock()->weather_today != WEATHER_SUNNY && !saved->IsUnhappy())
            saved->SetUnhappy();
        if (previous < 240 && current >= 240)
            saved->SetFed();
        if (previous < 300 && current >= 300 && world.GetClock()->weather_today == WEATHER_SUNNY) {
            if (saved->IsUnhappy() && RandomBelow(100) < 30)
                saved->ResetUnhappy();
            saved->AddAffection(1);
        }
    }
    MapTerrainView const & terrain = world.GetMapTerrain(map);
    Box const & box = GetBox();
    ActorMovementBounds bounds(terrain, box, 16);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    if (player != nullptr && player->GetMap() == map)
        bounds.ClipAgainstBox(player->GetBox(), 0);
    if (basket != nullptr && basket->GetMap() == map)
        bounds.ClipAgainstBox(basket->GetBox(), 0);
    switch (static_cast<i32>(saved->state)) {
    case Chicken::STATE_MOVEMENT: {
        ChickenMovementState & movement = saved->movement;
        u32 remaining = movement.frames_remaining;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                || (dx > 0 && bounds.GetRight() < 16)
                || (dy < 0 && bounds.GetUp() > -16)
                || (dy > 0 && bounds.GetDown() < 16);
            if (blocked)
                remaining = 0;
            else
                --remaining;
        } else if (IsAnimationComplete()) {
            u32 hour = world.GetClock()->calendar.time.clock_hour;
            u32 night = hour - 6 > 14;
            u32 growth = saved->GetGrowthStage();
            ActorBehaviorTiming const * table = gChickenBehaviorTimings[night][growth][saved->IsSick()];
            u32 behavior = SelectActorBehaviorTimingIndex(table, CHICKEN_BEHAVIOR_COUNT);
            ActorBehaviorTiming const & timing = table[behavior];
            remaining = timing.SelectDuration(60);
            u32 direction = facing;
            u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
            if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK)
                direction = GetRelativeFacing(direction, relative);
            SetBehavior(behavior, direction);
            movement.behavior = behavior;
        }
        movement.frames_remaining = remaining;
        break;
    }
    case Chicken::STATE_REACTION: {
        AnimalReactionPayload & reaction = saved->reaction;
        u32 remaining = reaction.bits.frames_remaining;
        if (remaining != 0)
            --remaining;
        AnimalReactionPayload::WordBits const flags = saved->reaction.word_bits;
        u32 retreat = flags.retreat_frames;
        if (retreat != 0)
            --retreat;
        u32 retarget = reaction.bits.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0) {
            AEntity * target = flags.target_is_dog ? world.GetEntity(ENTITY_WILD_DOG) : player;
            if (target != nullptr && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = GetQ16X() >> 16;
                    i32 y = GetQ16Y() >> 16;
                    i32 target_x = target->GetQ16X() >> 16;
                    i32 target_y = target->GetQ16Y() >> 16;
                    u32 behavior = retreat ? CHICKEN_BEHAVIOR_RETREAT : CHICKEN_BEHAVIOR_WALK;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(behavior, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
        }
        ChickenMovementState command;
        command.frames_remaining = 180;
        command.behavior = CHICKEN_BEHAVIOR_IDLE;
        saved->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    }
    ApplyMovement(&bounds);
}

void ChickenActor::SetBehavior(u32 behavior, u32 direction)
{
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        u32 sleeping_behavior = livestock->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK
            ? CHICKEN_BEHAVIOR_IDLE : CHICKEN_BEHAVIOR_REST;
        if (behavior == sleeping_behavior) {
            u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
            if (hour < 6 || hour > 20)
                effect = ENTITY_EMOTE_SLEEP;
        }
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 ChickenActor::GetBehavior() const
{
    switch (livestock->state) {
    case Chicken::STATE_MOVEMENT:
        return livestock->movement.behavior;
    case Chicken::STATE_REACTION: {
        return (livestock->movement.behavior & 0x7F) ? CHICKEN_BEHAVIOR_RETREAT : CHICKEN_BEHAVIOR_WALK;
    }
    default:
        return CHICKEN_BEHAVIOR_IDLE;
    }
}

u32 ChickenActor::GetBehaviorAnimation(u32 behavior) const
{
    return gChickenBehaviorAnimations[livestock->GetGrowthStage()][behavior];
}

i32 ChickenActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    case CHICKEN_BEHAVIOR_WALK:
        return 0x8000;
    default:
        return 0;
    }
}

bool ChickenActor::CanBeHit() const
{
    return true;
}

bool ChickenActor::IsSick() const
{
    return livestock->IsSick();
}

bool ChickenActor::CanBeAttackedByWildDog() const
{
    bool allowed = false;
    if (location_map == MAP_FARM && !livestock->IsSick() && !livestock->IsUnhappy())
        allowed = true;
    return allowed;
}

void ChickenActor::ReactToToolHit()
{
    AnimalReactionPayload command;
    command.bits.frames_remaining = 240 + RandomBelow(120);
    command.bits.retreat_frames = 60;
    command.bits.target_is_dog = 0;
    command.bits.retarget_frames = 0;
    livestock->SetReaction(&command);
    SetBehavior(GetBehavior(), facing);
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, ENTITY_EMOTE_EXCLAMATION, false);
    RequestSound(livestock->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT ? AUDIO_SFX_CHICKEN_SQUAWK : AUDIO_SFX_CHICK_CHIRP);
}

void ChickenActor::CureSickness()
{
    livestock->ResetSick();
    if (livestock->IsUnhappy())
        livestock->ResetUnhappy();
}

void ChickenActor::ReactToDogAttack()
{
    AnimalReactionPayload command;
    command.bits.frames_remaining = 240 + RandomBelow(120);
    command.bits.retreat_frames = 60;
    command.bits.target_is_dog = 1;
    command.bits.retarget_frames = 0;
    livestock->SetReaction(&command);
    SetBehavior(GetBehavior(), facing);
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, ENTITY_EMOTE_EXCLAMATION, false);
    RequestSound(livestock->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT ? AUDIO_SFX_CHICKEN_SQUAWK : AUDIO_SFX_CHICK_CHIRP);
}

Box ChickenActor::GetBox() const
{
    return Box(-7, -4, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

extern "C" u32 GetChickenAuxRenderProfile(u32 growth_stage)
{
    return ENTITY_AUX_RENDER_SMALL_ANIMAL;
}

extern "C" u32 GetChickenEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case ANIMAL_CHICKEN_GROWTH_STAGE_CHICK:
        return ENTITY_EFFECT_OFFSET_SMALL_ANIMAL;
    case ANIMAL_CHICKEN_GROWTH_STAGE_ADULT:
        return ENTITY_EFFECT_OFFSET_CHICKEN;
    }
    return ENTITY_EFFECT_OFFSET_SMALL_ANIMAL;
}

EntityVisualController * ChickenActor::CreateVisualController()
{
    u32 growth = livestock->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 2, WORLD_PALETTE_CHICKEN,
        GetChickenAuxRenderProfile(growth), GetChickenEffectOffsetKind(growth), ACTOR_SPRITE_PRIORITY_UNIFORM, false);
    u32 sleeping_behavior = livestock->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK
        ? CHICKEN_BEHAVIOR_IDLE : CHICKEN_BEHAVIOR_REST;
    if (last_behavior == sleeping_behavior) {
        u32 hour = GetGameWorld(*this)->GetClock()->calendar.time.clock_hour;
        if (hour < 6 || hour > 20) {
            StartEntitySpriteEffect(controller, ENTITY_EMOTE_SLEEP, ENTITY_SPRITE_EFFECT_PERSISTENT);
        }
    }
    return controller;
}

CowActor::CowActor(GameObject * world, Cow * saved)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_COW_WALK)
{
    livestock = saved;

    SetBehavior(GetBehavior(), facing);
}

CowActor::~CowActor()
{
    livestock->SetLocation(GetLocation());
}

void CowActor::PauseMovement(u32 frames)
{
    BarnAnimalMovementState command;
    command.frames_remaining = frames;
    command.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
    livestock->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

void CowActor::Update(EntityUpdateContext const & context)
{
    GameObject & world = *GetGameWorld(*this);
    Cow * saved = livestock;
    u32 map = GetMap();
    if (map == MAP_FARM && context.minute_advanced) {
        u32 previous = saved->GetCurrentOutdoorMinutes();
        saved->AddOutdoorMinutes(1);
        u32 current = saved->GetCurrentOutdoorMinutes();
        if (previous < 180 && current >= 180
            && world.GetClock()->weather_today != WEATHER_SUNNY && !saved->IsUnhappy())
            saved->SetUnhappy();
        if (previous < 240 && current >= 240) {
            if (world.GrazeNearestMatureGrass(Vec2((GetQ16X() >> 16), (GetQ16Y() >> 16))))
                saved->SetFed();
        }
        if (previous < 300 && current >= 300 && world.GetClock()->weather_today == WEATHER_SUNNY) {
            if (saved->IsUnhappy() && RandomBelow(100) < 30)
                saved->ResetUnhappy();
            saved->AddAffection(1);
        }
    }
    MapTerrainView const & terrain = world.GetMapTerrain(map);
    Box const & box = GetBox();
    ActorMovementBounds bounds(terrain, box, 16);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    if (player != nullptr && player->GetMap() == map)
        bounds.ClipAgainstBox(player->GetBox(), 0);
    if (basket != nullptr && basket->GetMap() == map)
        bounds.ClipAgainstBox(basket->GetBox(), 0);
    switch (static_cast<i32>(saved->state)) {
    case BarnAnimal::STATE_MOVEMENT: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 remaining = movement.frames_remaining;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                || (dx > 0 && bounds.GetRight() < 16)
                || (dy < 0 && bounds.GetUp() > -16)
                || (dy > 0 && bounds.GetDown() < 16);
            if (blocked)
                remaining = 0;
            else
                --remaining;
        } else if (IsAnimationComplete()) {
            u32 hour = world.GetClock()->calendar.time.clock_hour;
            u32 night = hour - 6 > 14;
            ActorBehaviorTiming const (*profile)[2][BARN_ANIMAL_BEHAVIOR_COUNT] = gCowBehaviorTimings[night];
            i32 sick = saved->IsSick();
            ActorBehaviorTiming const * table = profile[saved->IsPregnant() ? 3 : saved->GetGrowthStage()][sick];
            u32 behavior = SelectActorBehaviorTimingIndex(table, BARN_ANIMAL_BEHAVIOR_COUNT);
            ActorBehaviorTiming const & timing = table[behavior];
            remaining = timing.SelectDuration(60);
            u32 direction = facing;
            u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
            if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK)
                direction = GetRelativeFacing(direction, relative);
            SetBehavior(behavior, direction);
            movement.behavior = behavior;
        }
        movement.frames_remaining = remaining;
        break;
    }
    case BarnAnimal::STATE_REACTION: {
        AnimalReactionPayload & reaction = saved->reaction;
        u32 remaining = reaction.bits.frames_remaining;
        if (remaining != 0)
            --remaining;
        AnimalReactionPayload::WordBits const flags = saved->reaction.word_bits;
        u32 retreat = flags.retreat_frames;
        if (retreat != 0)
            --retreat;
        u32 retarget = reaction.bits.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0) {
            AEntity * target = flags.target_is_dog ? world.GetEntity(ENTITY_WILD_DOG) : player;
            if (target != nullptr && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = (GetQ16X() >> 16);
                    i32 y = (GetQ16Y() >> 16);
                    i32 target_x = (target->GetQ16X() >> 16);
                    i32 target_y = (target->GetQ16Y() >> 16);
                    u32 behavior = retreat ? BARN_ANIMAL_BEHAVIOR_RETREAT : BARN_ANIMAL_BEHAVIOR_WALK;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(behavior, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_APPROACH: {
        AnimalApproachPayload & approach = saved->approach;
        u32 remaining = approach.frames_remaining;
        if (remaining != 0)
            --remaining;
        u32 retarget = approach.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0 && player != nullptr && player->GetMap() == map) {
            i32 x = (GetQ16X() >> 16);
            i32 y = (GetQ16Y() >> 16);
            i32 target_x = (player->GetQ16X() >> 16);
            i32 target_y = (player->GetQ16Y() >> 16);
            if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                    && abs(approach.last_target_y - y) < 16)) {
                    u32 direction = GetFacing();
                    direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(BARN_ANIMAL_BEHAVIOR_WALK, direction);
                    retarget = RandomBelow(30) + 1;
                    approach.last_target_x = target_x;
                    approach.last_target_y = target_y;
                }
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_PUSHED: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 direction = facing;
        i32 x = (GetQ16X() >> 16);
        i32 y = (GetQ16Y() >> 16);
        if (map == MAP_BARN && direction == FACING_DOWN) {
            Vec2 const & inside = Barn::GetEntrancePosition();
            if (AnimalActorDistance(inside.y, y - 8) < 8) {
                Vec2 const & outside = Farm::GetBarnExitPosition();
                AEntity::SetLocation(MAP_FARM, outside.x, outside.y + 16);
            }
        } else if (map == MAP_FARM && direction == FACING_UP) {
            Vec2 const & outside = Farm::GetBarnExitPosition();
            if (abs(outside.x - x) < 16 && AnimalActorDistance(outside.y, y + 8) < 8) {
                Vec2 const & inside = Barn::GetEntrancePosition();
                AEntity::SetLocation(MAP_BARN, inside.x, inside.y - 32);
                saved->ResetCurrentOutdoorMinutes();
            }
        }
        u32 remaining = movement.frames_remaining;
        if (remaining != 0)
            movement.frames_remaining = remaining - 1;
        else {
            BarnAnimalMovementState next;
            next.frames_remaining = 180;
            next.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
            saved->SetMovementState(&next);
            SetBehavior(GetBehavior(), facing);
        }
        break;
    }
    }
    ApplyMovement(&bounds);
    UpdateAnimalActorVisual(*this);
}

void CowActor::SetBehavior(u32 behavior, u32 direction)
{
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        if (behavior == BARN_ANIMAL_BEHAVIOR_SLEEP)
            effect = ENTITY_EMOTE_SLEEP;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 CowActor::GetBehavior() const
{
    return GetBarnAnimalBehavior(*livestock);
}

u32 CowActor::GetBehaviorAnimation(u32 behavior) const
{
    bool pregnant = false;
    if (livestock->IsPregnant())
        pregnant = livestock->GetDaysPregnant() != 0;
    return gCowBehaviorAnimations[pregnant ? 3 : livestock->GetGrowthStage()][behavior];
}

i32 CowActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    case BARN_ANIMAL_BEHAVIOR_WALK:
        return 0x8000;
    default:
        return 0;
    }
}

void CowActor::RespondToBell(Location const & origin)
{
    if (origin.GetMap() == GetMap() && !livestock->IsPregnant()) {
        u32 affection = livestock->GetAffection();
        i32 radius = CalculateAnimalResponseRadius(affection);
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            u32 chance;
            if (livestock->IsSick())
                chance = 30;
            else
                chance = livestock->IsUnhappy() ? 70 : 100;
            if (RandomBelow(100) < chance) {
                AnimalApproachPayload command;
                command.frames_remaining = static_cast<u16>(480 + affection * 960 / 256);
                command.retarget_frames = 0;
                livestock->SetApproachState(&command);
                SetBehavior(GetBehavior(), facing);
            }
        }
    }
}

void CowActor::StopBeingPushed()
{
    if (livestock->state == BarnAnimal::STATE_PUSHED) {
        BarnAnimalMovementState command;
        command.frames_remaining = 180;
        command.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
        livestock->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

bool CowActor::CanBeHit() const
{
    return true;
}

bool CowActor::CanReceiveCowMiraclePotion() const
{
    return !livestock->IsPregnant() && livestock->CanBeMadePregnant();
}

bool CowActor::CanBeBrushed() const
{
    return !livestock->HasBeenBrushedToday();
}

bool CowActor::CanBeMilked() const
{
    return livestock->CanBeMilked();
}

bool CowActor::IsSick() const
{
    return livestock->IsSick();
}

bool CowActor::CanBeAttackedByWildDog() const
{
    bool allowed = false;
    if (location_map == MAP_FARM && !livestock->IsSick() && !livestock->IsUnhappy())
        allowed = true;
    return allowed;
}

void CowActor::ReactToToolHit()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 0;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, ENTITY_EMOTE_ANGRY, false);
    RequestSound(AUDIO_SFX_COW_DISTRESS);
}

void CowActor::StartCowPregnancy()
{
    livestock->StartPregnancy();
}

void CowActor::Brush()
{
    if (!livestock->HasBeenBrushedToday()) {
        livestock->AddAffection(1);
        livestock->SetBrushed();
    }
    if (livestock->IsUnhappy() && RandomBelow(100) < 30)
        livestock->ResetUnhappy();
    if (!livestock->IsSick()) {
        StartActorSpriteEffect(*this, ENTITY_EMOTE_HEART, false);
        RequestSound(AUDIO_SFX_COW_MOO);
    }
}

Livestock::ProductRank CowActor::Milk()
{
    StartActorSpriteEffect(*this, ENTITY_EMOTE_HEART, false);
    RequestSound(AUDIO_SFX_COW_MOO);
    return livestock->ConsumeProduct();
}

void CowActor::CureSickness()
{
    livestock->ResetSick();
    if (livestock->IsUnhappy())
        livestock->ResetUnhappy();
}

void CowActor::ReactToDogAttack()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 1;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, ENTITY_EMOTE_ANGRY, false);
    RequestSound(AUDIO_SFX_COW_DISTRESS);
}

void CowActor::RespondToPush(u32 direction, u32 frames)
{
    if (!livestock->IsPregnant() && frames >= 60) {
        SetFacingIfChanged(direction);
        AnimalPushCommand command;
        command.frames_remaining = 60;
        livestock->SetPushedState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

extern "C" u32 GetCowAuxRenderProfile(u32 growth_stage)
{
    switch (growth_stage)
    {
    case ANIMAL_COW_GROWTH_STAGE_CALF:
    case ANIMAL_COW_GROWTH_STAGE_YOUNG:
        return ENTITY_AUX_RENDER_DEFAULT;
    case ANIMAL_COW_GROWTH_STAGE_ADULT:
        return ENTITY_AUX_RENDER_LIVESTOCK;
    }
    return ENTITY_AUX_RENDER_DEFAULT;
}

extern "C" u32 GetCowEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case ANIMAL_COW_GROWTH_STAGE_CALF:
        return ENTITY_EFFECT_OFFSET_CALF;
    case ANIMAL_COW_GROWTH_STAGE_YOUNG:
        return ENTITY_EFFECT_OFFSET_YOUNG_COW;
    case ANIMAL_COW_GROWTH_STAGE_ADULT:
        return ENTITY_EFFECT_OFFSET_COW;
    }
    return ENTITY_EFFECT_OFFSET_CALF;
}

EntityVisualController * CowActor::CreateVisualController()
{
    u32 growth = livestock->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 4, WORLD_PALETTE_COW,
        GetCowAuxRenderProfile(growth), GetCowEffectOffsetKind(growth), ACTOR_SPRITE_PRIORITY_UNIFORM, false);
    EntityVisualController * visual = controller;
    if (last_behavior == BARN_ANIMAL_BEHAVIOR_SLEEP)
        StartEntitySpriteEffect(controller, ENTITY_EMOTE_SLEEP, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}

SheepActor::SheepActor(GameObject * world, Sheep * saved)
    : AnimalActor(world, saved->GetLocation(), ANIMATION_SHEEP_WALK)
{
    livestock = saved;

    SetBehavior(GetBehavior(), facing);
}

SheepActor::~SheepActor()
{
    livestock->SetLocation(GetLocation());
}

void SheepActor::PauseMovement(u32 frames)
{
    BarnAnimalMovementState command;
    command.frames_remaining = frames;
    command.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
    livestock->SetMovementState(&command);
    SetBehavior(GetBehavior(), facing);
}

void SheepActor::Update(EntityUpdateContext const & context)
{
    GameObject & world = *GetGameWorld(*this);
    Sheep * saved = livestock;
    u32 map = GetMap();
    if (map == MAP_FARM && context.minute_advanced) {
        u32 previous = saved->GetCurrentOutdoorMinutes();
        saved->AddOutdoorMinutes(1);
        u32 current = saved->GetCurrentOutdoorMinutes();
        if (previous < 180 && current >= 180
            && world.GetClock()->weather_today != WEATHER_SUNNY && !saved->IsUnhappy())
            saved->SetUnhappy();
        if (previous < 240 && current >= 240) {
            if (world.GrazeNearestMatureGrass(Vec2((GetQ16X() >> 16), (GetQ16Y() >> 16))))
                saved->SetFed();
        }
        if (previous < 300 && current >= 300 && world.GetClock()->weather_today == WEATHER_SUNNY) {
            if (saved->IsUnhappy() && RandomBelow(100) < 30)
                saved->ResetUnhappy();
            saved->AddAffection(1);
        }
    }
    MapTerrainView const & terrain = world.GetMapTerrain(map);
    Box const & box = GetBox();
    ActorMovementBounds bounds(terrain, box, 16);
    AEntity * player = world.GetEntity(ENTITY_PLAYER);
    AEntity * basket = world.GetEntity(ENTITY_BASKET);
    if (player != nullptr && player->GetMap() == map)
        bounds.ClipAgainstBox(player->GetBox(), 0);
    if (basket != nullptr && basket->GetMap() == map)
        bounds.ClipAgainstBox(basket->GetBox(), 0);
    switch (static_cast<i32>(saved->state)) {
    case BarnAnimal::STATE_MOVEMENT: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 remaining = movement.frames_remaining;
        if (remaining != 0) {
            i32 dx = x_speed_q16;
            i32 dy = y_speed_q16;
            bool blocked = (dx < 0 && bounds.GetLeft() > -16)
                || (dx > 0 && bounds.GetRight() < 16)
                || (dy < 0 && bounds.GetUp() > -16)
                || (dy > 0 && bounds.GetDown() < 16);
            if (blocked)
                remaining = 0;
            else
                --remaining;
        } else if (IsAnimationComplete()) {
            u32 hour = world.GetClock()->calendar.time.clock_hour;
            u32 night = hour - 6 > 14;
            ActorBehaviorTiming const (*profile)[2][BARN_ANIMAL_BEHAVIOR_COUNT] = gSheepBehaviorTimings[night];
            i32 sick = saved->IsSick();
            ActorBehaviorTiming const * table = profile[saved->IsPregnant() ? 3 : saved->IsSheared() ? 2 : saved->GetGrowthStage()][sick];
            u32 behavior = SelectActorBehaviorTimingIndex(table, BARN_ANIMAL_BEHAVIOR_COUNT);
            ActorBehaviorTiming const & timing = table[behavior];
            remaining = timing.SelectDuration(60);
            u32 direction = facing;
            u32 relative = RandomBelow(RELATIVE_FACING_COUNT);
            if (relative != RELATIVE_FORWARD && relative != RELATIVE_BACK)
                direction = GetRelativeFacing(direction, relative);
            SetBehavior(behavior, direction);
            movement.behavior = behavior;
        }
        movement.frames_remaining = remaining;
        break;
    }
    case BarnAnimal::STATE_REACTION: {
        AnimalReactionPayload & reaction = saved->reaction;
        u32 remaining = reaction.bits.frames_remaining;
        if (remaining != 0)
            --remaining;
        AnimalReactionPayload::WordBits const flags = saved->reaction.word_bits;
        u32 retreat = flags.retreat_frames;
        if (retreat != 0)
            --retreat;
        u32 retarget = reaction.bits.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0) {
            AEntity * target = flags.target_is_dog ? world.GetEntity(ENTITY_WILD_DOG) : player;
            if (target != nullptr && target->GetMap() == map) {
                if (retarget == 0) {
                    i32 x = (GetQ16X() >> 16);
                    i32 y = (GetQ16Y() >> 16);
                    i32 target_x = (target->GetQ16X() >> 16);
                    i32 target_y = (target->GetQ16Y() >> 16);
                    u32 behavior = retreat ? BARN_ANIMAL_BEHAVIOR_RETREAT : BARN_ANIMAL_BEHAVIOR_WALK;
                    u32 direction = GetFacing();
                    direction = SelectRetreatFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(behavior, direction);
                    retarget = RandomBelow(30) + 1;
                }
                reaction.bits.frames_remaining = remaining;
                reaction.bits.retreat_frames = retreat;
                reaction.bits.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_APPROACH: {
        AnimalApproachPayload & approach = saved->approach;
        u32 remaining = approach.frames_remaining;
        if (remaining != 0)
            --remaining;
        u32 retarget = approach.retarget_frames;
        if (retarget != 0)
            --retarget;
        if (remaining != 0 && player != nullptr && player->GetMap() == map) {
            i32 x = (GetQ16X() >> 16);
            i32 y = (GetQ16Y() >> 16);
            i32 target_x = (player->GetQ16X() >> 16);
            i32 target_y = (player->GetQ16Y() >> 16);
            if (abs(target_x - x) >= 16 || abs(target_y - y) >= 16) {
                if (retarget == 0 || (abs(approach.last_target_x - x) < 16
                    && abs(approach.last_target_y - y) < 16)) {
                    u32 direction = GetFacing();
                    direction = SelectApproachFacing(x, y, target_x, target_y, bounds, direction);
                    SetBehavior(BARN_ANIMAL_BEHAVIOR_WALK, direction);
                    retarget = RandomBelow(30) + 1;
                    approach.last_target_x = target_x;
                    approach.last_target_y = target_y;
                }
                approach.frames_remaining = remaining;
                approach.retarget_frames = retarget;
                break;
            }
        }
        BarnAnimalMovementState movement;
        movement.frames_remaining = 180;
        movement.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
        saved->SetMovementState(&movement);
        SetBehavior(GetBehavior(), facing);
        break;
    }
    case BarnAnimal::STATE_PUSHED: {
        BarnAnimalMovementState & movement = saved->movement;
        u32 direction = facing;
        i32 x = (GetQ16X() >> 16);
        i32 y = (GetQ16Y() >> 16);
        if (map == MAP_BARN && direction == FACING_DOWN) {
            Vec2 const & inside = Barn::GetEntrancePosition();
            if (AnimalActorDistance(inside.y, y - 8) < 8) {
                Vec2 const & outside = Farm::GetBarnExitPosition();
                AEntity::SetLocation(MAP_FARM, outside.x, outside.y + 16);
            }
        } else if (map == MAP_FARM && direction == FACING_UP) {
            Vec2 const & outside = Farm::GetBarnExitPosition();
            if (abs(outside.x - x) < 16 && AnimalActorDistance(outside.y, y + 8) < 8) {
                Vec2 const & inside = Barn::GetEntrancePosition();
                AEntity::SetLocation(MAP_BARN, inside.x, inside.y - 32);
                saved->ResetCurrentOutdoorMinutes();
            }
        }
        u32 remaining = movement.frames_remaining;
        if (remaining != 0)
            movement.frames_remaining = remaining - 1;
        else {
            BarnAnimalMovementState next;
            next.frames_remaining = 180;
            next.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
            saved->SetMovementState(&next);
            SetBehavior(GetBehavior(), facing);
        }
        break;
    }
    }
    ApplyMovement(&bounds);
    UpdateAnimalActorVisual(*this);
}

void SheepActor::SetBehavior(u32 behavior, u32 direction)
{
    SetAnimIfChanged(GetBehaviorAnimation(behavior));
    SetFacingIfChanged(direction);
    SetMovementSpeed(GetBehaviorMoveSpeed(behavior));
    if (behavior != last_behavior) {
        i32 effect = -1;
        if (behavior == BARN_ANIMAL_BEHAVIOR_SLEEP)
            effect = ENTITY_EMOTE_SLEEP;
        if (effect >= 0)
            StartActorSpriteEffect(*this, effect, true);
        else
            StopActorSpriteEffect(*this);
    }
    last_behavior = behavior;
}

u32 SheepActor::GetBehavior() const
{
    return GetBarnAnimalBehavior(*livestock);
}

u32 SheepActor::GetBehaviorAnimation(u32 behavior) const
{
    bool pregnant = false;
    if (livestock->IsPregnant())
        pregnant = livestock->GetDaysPregnant() != 0;
    return gSheepBehaviorAnimations[pregnant ? 3 : livestock->IsSheared() ? 2 : livestock->GetGrowthStage()][behavior];
}

i32 SheepActor::GetBehaviorMoveSpeed(u32 behavior) const
{
    switch (behavior) {
    case BARN_ANIMAL_BEHAVIOR_WALK:
        return 0x8000;
    default:
        return 0;
    }
}

void SheepActor::RespondToBell(Location const & origin)
{
    if (origin.GetMap() == GetMap() && !livestock->IsPregnant()) {
        i32 radius = CalculateAnimalResponseRadius(livestock->GetAffection());
        i32 pixel_x = GetQ16X() >> 16;
        i32 dx = origin.GetX() - pixel_x;
        i32 pixel_y = GetQ16Y() >> 16;
        i32 dy = origin.GetY() - pixel_y;
        if (dx * dx + dy * dy <= radius * radius) {
            u32 chance;
            if (livestock->IsSick())
                chance = 30;
            else
                chance = livestock->IsUnhappy() ? 70 : 100;
            if (RandomBelow(100) < chance) {
                AnimalApproachPayload command;
                command.frames_remaining = static_cast<u16>(480 + livestock->GetAffection() * 960 / 256);
                command.retarget_frames = 0;
                livestock->SetApproachState(&command);
                SetBehavior(GetBehavior(), facing);
            }
        }
    }
}

void SheepActor::StopBeingPushed()
{
    if (livestock->state == BarnAnimal::STATE_PUSHED) {
        BarnAnimalMovementState command;
        command.frames_remaining = 180;
        command.behavior = BARN_ANIMAL_BEHAVIOR_IDLE;
        livestock->SetMovementState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

bool SheepActor::CanBeHit() const
{
    return true;
}

bool SheepActor::CanReceiveSheepMiraclePotion() const
{
    return !livestock->IsPregnant() && livestock->CanBeMadePregnant();
}

bool SheepActor::CanBeBrushed() const
{
    return !livestock->HasBeenBrushedToday();
}

bool SheepActor::CanBeSheared() const
{
    return livestock->CanBeSheared();
}

bool SheepActor::IsSick() const
{
    return livestock->IsSick();
}

bool SheepActor::CanBeAttackedByWildDog() const
{
    bool allowed = false;
    if (location_map == MAP_FARM && !livestock->IsSick() && !livestock->IsUnhappy())
        allowed = true;
    return allowed;
}

void SheepActor::ReactToToolHit()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 0;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, ENTITY_EMOTE_ANGRY, false);
    RequestSound(AUDIO_SFX_SHEEP_DISTRESS);
}

void SheepActor::StartSheepPregnancy()
{
    livestock->StartPregnancy();
}

void SheepActor::Brush()
{
    if (!livestock->HasBeenBrushedToday()) {
        livestock->AddAffection(1);
        livestock->SetBrushed();
    }
    if (livestock->IsUnhappy() && RandomBelow(100) < 30)
        livestock->ResetUnhappy();
    if (!livestock->IsSick()) {
        StartActorSpriteEffect(*this, ENTITY_EMOTE_HEART, false);
        RequestSound(AUDIO_SFX_SHEEP_BLEAT);
    }
}

Livestock::ProductRank SheepActor::Shear()
{
    StartActorSpriteEffect(*this, ENTITY_EMOTE_HEART, false);
    RequestSound(AUDIO_SFX_SHEEP_BLEAT);
    Livestock::ProductRank rank = livestock->ConsumeProduct();
    SetAnimIfChanged(GetBehaviorAnimation(last_behavior));
    return rank;
}

void SheepActor::CureSickness()
{
    livestock->ResetSick();
    if (livestock->IsUnhappy())
        livestock->ResetUnhappy();
}

void SheepActor::ReactToDogAttack()
{
    if (!livestock->IsPregnant()) {
        AnimalReactionPayload command;
        command.bits.frames_remaining = 240 + RandomBelow(120);
        command.bits.retreat_frames = 60;
        command.bits.target_is_dog = 1;
        command.bits.retarget_frames = 0;
        livestock->SetReaction(&command);
        SetBehavior(GetBehavior(), facing);
    }
    livestock->SubtractAffection(10);
    livestock->SetUnhappy();
    StartActorSpriteEffect(*this, ENTITY_EMOTE_ANGRY, false);
    RequestSound(AUDIO_SFX_SHEEP_DISTRESS);
}

void SheepActor::RespondToPush(u32 direction, u32 frames)
{
    if (!livestock->IsPregnant() && frames >= 60) {
        SetFacingIfChanged(direction);
        AnimalPushCommand command;
        command.frames_remaining = 60;
        livestock->SetPushedState(&command);
        SetBehavior(GetBehavior(), facing);
    }
}

extern "C" u32 GetSheepAuxRenderProfile(u32 growth_stage)
{
    switch (growth_stage)
    {
    case ANIMAL_SHEEP_GROWTH_STAGE_LAMB:
        return ENTITY_AUX_RENDER_DEFAULT;
    case ANIMAL_SHEEP_GROWTH_STAGE_ADULT:
        return ENTITY_AUX_RENDER_LIVESTOCK;
    default:
        return ENTITY_AUX_RENDER_DEFAULT;
    }
}

extern "C" u32 GetSheepEffectOffsetKind(u32 growth_stage)
{
    switch (growth_stage)
    {
    case ANIMAL_SHEEP_GROWTH_STAGE_LAMB:
        return ENTITY_EFFECT_OFFSET_LAMB;
    case ANIMAL_SHEEP_GROWTH_STAGE_ADULT:
        return ENTITY_EFFECT_OFFSET_SHEEP;
    }
    return ENTITY_EFFECT_OFFSET_LAMB;
}

EntityVisualController * SheepActor::CreateVisualController()
{
    u32 growth = livestock->GetGrowthStage();
    EntitySpriteController * controller = new EntitySpriteController(this, 4, WORLD_PALETTE_SHEEP,
        GetSheepAuxRenderProfile(growth), GetSheepEffectOffsetKind(growth), ACTOR_SPRITE_PRIORITY_UNIFORM, false);
    EntityVisualController * visual = controller;
    if (last_behavior == BARN_ANIMAL_BEHAVIOR_SLEEP)
        StartEntitySpriteEffect(controller, ENTITY_EMOTE_SLEEP, ENTITY_SPRITE_EFFECT_PERSISTENT);
    return visual;
}

extern "C" Box MakeLowAnimalActorBounds(i32 x, i32 y)
{
    return Box(-7, -4, 7, 5, x, y);
}

extern "C" Box MakeLowAnimalActorBounds_2(i32 x, i32 y)
{
    return Box(-7, -4, 7, 5, x, y);
}

void AnimalActor::Update(EntityUpdateContext const & context)
{
    UpdateAnimalActorVisual(*this);
}

EC Box MakeAnimalActorBounds(i32 x, i32 y)
{
    return Box(-7, -9, 7, 5, x, y);
}

extern char const gCppRuntimeError_AnimalData[] =
    "Error";

extern char const gText_AnimalDataFallbackNone[] =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif

ActorBehaviorTiming const gDogBehaviorTimings[2][2][DOG_BEHAVIOR_COUNT] ALIGN(1)
    = {
    {
        {
            { 10, 1, 2, 0 }, { 30, 1, 2, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, { 10, 1, 1, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, { 10, 1, 2, 0 }, {  5, 1, 4, 0 },
            {  0, 0, 0, 0 }, {  5, 1, 1, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 },
        },
        {
            { 10, 1, 2, 0 }, { 30, 1, 2, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, {  5, 1, 1, 0 }, { 10, 1, 2, 0 },
            {  5, 1, 1, 0 }, { 10, 1, 2, 0 }, {  5, 1, 4, 0 },
            {  0, 0, 0, 0 }, {  5, 1, 1, 0 }, {  5, 1, 2, 0 },
            {  0, 0, 0, 0 },
        },
    },
    {
        {
            {  5, 1, 2, 0 }, { 25, 1, 2, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, { 10, 5, 3, 0 }, { 60, 8, 4, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 },
        },
        {
            {  5, 1, 2, 0 }, { 25, 1, 2, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 }, { 10, 5, 3, 0 }, { 60, 8, 4, 0 },
            {  0, 0, 0, 0 }, {  0, 0, 0, 0 }, {  0, 0, 0, 0 },
            {  0, 0, 0, 0 },
        },
    },
};

u16 const gDogBehaviorAnimations[2][DOG_BEHAVIOR_COUNT] ALIGN(1) = {
    {
        ANIMATION_FARM_DOG_PUPPY_IDLE,
        ANIMATION_FARM_DOG_PUPPY_WALK,
        ANIMATION_FARM_DOG_PUPPY_RUN,
        ANIMATION_FARM_DOG_PUPPY_PICK_UP_BALL,
        ANIMATION_FARM_DOG_PUPPY_STATIONARY_4,
        ANIMATION_FARM_DOG_PUPPY_STATIONARY_5,
        ANIMATION_FARM_DOG_PUPPY_STATIONARY_6,
        ANIMATION_FARM_DOG_PUPPY_STATIONARY_7,
        ANIMATION_FARM_DOG_PUPPY_SLEEP,
        ANIMATION_FARM_DOG_PUPPY_STATIONARY_9,
        ANIMATION_FARM_DOG_PUPPY_STATIONARY_10,
        ANIMATION_FARM_DOG_ATTACK,
        ANIMATION_FARM_DOG_JUMP,
    },
    {
        ANIMATION_FARM_DOG_IDLE,
        ANIMATION_FARM_DOG_WALK,
        ANIMATION_FARM_DOG_RUN,
        ANIMATION_FARM_DOG_PICK_UP_BALL,
        ANIMATION_FARM_DOG_STATIONARY_4,
        ANIMATION_FARM_DOG_STATIONARY_5,
        ANIMATION_FARM_DOG_STATIONARY_6,
        ANIMATION_FARM_DOG_STATIONARY_7,
        ANIMATION_FARM_DOG_SLEEP,
        ANIMATION_FARM_DOG_STATIONARY_9,
        ANIMATION_FARM_DOG_STATIONARY_10,
        ANIMATION_FARM_DOG_ATTACK,
        ANIMATION_FARM_DOG_JUMP,
    },
};

ActorBehaviorTiming const gHorseBehaviorTimings[2][2][HORSE_BEHAVIOR_COUNT] ALIGN(1) = {
    {
        {
            { 20, 1, 1, 0 },
            { 30, 1, 2, 0 },
            { 20, 1, 2, 0 },
            { 10, 1, 1, 0 },
            { 10, 1, 2, 0 },
            { 10, 1, 2, 0 },
            {  0, 0, 0, 0 }
        },
        {
            { 20, 1, 1, 0 },
            { 30, 1, 2, 0 },
            { 20, 1, 2, 0 },
            { 10, 1, 1, 0 },
            { 10, 1, 2, 0 },
            { 10, 1, 2, 0 },
            {  0, 0, 0, 0 }
        }
    },
    {
        {
            { 10, 5, 3, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            { 80, 8, 4, 0 },
            { 10, 5, 3, 0 },
            {  0, 0, 0, 0 }
        },
        {
            { 10, 5, 3, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            {  0, 1, 1, 0 },
            { 80, 8, 4, 0 },
            { 10, 5, 3, 0 },
            {  0, 0, 0, 0 }
        }
    }
};

u16 const gHorseBehaviorAnimations[2][HORSE_BEHAVIOR_COUNT] ALIGN(1) = {
    {
        ANIMATION_FOAL_IDLE,
        ANIMATION_FOAL_WALK,
        ANIMATION_FOAL_RUN,
        ANIMATION_FOAL_STATIONARY_3,
        ANIMATION_FOAL_SLEEP,
        ANIMATION_FOAL_STATIONARY_5,
        ANIMATION_FARM_HORSE_JUMP,
    },
    {
        ANIMATION_FARM_HORSE_IDLE,
        ANIMATION_FARM_HORSE_WALK,
        ANIMATION_FARM_HORSE_RUN,
        ANIMATION_FARM_HORSE_STATIONARY_3,
        ANIMATION_FARM_HORSE_SLEEP,
        ANIMATION_FARM_HORSE_STATIONARY_5,
        ANIMATION_FARM_HORSE_JUMP,
    },
};

ActorBehaviorTiming const gChickenBehaviorTimings[2][2][2][CHICKEN_BEHAVIOR_COUNT] = {
    {
        {
            {
                {  40, 1, 2, 0 },
                {  60, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {  70, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
        },
        {
            {
                {  10, 1, 2, 0 },
                {  50, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {  10, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  50, 1, 2, 0 },
                {   0, 0, 0, 0 },
            },
        },
    },
    {
        {
            {
                {  70, 5, 3, 0 },
                {  30, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {  80, 5, 3, 0 },
                {  20, 1, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
            },
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
            },
        },
    },
};

u16 const gChickenBehaviorAnimations[2][CHICKEN_BEHAVIOR_COUNT] = {
    {
        ANIMATION_CHICK_IDLE,
        ANIMATION_CHICK_WALK,
        ANIMATION_CHICK_IDLE,
        ANIMATION_CHICK_IDLE,
        ANIMATION_CHICK_IDLE,
    },
    {
        ANIMATION_CHICKEN_IDLE,
        ANIMATION_CHICKEN_WALK,
        ANIMATION_CHICKEN_WAITING,
        ANIMATION_CHICKEN_REST,
        ANIMATION_CHICKEN_RETREAT,
    },
};

ActorBehaviorTiming const gCowBehaviorTimings[2][4][2][BARN_ANIMAL_BEHAVIOR_COUNT] = {
    {
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  50, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {  30, 1, 1, 0 },
                {  10, 3, 2, 0 },
                {  20, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {  10, 1, 1, 0 },
                {  30, 3, 2, 0 },
                {  50, 5, 3, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    },
    {
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    }
};

u16 const gCowBehaviorAnimations[4][BARN_ANIMAL_BEHAVIOR_COUNT] = {
    {
        ANIMATION_CALF_IDLE,
        ANIMATION_CALF_WALK,
        ANIMATION_CALF_STATIONARY_2,
        ANIMATION_CALF_REST,
        ANIMATION_CALF_SLEEP,
        ANIMATION_CALF_STATIONARY_5,
        ANIMATION_CALF_RETREAT,
    },
    {
        ANIMATION_YOUNG_COW_IDLE,
        ANIMATION_YOUNG_COW_WALK,
        ANIMATION_YOUNG_COW_STATIONARY_2,
        ANIMATION_YOUNG_COW_REST,
        ANIMATION_YOUNG_COW_SLEEP,
        ANIMATION_YOUNG_COW_STATIONARY_5,
        ANIMATION_YOUNG_COW_RETREAT,
    },
    {
        ANIMATION_COW_IDLE,
        ANIMATION_COW_WALK,
        ANIMATION_COW_STATIONARY_2,
        ANIMATION_COW_REST,
        ANIMATION_COW_SLEEP,
        ANIMATION_COW_STATIONARY_5,
        ANIMATION_COW_RETREAT,
    },
    {
        ANIMATION_COW_PREGNANT_IDLE,
        ANIMATION_COW_WALK,
        ANIMATION_COW_PREGNANT_STATIONARY_2,
        ANIMATION_COW_PREGNANT_REST,
        ANIMATION_COW_PREGNANT_SLEEP,
        ANIMATION_COW_PREGNANT_STATIONARY_5,
        ANIMATION_COW_PREGNANT_RETREAT,
    },
};

ActorBehaviorTiming const gSheepBehaviorTimings[2][4][2][BARN_ANIMAL_BEHAVIOR_COUNT] = {
    {
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  10, 1, 2, 0 },
                {  45, 1, 2, 0 },
                {  30, 1, 2, 0 },
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 2, 0 },
                {   5, 1, 1, 0 },
                {  15, 1, 2, 0 },
                {  30, 3, 2, 0 },
                {  40, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {  50, 3, 2, 0 },
                {   0, 0, 0, 0 },
                {  30, 1, 1, 0 },
                {  10, 3, 2, 0 },
                {  20, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {  10, 1, 1, 0 },
                {   0, 0, 0, 0 },
                {  10, 1, 1, 0 },
                {  30, 3, 2, 0 },
                {  50, 5, 3, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    },
    {
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        },
        {
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            },
            {
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 },
                { 100, 9, 0, 0 },
                {   0, 0, 0, 0 },
                {   0, 0, 0, 0 }
            }
        }
    }
};

u16 const gSheepBehaviorAnimations[4][BARN_ANIMAL_BEHAVIOR_COUNT] = {
    {
        ANIMATION_LAMB_IDLE,
        ANIMATION_LAMB_WALK,
        ANIMATION_LAMB_STATIONARY_2,
        ANIMATION_LAMB_REST,
        ANIMATION_LAMB_SLEEP,
        ANIMATION_LAMB_STATIONARY_5,
        ANIMATION_LAMB_RETREAT,
    },
    {
        ANIMATION_SHEEP_IDLE,
        ANIMATION_SHEEP_WALK,
        ANIMATION_SHEEP_STATIONARY_2,
        ANIMATION_SHEEP_REST,
        ANIMATION_SHEEP_SLEEP,
        ANIMATION_SHEEP_STATIONARY_5,
        ANIMATION_SHEEP_RETREAT,
    },
    {
        ANIMATION_SHEEP_SHEARED_IDLE,
        ANIMATION_SHEEP_SHEARED_WALK,
        ANIMATION_SHEEP_SHEARED_STATIONARY_2,
        ANIMATION_SHEEP_SHEARED_REST,
        ANIMATION_SHEEP_SHEARED_SLEEP,
        ANIMATION_SHEEP_SHEARED_STATIONARY_5,
        ANIMATION_SHEEP_SHEARED_RETREAT,
    },
    {
        ANIMATION_SHEEP_PREGNANT_IDLE,
        ANIMATION_SHEEP_WALK,
        ANIMATION_SHEEP_PREGNANT_STATIONARY_2,
        ANIMATION_SHEEP_PREGNANT_REST,
        ANIMATION_SHEEP_PREGNANT_SLEEP,
        ANIMATION_SHEEP_PREGNANT_STATIONARY_5,
        ANIMATION_SHEEP_PREGNANT_RETREAT,
    },
};
