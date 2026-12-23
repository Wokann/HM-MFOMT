#include "chicken.hh"
#include "livestock_day_update_data.hh"

#include <stdlib.h> // rand

Chicken::Chicken(char const * name, ActorLocation const & location, u32 age, u32 days_fed)
    : Livestock(name, location, age, days_fed)
{
    state = STATE_MOVEMENT;
    movement.frames_remaining = 0;
    movement.behavior = CHICKEN_BEHAVIOR_IDLE;
}

Chicken::Chicken(ActorLocation const & location, u32 age, u32 days_fed)
    : Livestock(location, age, days_fed)
{
    state = STATE_MOVEMENT;
    movement.frames_remaining = 0;
    movement.behavior = CHICKEN_BEHAVIOR_IDLE;
}

u32 Chicken::GetGrowthStage() const
{
    if (GetAge() < ADULT_AGE_DAYS)
        return ANIMAL_CHICKEN_GROWTH_STAGE_CHICK;
    else
        return ANIMAL_CHICKEN_GROWTH_STAGE_ADULT;
}

bool Chicken::CanLayEgg() const
{
    return GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT && !IsSick() && !IsUnhappy();
}

void Chicken::SetFed()
{
    Livestock::SetFed();
}

Livestock::ProductRank Chicken::ConsumeProduct()
{
    ProductRank rank = GetProductRank();

    if (rank == PRODUCT_RANK_P)
    {
        ProductRank temp;

        if (rand() % PRODUCT_RANK_X_ROLL_COUNT != 0)
            temp = PRODUCT_RANK_P;
        else
            temp = PRODUCT_RANK_X;

        rank = temp;
    }

    return rank;
}

void Chicken::SetMovementState(ChickenMovementState const * param)
{
    movement = *param;
    state = STATE_MOVEMENT;
}

void Chicken::SetReaction(AnimalReactionPayload const * param)
{
    reaction = *param;
    state = STATE_REACTION;
}

void Chicken::DayUpdate()
{
    Livestock::DayUpdate(&gChickenDayUpdateInfo);
}
