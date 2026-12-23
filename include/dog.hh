#ifndef DOG_HH
#define DOG_HH

#include "prelude.h"
#include "constants/animals.h"

#include "pet.hh"

enum DogBehavior {
    DOG_BEHAVIOR_IDLE,
    DOG_BEHAVIOR_WALK,
    DOG_BEHAVIOR_RUN,
    DOG_BEHAVIOR_PICK_UP_BALL,
    DOG_BEHAVIOR_STATIONARY_4,
    DOG_BEHAVIOR_STATIONARY_5,
    DOG_BEHAVIOR_STATIONARY_6,
    DOG_BEHAVIOR_STATIONARY_7,
    DOG_BEHAVIOR_SLEEP,
    DOG_BEHAVIOR_STATIONARY_9,
    DOG_BEHAVIOR_STATIONARY_10,
    DOG_BEHAVIOR_ATTACK,
    DOG_BEHAVIOR_JUMP,
    DOG_BEHAVIOR_COUNT,
};

// These four- and eight-byte payloads share the dog's saved state storage.
struct DogMovementState {
    u16 frames_remaining;
    u8 behavior;
    u8 movement_high_byte;
};

struct DogBallPickupState {
    u16 frames_remaining;
    u16 pickup_high_halfword;
};

struct DogAttackState {
    u16 retarget_frames;
    u8 attack_animation_active;
    u8 attack_high_byte;
};

struct Dog : public Pet
{
    enum { ADULT_AGE_DAYS = 60 };

    enum State
    {
        STATE_MOVEMENT,
        STATE_APPROACH,
        STATE_REACTION,
        STATE_CHASE_BALL,
        STATE_PICK_UP_BALL,
        STATE_RETURN_BALL,
        STATE_ATTACK,
    };

    Dog(char const * name);
    Dog();
    Dog(Dog const & other);

    u32 GetGrowthStage() const;
    void SetMovementState(DogMovementState const * param);
    void SetApproachState(AnimalApproachPayload const * param);
    void SetReaction(AnimalReactionPayload const * param);
    void SetBallChaseState(AnimalApproachPayload const * param);
    void SetBallPickupState(DogBallPickupState const * param);
    void SetBallReturnState(AnimalApproachPayload const * param);
    void SetAttackState(DogAttackState const * param);
    void DayUpdate();

    /* +20 */ u32 state;
    /* +24 */ union StateData {
        DogMovementState movement;
        DogBallPickupState ball_pickup;
        DogAttackState attack;
        AnimalApproachPayload approach;
        AnimalReactionPayload reaction;
    } state_data;
    /* +2C */ u32 frisbee_record : 10;
    /* +2D */ u32 frisbee_throws_today : 3;
    /* +2D */ u32 frisbee_gauge_limit : 8;
};


#endif // DOG_HH
