#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/upgrades.h"
#include "coop.hh"

#include "utility/popcnt.hh"

#include <stdlib.h> // rand
#include <algorithm>
#include <new>

Coop::Coop()
    : upgrade_level(FARM_BUILDING_STANDARD),
      stored_bushel_count(0),
      has_mayonnaise_maker(false),
      stall_bushels(0),
      has_contest_animal(false),
      longest_lived_chicken_age(0)
{
}

Vec2 Coop::GetEntrancePosition()
{
    return Vec2(120, 216);
}

u32 Coop::GetUpgradeLevel() const
{
    return upgrade_level;
}

u32 Coop::GetStoredBushelCount() const
{
    return stored_bushel_count;
}

u32 Coop::GetCapacity() const
{
    return std::min<u32>(MAX_CAPACITY, BASIC_CAPACITY + upgrade_level * BASIC_CAPACITY);
}

bool Coop::HasBushelForStall(u32 stall_index) const
{
    if (stall_index < GetCapacity())
        return !!(stall_bushels & (1 << stall_index));

    return false;
}

bool Coop::HasMayonnaiseMaker() const
{
    return has_mayonnaise_maker;
}

Chicken const * Coop::GetChicken(u32 stall_index) const
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].GetChicken();

    return nullptr;
}

int Coop::GetNextFreeStall(u32 stall_index) const
{
    u32 capacity = GetCapacity();

    while (stall_index < capacity)
    {
        if (stalls[stall_index].IsFree())
            return stall_index;

        stall_index++;
    }

    return -1;
}

u32 Coop::CountChickens() const
{
    u32 capacity = GetCapacity();
    u32 result = 0;

    for (u32 idx = 0; idx < capacity; idx++)
    {
        if (stalls[idx].GetChicken() != nullptr)
            result++;
    }

    return result;
}

u32 Coop::GetIncubatorCapacity() const
{
    return upgrade_level == FARM_BUILDING_STANDARD ? COOP_INCUBATOR_CAPACITY_BASIC
                              : COOP_INCUBATOR_CAPACITY_EXPANDED;
}

bool Coop::IsIncubatorOccupied(u32 incubator_idx) const
{
    if (incubator_idx < GetIncubatorCapacity())
    {
        return incubator[incubator_idx].IsOccupied();
    }

    return false;
}

Coop::Egg const * Coop::GetEgg(u32 stall_index) const
{
    if (stall_index < GetCapacity())
    {
        if (static_cast<u16>(egg[stall_index].location.map) < MAP_NONE)
            return &egg[stall_index];
    }

    return nullptr;
}

int Coop::GetContestAnimalIndex() const
{
    if (has_contest_animal)
        return contest_animal_index;

    return -1;
}

Vec2 Coop::GetStallPosition(u32 stall_index) const
{
    u32 capacity = GetCapacity();

    if (stall_index >= capacity)
        stall_index %= capacity;

    u32 x_off = stall_index * 24;

    return Vec2(136 + x_off, 96);
}

bool Coop::ShouldHatch(u32 incubator_idx) SHOULD_BE(const)
{
    if (incubator_idx < GetIncubatorCapacity())
        return incubator[incubator_idx].ShouldHatch();

    return false;
}

Vec2 Coop::GetHatchPosition(u32 incubator_idx) const
{
    return Vec2(40, 152 - 32 * incubator_idx);
}

u32 Coop::GetLongestLivedChickenAge() const
{
    return longest_lived_chicken_age;
}

char const * Coop::GetLongestLivedChickenName() const
{
    return longest_lived_chicken_name;
}

void Coop::Upgrade()
{
    if (upgrade_level == FARM_BUILDING_STANDARD)
        upgrade_level += 1;
}

void Coop::AddStoredBushels(u32 amount)
{
    stored_bushel_count = std::min<u32>(MAX_STORED_BUSHELS, stored_bushel_count + amount);
}

void Coop::SubtractStoredBushels(u32 amount)
{
    if (stored_bushel_count <= amount)
        stored_bushel_count = 0;
    else
        stored_bushel_count -= amount;
}

void Coop::SetBushelForStall(u32 stall_index)
{
    if (stall_index < GetCapacity())
    {
        if ((stall_bushels & (1 << stall_index)) == 0)
            stall_bushels |= (1 << stall_index);
    }
}

void Coop::ClearBushelForStall(u32 stall_index)
{
    if (stall_index < GetCapacity())
    {
        if ((stall_bushels & (1 << stall_index)) != 0)
            stall_bushels &= ~(1 << stall_index);
    }
}

void Coop::InstallMayonnaiseMaker()
{
    has_mayonnaise_maker = true;
}

