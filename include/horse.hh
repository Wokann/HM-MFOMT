#ifndef HORSE_HH
#define HORSE_HH

#include "prelude.h"
#include "constants/animals.h"

#include "pet.hh"
#include "unknown_types.hh"

// Movement commands preserve the unread upper byte when changing their
// countdown and behavior. Call/bell approach uses a separate eight-byte state.
struct HorseMovementState {
    u32 frames_remaining : 16;
    u32 behavior : 8;
    u32 movement_high_byte : 8;
};

struct Horse : public Pet
{
    enum { ADULT_AGE_DAYS = 120 };

    enum State
    {
        STATE_MOVEMENT,
        STATE_APPROACH,
        STATE_PUSHED,
    };

    Horse(char const * name, ActorLocation const & location, u32 age);
    Horse(ActorLocation const & location, u32 age);

    u32 GetGrowthStage() const;
    void SetMovementState(HorseMovementState const * param);
    void SetApproachState(AnimalApproachPayload const * param);
    void SetPushedState(AnimalPushCommand const * command);
    void DayUpdate();

    /* +20 */ u32 state;
    /* +24 */ union {
        HorseMovementState movement;
        AnimalApproachPayload approach;
    };
};

#endif // HORSE_HH
