#include "cow.hh"
#include "livestock_day_update_data.hh"

#include <stdlib.h>

Cow::Cow(char const * name, ActorLocation const & location, u32 age, u32 days_fed)
    : BarnAnimal(name, location, age, days_fed)
{
    milked = false;
}

Cow::Cow(ActorLocation const & location, u32 age, u32 days_fed)
    : BarnAnimal(location, age, days_fed)
{
    milked = false;
}

u32 Cow::GetGrowthStage() const
{
    u32 days_fed = GetDaysFed();
    u32 age = GetAge();

    if (days_fed < YOUNG_FEEDING_DAYS && age < YOUNG_AGE_DAYS)
        return ANIMAL_COW_GROWTH_STAGE_CALF;
    else if (days_fed < ADULT_FEEDING_DAYS && age < ADULT_AGE_DAYS)
        return ANIMAL_COW_GROWTH_STAGE_YOUNG;
    else
        return ANIMAL_COW_GROWTH_STAGE_ADULT;
}

bool Cow::CanBeMilked() const
{
    return !milked && !IsPregnant() && !IsSick() && !IsUnhappy() && GetGrowthStage() == ANIMAL_COW_GROWTH_STAGE_ADULT;
}

bool Cow::CanBeMadePregnant() const
{
    return !IsPregnant() && !IsSick() && GetGrowthStage() == ANIMAL_COW_GROWTH_STAGE_ADULT;
}

bool Cow::HasBeenMilked() const
{
    return milked;
}

Livestock::ProductRank Cow::ConsumeProduct()
{
    milked = true;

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

void Cow::DayUpdate()
{
    BarnAnimal::DayUpdate(&gCowDayUpdateInfo);
    milked = false;
}