Chicken * Coop::GetChicken(u32 stall_index)
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].GetChicken();

    return nullptr;
}

int Coop::InsertChicken(Chicken const & to_copy)
{
    for (int idx = GetNextFreeStall(0); idx >= 0; idx = GetNextFreeStall(idx + 1))
    {
        if (stalls[idx].Insert(to_copy))
            return idx;
    }

    return -1;
}

void Coop::Remove(u32 stall_index)
{
    if (stall_index < GetCapacity())
    {
        stalls[stall_index].Remove();
    }
}

void Coop::RemoveAndRecordLifespan(u32 stall_index)
{
    Chicken * chicken = GetChicken(stall_index);

    if (chicken != nullptr)
    {
        u32 age = chicken->GetAge();

        if (longest_lived_chicken_age < age)
        {
            longest_lived_chicken_age = age;
            longest_lived_chicken_name = chicken->GetName();
        }

        Remove(stall_index);
    }
}

void Coop::BeginIncubation(u32 incubator_idx)
{
    if (incubator_idx < GetIncubatorCapacity())
    {
        incubator[incubator_idx].BeginIncubation();
    }
}

void Coop::RemoveEgg(u32 stall_index)
{
    if (stall_index < GetCapacity())
    {
        egg[stall_index].location.map = MAP_NONE;
    }
}

void Coop::DayUpdate()
{
    u32 feed_count = popcnt(stall_bushels);
    stall_bushels = 0;

    for (u32 capacity = GetCapacity(), i = 0; i < capacity; ++i)
    {
        if (stalls[i].IsFree())
            continue;

        Chicken * chicken = stalls[i].GetChicken();

        if (chicken == nullptr)
            continue;

        if (has_contest_animal && i == contest_animal_index)
            chicken->SetFed();
        else if (!chicken->HasBeenFed())
        {
            if (chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK)
                chicken->SetFed();
            else if (feed_count != 0 && chicken->GetLocation().GetMap() == MAP_CHICKEN_COOP)
            {
                --feed_count;
                chicken->SetFed();
            }
        }

        chicken->DayUpdate();

        if (chicken->CanLayEgg())
        {
            egg[i] = Egg(chicken->GetLocation(), chicken->ConsumeProduct());
        }
    }

    for (u32 capacity = GetIncubatorCapacity(), i = 0; i < capacity; ++i)
    {
        if (incubator[i].IsOccupied())
            incubator[i].DayUpdate();
    }
}

void Coop::SetContestAnimalIndex(u32 stall_index)
{
    u32 capacity = GetCapacity();

    if (stall_index >= capacity)
        stall_index %= capacity;

    if (!stalls[stall_index].IsFree())
    {
        has_contest_animal = true;
        contest_animal_index = stall_index;
    }
}

void Coop::ClearContestAnimalIndex()
{
    has_contest_animal = false;
}

int Coop::AttemptHatch(u32 incubator_idx)
{
    if (ShouldHatch(incubator_idx))
    {
        incubator[incubator_idx].Remove();

        Vec2 vec;
        vec = GetHatchPosition(incubator_idx);

        ActorLocation actor_location(Location(MAP_CHICKEN_COOP, vec.x, vec.y), FACING_RIGHT);

        Chicken new_chicken(actor_location, 0, 0);
        new_chicken.AddAffection(rand() % 10);

        return InsertChicken(new_chicken);
    }

    return -1;
}

bool Coop::Stall::IsFree() const
{
    return !occupied;
}

Chicken const * Coop::Stall::GetChicken() const
{
    return !occupied ? nullptr : reinterpret_cast<Chicken const *>(&placeholder);
}

Chicken * Coop::Stall::GetChicken()
{
    return !occupied ? nullptr : reinterpret_cast<Chicken *>(&placeholder);
}

bool Coop::Stall::Insert(Chicken const & to_copy)
{
    if (!occupied)
    {
        new (&placeholder) Chicken(to_copy);

        occupied = true;

        return true;
    }

    return false;
}

void Coop::Stall::Remove()
{
    if (occupied)
        occupied = false;
}

bool Coop::Incubator::IsOccupied() const
{
    return occupied;
}

u32 Coop::Incubator::GetDaysLeft() const
{
    return occupied ? days_left : 0;
}

bool Coop::Incubator::ShouldHatch() SHOULD_BE(const)
{
    return occupied && days_left == 0;
}

void Coop::Incubator::BeginIncubation()
{
    occupied = true;
    days_left = 3;
}

void Coop::Incubator::DayUpdate()
{
    if (days_left > 0)
        days_left--;
}

void Coop::Incubator::Remove()
{
    occupied = false;
}
