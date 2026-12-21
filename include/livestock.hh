#ifndef LIVESTOCK_HH
#define LIVESTOCK_HH

#include "prelude.h"

struct LivestockDayUpdateInfo
{
    struct AgeDeathRateEntry
    {
        /* +00 */ u16 age;
        /* +02 */ u8 death_rate;
    };

    /* +00 */ u8 fed_happy_rate;
    /* +01 */ u8 unfed_unhappy_rate;
    /* +02 */ u8 unhappy_sick_rates[7];
    /* +09 */ u8 neglect_death_rates[5];
    /* +10 */ AgeDeathRateEntry natural_death_rates[4];
};

#endif // LIVESTOCK_HH
