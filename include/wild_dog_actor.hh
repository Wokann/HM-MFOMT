#ifndef WILD_DOG_ACTOR_HH
#define WILD_DOG_ACTOR_HH

#include "actor_runtime_data.hh"
#include "animal_actor.hh"
#include "smart_ptr.hh"

struct GameObject;
struct EntityUpdateContext;
struct EntityVisualController;
struct ActorMovementBounds;
struct WildDogActor;

enum {
    WILD_DOG_ARRIVAL_HOUR = 20,
    WILD_DOG_ARRIVAL_PERCENT = 15,
    WILD_DOG_ATTACK_FRAMES = 36,
    WILD_DOG_RETREAT_FRAMES = 60,
    WILD_DOG_TOOL_HIT_STAMINA_LOSS = 15,
    WILD_DOG_PET_ATTACK_STAMINA_LOSS = 4,
};

enum WildDogMotion
{
    WILD_DOG_MOTION_IDLE,
    WILD_DOG_MOTION_WALK,
    WILD_DOG_MOTION_RUN,
    WILD_DOG_MOTION_ATTACK,
    WILD_DOG_MOTION_STATIONARY_4,
    WILD_DOG_MOTION_COUNT,
};

// Behavior objects only contain their vptr. Native ownership frees them
// directly; there is no virtual destructor slot in these four-word tables.
struct WildDogBehavior {
    virtual void Update(WildDogActor * actor, ActorMovementBounds * bounds) = 0;
    virtual u32 GetMotion(WildDogActor const * actor) const = 0;
};

#pragma interface "wild_dog_actor.hh"

// The visiting dog shares the animal interface. It borrows the saved model
// and owns its five behavior objects.
struct WildDogActor : AnimalActor {
    WildDogActor(GameObject * world, WildDogRuntimeData * saved);
    virtual ~WildDogActor();
    virtual void Update(EntityUpdateContext const & context);
    virtual EntityVisualController * CreateVisualController();
    virtual bool CanBeHit() const;
    virtual void ReactToToolHit();
    virtual void ReactToDogAttack();
    virtual void PauseMovement(u32 frames);

    WildDogRuntimeData * saved_model;
    SmartPtr<WildDogBehavior> behaviors[WILD_DOG_STATE_COUNT];
    u32 cached_motion;
    u32 cached_facing;
};

// Indexed by saved state +0x0C; the number is the native state ID.
struct WildDogInactiveBehavior : WildDogBehavior {
    virtual void Update(WildDogActor * actor, ActorMovementBounds * bounds);
    virtual u32 GetMotion(WildDogActor const * actor) const;
};

// Indexed by saved state +0x0C; the number is the native state ID.
struct WildDogDepartureBehavior : WildDogBehavior {
    virtual void Update(WildDogActor * actor, ActorMovementBounds * bounds);
    virtual u32 GetMotion(WildDogActor const * actor) const;
};

// Indexed by saved state +0x0C; the number is the native state ID.
struct WildDogChaseBehavior : WildDogBehavior {
    virtual void Update(WildDogActor * actor, ActorMovementBounds * bounds);
    virtual u32 GetMotion(WildDogActor const * actor) const;
};

// Indexed by saved state +0x0C; the number is the native state ID.
struct WildDogAttackBehavior : WildDogBehavior {
    virtual void Update(WildDogActor * actor, ActorMovementBounds * bounds);
    virtual u32 GetMotion(WildDogActor const * actor) const;
};

// Indexed by saved state +0x0C; the number is the native state ID.
struct WildDogReactionBehavior : WildDogBehavior {
    virtual void Update(WildDogActor * actor, ActorMovementBounds * bounds);
    virtual u32 GetMotion(WildDogActor const * actor) const;
};

EXTERN_C

// Scans animal slots 46..69 on the requested map, requiring virtual slot
// 0x60 to succeed; returns the nearest by squared distance, or 100 if absent.
u32 FindNearestWildDogTarget(GameObject * world, u32 map, i32 x, i32 y);
bool IsWildDogExitCorridor(i32 x, i32 y);
u32 GetWildDogMotionAnimation(WildDogActor const * actor, u32 motion);
i32 GetWildDogMotionSpeed(WildDogActor const * actor, u32 motion);
WildDogBehavior * GetCurrentWildDogBehavior(WildDogActor const * actor);

EXTERN_C_END

extern "C" u16 const gWildDogMotionAnimations[WILD_DOG_MOTION_COUNT];

extern "C" char const gCppRuntimeError_EntityUiFourth[];

#endif // WILD_DOG_ACTOR_HH
