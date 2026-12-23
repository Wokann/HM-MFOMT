#ifndef CHICKEN_HH
#define CHICKEN_HH

#include "prelude.h"
#include "constants/animals.h"

#include "livestock.hh"
#include "unknown_types.hh"

struct ChickenMovementState {
    u16 frames_remaining;
    u8 behavior;
    u8 movement_high_byte;
};

enum ChickenBehavior {
    CHICKEN_BEHAVIOR_IDLE,
    CHICKEN_BEHAVIOR_WALK,
    CHICKEN_BEHAVIOR_STATIONARY_2,
    CHICKEN_BEHAVIOR_REST,
    CHICKEN_BEHAVIOR_RETREAT,
    CHICKEN_BEHAVIOR_COUNT,
};

struct Chicken : public Livestock
{
    enum { ADULT_AGE_DAYS = 7 };

    enum State
    {
        STATE_MOVEMENT,
        STATE_REACTION,
    };

    Chicken(char const * name, ActorLocation const & location, u32 age, u32 days_fed);
    Chicken(ActorLocation const & location, u32 age, u32 days_fed);

    u32 GetGrowthStage() const;
    bool CanLayEgg() const;
    void SetFed();
    ProductRank ConsumeProduct();
    void SetMovementState(ChickenMovementState const * param);
    void SetReaction(AnimalReactionPayload const * param);
    void DayUpdate();

    /* +24 */ u32 state;
    /* +28 */ union {
        ChickenMovementState movement;
        AnimalReactionPayload reaction;
    };
};

#endif // CHICKEN_HH
