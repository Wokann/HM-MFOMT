#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/family.h"
#include "constants/maps.h"
#include "child.hh"
#include "character_names_empty.hh"

#include <stdlib.h>
#include <string.h>

Child::Child()
    : Npc(ActorLocation(Location(MAP_FARMHOUSE, 100, 100), FACING_DOWN)),
      name(gText_CharacterName_Empty)
{
    birthday.season = SEASON_SPRING;
    birthday.day = 0;
    age_days = 0;
    // The default native constructor does not initialize can_walk or tail padding.
}

Child::Child(GameDate const & a_birthday, ActorLocation const & location)
    : Npc(location), name(gText_CharacterName_Empty)
{
    // Native birth initialization copies the entire packed date, including its spare bit.
    birthday = a_birthday;
    age_days = 0;
    can_walk = false;
}

char const * Child::GetName() const
{
    return name;
}

GameDate Child::GetBirthday() const
{
    return birthday;
}

u32 Child::GetAgeDays() const
{
    return age_days;
}

bool Child::CanWalk() const
{
    return can_walk;
}

void Child::SetCanWalk()
{
    can_walk = true;
}

void Child::DayUpdate()
{
    Npc::DayUpdate(rand() % 100);
    if (age_days < CHILD_AGE_DAYS_SATURATED_MAXIMUM)
        ++age_days;
}

void Child::SetName(char const * value)
{
    name = value;
}
