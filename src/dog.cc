#include "dog.hh"

Dog::Dog(char const * name)
    : Pet(name, ActorLocation(Location(2, 0x17E, 0x52), 0), 1)
{
    state = STATE_MOVEMENT;
    frisbee_record = 0;
    frisbee_throws_today = 0;
    frisbee_gauge_limit = 10;
    state_data.movement.frames_remaining = 0;
    state_data.movement.behavior = DOG_BEHAVIOR_IDLE;
}

Dog::Dog()
    : Pet(ActorLocation(Location(2, 0x17E, 0x52), 0), 1)
{
    state = STATE_MOVEMENT;
    frisbee_record = 0;
    frisbee_throws_today = 0;
    frisbee_gauge_limit = 0;
    state_data.movement.frames_remaining = 0;
    state_data.movement.behavior = DOG_BEHAVIOR_IDLE;
}

u32 Dog::GetGrowthStage() const
{
    return GetAge() < ADULT_AGE_DAYS ? ANIMAL_PET_GROWTH_STAGE_YOUNG : ANIMAL_PET_GROWTH_STAGE_ADULT;
}

void Dog::SetMovementState(DogMovementState const * param)
{
    state_data.movement = *param;
    state = STATE_MOVEMENT;
}

void Dog::SetApproachState(AnimalApproachPayload const * param)
{
    state_data.approach = *param;
    state = STATE_APPROACH;
}

void Dog::SetReaction(AnimalReactionPayload const * param)
{
    state_data.reaction = *param;
    state = STATE_REACTION;
}

void Dog::SetBallChaseState(AnimalApproachPayload const * param)
{
    state_data.approach = *param;
    state = STATE_CHASE_BALL;
}

void Dog::SetBallPickupState(DogBallPickupState const * param)
{
    state_data.ball_pickup = *param;
    state = STATE_PICK_UP_BALL;
}

void Dog::SetBallReturnState(AnimalApproachPayload const * param)
{
    state_data.approach = *param;
    state = STATE_RETURN_BALL;
}

void Dog::SetAttackState(DogAttackState const * param)
{
    state_data.attack = *param;
    state = STATE_ATTACK;
}

void Dog::DayUpdate()
{
    Pet::DayUpdate(frisbee_throws_today != 0);
    frisbee_throws_today = 0;
}
