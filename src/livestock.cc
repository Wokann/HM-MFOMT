#include "constants/animals.h"
#include "livestock.hh"

#include <stdlib.h>
#include <algorithm>

Livestock::Livestock(char const * name, ActorLocation const & location, u32 age, u32 days_fed)
    : Animal(name, location, age)
{
    this->days_fed = days_fed;
    fed = false;
    unhappy = false;
    sick = false;
    life_state = LIVESTOCK_LIFE_STATE_ALIVE;
    days_unhappy = 0;
    days_sick = 0;
    current_outdoor_minutes = 0;
    total_outdoor_minutes = 0;
}

Livestock::Livestock(ActorLocation const & location, u32 age, u32 days_fed)
    : Animal(location, age)
{
    this->days_fed = days_fed;
    fed = false;
    unhappy = false;
    sick = false;
    life_state = LIVESTOCK_LIFE_STATE_ALIVE;
    days_unhappy = 0;
    days_sick = 0;
    current_outdoor_minutes = 0;
    total_outdoor_minutes = 0;
}

u32 Livestock::GetDaysFed() const
{
    return days_fed;
}

bool Livestock::HasBeenFed() const
{
    return fed;
}

bool Livestock::IsUnhappy() const
{
    return unhappy;
}

bool Livestock::IsSick() const
{
    return sick;
}

i32 Livestock::GetLifeState() const
{
    return life_state;
}

u32 Livestock::GetCurrentOutdoorMinutes() const
{
    return current_outdoor_minutes;
}

u32 Livestock::GetOutdoorMinutes() const
{
    return total_outdoor_minutes;
}

Livestock::ProductRank Livestock::GetProductRank() const
{
    u32 affection = GetAffection();

    if (affection <= PRODUCT_RANK_S_MAX_AFFECTION)
        return PRODUCT_RANK_S;

    if (affection <= PRODUCT_RANK_M_MAX_AFFECTION)
        return PRODUCT_RANK_M;

    if (IsFestivalWinner())
    {
        if (GetOutdoorMinutes() >= PRODUCT_RANK_P_OUTDOOR_MINUTES)
            return PRODUCT_RANK_P;
        else
            return PRODUCT_RANK_G;
    }

    return PRODUCT_RANK_L;
}

void Livestock::AddOutdoorMinutes(u32 minutes)
{
    if (current_outdoor_minutes < MAX_CURRENT_OUTDOOR_MINUTES)
    {
        current_outdoor_minutes = std::min<u32>(current_outdoor_minutes + minutes, MAX_CURRENT_OUTDOOR_MINUTES);
    }

    if (total_outdoor_minutes < MAX_TOTAL_OUTDOOR_MINUTES)
    {
        total_outdoor_minutes = std::min<u32>(total_outdoor_minutes + minutes, MAX_TOTAL_OUTDOOR_MINUTES);
    }
}

void Livestock::ResetCurrentOutdoorMinutes()
{
    current_outdoor_minutes = 0;
}

void Livestock::SetSick()
{
    sick = true;
}

void Livestock::ResetSick()
{
    sick = false;
    days_sick = 0;
}

void Livestock::SetUnhappy()
{
    unhappy = true;
}

void Livestock::ResetUnhappy()
{
    unhappy = false;
    days_unhappy = 0;
}

void Livestock::SetFed()
{
    if (!fed)
        fed = true;
}

void Livestock::DayUpdate(LivestockDayUpdateInfo const * info)
{
    Animal::DayUpdate();

    bool was_fed = fed;

    if (was_fed)
    {
        if (days_fed < MAX_DAYS_FED)
            days_fed++;

        fed = false;
    }

    current_outdoor_minutes = 0;

    if (unhappy)
    {
        if (was_fed)
        {
            if (rand() % 100 < info->fed_happy_rate)
                unhappy = false;
        }
    }
    else
    {
        if (!was_fed)
        {
            if (rand() % 100 < info->unfed_unhappy_rate)
                unhappy = true;
        }
    }

    if (unhappy)
    {
        u32 tmp = days_unhappy;
        if (tmp < MAX_DAYS_UNHAPPY)
        {
            tmp++;
            days_unhappy = tmp;
        }
    }
    else
    {
        days_unhappy = 0;
    }

    if (!sick)
    {
        if (unhappy)
        {
            u32 idx;

            if (days_unhappy > 0)
                idx = days_unhappy - 1;
            else
                idx = 0;

            if (ARRAY_COUNT(info->unhappy_sick_rates) - 1 < idx)
                idx = ARRAY_COUNT(info->unhappy_sick_rates) - 1;

            if (rand() % 100 < info->unhappy_sick_rates[idx])
                sick = true;
        }
    }

    if (sick)
    {
        if (days_sick < MAX_DAYS_SICK)
            days_sick++;
    }
    else
    {
        days_sick = 0;
    }

    i32 next_life_state = LIVESTOCK_LIFE_STATE_ALIVE;

    if (sick)
    {
        u32 idx;

        if (days_sick != 0)
        {
            idx = days_sick - 1;
        }
        else
        {
            idx = 0;
        }

        if (ARRAY_COUNT(info->neglect_death_rates) - 1 < idx)
            idx = ARRAY_COUNT(info->neglect_death_rates) - 1;

        if (rand() % 100 < info->neglect_death_rates[idx])
            next_life_state = LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT;
    }

    if (next_life_state == LIVESTOCK_LIFE_STATE_ALIVE)
    {
        LivestockDayUpdateInfo::AgeDeathRateEntry const * it = info->natural_death_rates;
        LivestockDayUpdateInfo::AgeDeathRateEntry const * end = info->natural_death_rates + ARRAY_COUNT(info->natural_death_rates);

        u32 age = GetAge();

        while (it + 1 != end && ((it + 1)->age <= age))
        {
            it = it + 1;
        }

        if (rand() % 100 < it->death_rate)
            next_life_state = LIVESTOCK_LIFE_STATE_DIED_NATURALLY;
    }

    life_state = next_life_state;
}
