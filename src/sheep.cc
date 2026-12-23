#include "sheep.hh"
#include "livestock_day_update_data.hh"

#include <stdlib.h> // rand

Sheep::Sheep(char const * name, ActorLocation const & location, u32 age, u32 days_fed)
    : BarnAnimal(name, location, age, days_fed)
{
    days_until_product = 0;
}

Sheep::Sheep(ActorLocation const & location, u32 age, u32 days_fed)
    : BarnAnimal(location, age, days_fed)
{
    days_until_product = 0;
}

u32 Sheep::GetGrowthStage() const
{
    u32 days_fed = GetDaysFed();
    u32 age = GetAge();

    if (days_fed < ADULT_FEEDING_DAYS && age < ADULT_AGE_DAYS)
        return ANIMAL_SHEEP_GROWTH_STAGE_LAMB;
    else
        return ANIMAL_SHEEP_GROWTH_STAGE_ADULT;
}

bool Sheep::IsSheared() const
{
    return days_until_product == 0 ? false : true;
}

bool Sheep::CanBeSheared() const
{
    return !IsPregnant() && GetGrowthStage() == ANIMAL_SHEEP_GROWTH_STAGE_ADULT && !IsSheared();
}

bool Sheep::CanBeMadePregnant() const
{
    return !IsPregnant() && !IsSick() && GetGrowthStage() == ANIMAL_SHEEP_GROWTH_STAGE_ADULT && !IsSheared();
}

Livestock::ProductRank Sheep::ConsumeProduct()
{
    days_until_product = 7;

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

void Sheep::DayUpdate()
{
    BarnAnimal::DayUpdate(&gSheepDayUpdateInfo);

    if (days_until_product != 0)
        days_until_product--;
}
