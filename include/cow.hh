#ifndef COW_HH
#define COW_HH

#include "prelude.h"
#include "constants/animals.h"

#include "barn_animal.hh"

struct Cow : public BarnAnimal
{
    enum
    {
        YOUNG_FEEDING_DAYS = 14,
        YOUNG_AGE_DAYS = 20,
        ADULT_FEEDING_DAYS = 21,
        ADULT_AGE_DAYS = 34,
    };

    Cow(char const * name, ActorLocation const & location, u32 age, u32 days_fed);
    Cow(ActorLocation const & location, u32 age, u32 days_fed);
    Cow(Cow const & other);

    u32 GetGrowthStage() const;
    bool CanBeMilked() const;
    bool CanBeMadePregnant() const;
    bool HasBeenMilked() const;
    ProductRank ConsumeProduct();
    void DayUpdate();

    /* +34 */ bool milked : 1;
};

#endif // COW_HH
