#include "horse.hh"

Horse::Horse(char const * name, ActorLocation const & location, u32 age)
    : Pet(name, location, age)
{
    state = STATE_MOVEMENT;
    movement.frames_remaining = 0;
    movement.behavior = HORSE_BEHAVIOR_IDLE;
}

Horse::Horse(ActorLocation const & location, u32 age)
    : Pet(location, age)
{
    state = STATE_MOVEMENT;
    movement.frames_remaining = 0;
    movement.behavior = HORSE_BEHAVIOR_IDLE;
}

u32 Horse::GetGrowthStage() const
{
    return GetAge() < ADULT_AGE_DAYS ? ANIMAL_PET_GROWTH_STAGE_YOUNG : ANIMAL_PET_GROWTH_STAGE_ADULT;
}

void Horse::SetMovementState(HorseMovementState const * param)
{
    movement = *param;
    state = STATE_MOVEMENT;
}

void Horse::SetApproachState(AnimalApproachPayload const * param)
{
    approach = *param;
    state = STATE_APPROACH;
}

void Horse::SetPushedState(AnimalPushCommand const *)
{
    state = STATE_PUSHED;
}

void Horse::DayUpdate()
{
    Pet::DayUpdate(false);

    state = STATE_MOVEMENT;
    movement.frames_remaining = 0;
    movement.behavior = HORSE_BEHAVIOR_IDLE;
}
