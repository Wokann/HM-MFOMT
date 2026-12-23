#ifndef ACTOR_RUNTIME_DATA_HH
#define ACTOR_RUNTIME_DATA_HH

#include "actor.hh"
#include "animal.hh"

enum WildDogBehaviorState
{
    WILD_DOG_STATE_INACTIVE,
    WILD_DOG_STATE_DEPARTURE,
    WILD_DOG_STATE_CHASE,
    WILD_DOG_STATE_ATTACK,
    WILD_DOG_STATE_REACTION,
    WILD_DOG_STATE_COUNT,
};

enum { WILD_DOG_MAX_ATTACK_STAMINA = 100 };

struct WildDogDepartureState
{
    u16 retarget_frames;
};

struct WildDogAttackState
{
    u16 frames_remaining;
    u8 attacking;
    u8 target_entity;
};

// The chase remembers a target point between direction refreshes.
struct WildDogChaseState
{
    u32 frames_remaining : 16;
    i32 last_target_x : 16;
    i32 last_target_y : 16;
    u32 attempts_remaining : 8;
    u32 target_entity : 8;
};

union WildDogAttackPayload
{
    u32 raw;
    struct Fields {
        u32 frames_remaining : 16;
        u32 attacking : 8;
        u32 target_entity : 8;
    } fields;
};

union WildDogDeparturePayload
{
    u32 raw;
    struct Fields {
        u32 retarget_frames : 16;
    } fields;
};

struct WildDogRuntimeData : Actor
{
    WildDogRuntimeData();

    // Save-image copying retains the entire storage word.
    union {
        u32 attack_stamina_storage;
        u32 attack_stamina : 7;
    };
    u32 behavior_state;
    union {
        u32 behavior_payload_word;
        WildDogChaseState chase;
        WildDogDepartureState departure;
        WildDogAttackState attack;
        AnimalReactionPayload reaction;
    };
};


extern "C" {
unsigned int GetWildDogAttackStamina(WildDogRuntimeData const & self);
void ReduceWildDogAttackStamina(WildDogRuntimeData & self, int amount);
void SetWildDogInactiveState(WildDogRuntimeData & self, u32 const & value);
void SetWildDogDepartureState(WildDogRuntimeData & self, WildDogDeparturePayload const & value);
void SetWildDogChaseState(WildDogRuntimeData & self, WildDogChaseState const & value);
void SetWildDogAttackState(WildDogRuntimeData & self, WildDogAttackPayload const & value);
void SetWildDogReactionState(WildDogRuntimeData & self, AnimalReactionPayload const & value);

// Reset the location, inactive state and attack stamina.
void ResetWildDogRuntimeState(WildDogRuntimeData & self);
}


#endif // ACTOR_RUNTIME_DATA_HH
