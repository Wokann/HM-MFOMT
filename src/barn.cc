#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/upgrades.h"
#include "utility/algorithm.hh"
#include "barn.hh"

#include "utility/popcnt.hh"

#include <stdlib.h>
#include <algorithm>
#include <new>

Barn::Barn()
    : upgrade_level(FARM_BUILDING_STANDARD),
      stored_bushel_count(0),
      has_cheese_maker(false),
      has_yarn_maker(false),
      stall_bushels(0),
      pregnancy_stall_bushels(0),
      has_contest_animal(false),
      longest_lived_cow_age(0),
      longest_lived_sheep_age(0)
{
    FillN(pregnancy_stall_occupant, static_cast<int>(BARN_PREGNANCY_STALL_CAPACITY_EXPANDED), -1);
}

Vec2 Barn::GetEntrancePosition()
{
    return Vec2(184, 272);
}

u32 Barn::GetUpgradeLevel() const
{
    return upgrade_level;
}

u32 Barn::GetStoredBushelCount() const
{
    return stored_bushel_count;
}

u32 Barn::GetCapacity() const
{
    return std::min<u32>(MAX_CAPACITY, STALLS_PER_SECTION + upgrade_level * STALLS_PER_SECTION);
}

u32 Barn::GetPregnancyStallCapacity() const
{
    return BARN_PREGNANCY_STALL_CAPACITY_BASIC + upgrade_level;
}

bool Barn::HasBushelForStall(u32 stall_index) const
{
    if (stall_index < GetCapacity())
        return !!(stall_bushels & (1 << stall_index));

    return false;
}

bool Barn::HasBushelForPregnancyStall(u32 pregnancy_stall_idx) const
{
    if (pregnancy_stall_idx < GetPregnancyStallCapacity())
        return !!(pregnancy_stall_bushels & (1 << pregnancy_stall_idx));

    return false;
}

bool Barn::HasCheeseMaker() const
{
    return has_cheese_maker;
}

bool Barn::HasYarnMaker() const
{
    return has_yarn_maker;
}

Cow const * Barn::GetCow(u32 stall_index) const
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].AsCow();

    return nullptr;
}

Sheep const * Barn::GetSheep(u32 stall_index) const
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].AsSheep();

    return nullptr;
}

BarnAnimal const * Barn::GetBarnAnimal(u32 stall_index) const
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].AsBarnAnimal();

    return nullptr;
}

int Barn::GetNextFreeStall(u32 stall_index) const
{
    u32 capacity = GetCapacity();

    while (stall_index < capacity)
    {
        if (stalls[stall_index].IsEmpty())
            return stall_index;

        stall_index++;
    }

    return -1;
}

u32 Barn::CountCows() const
{
    u32 capacity = GetCapacity();
    u32 result = 0;

    for (u32 idx = 0; idx < capacity; idx++)
    {
        if (stalls[idx].AsCow() != nullptr)
            result++;
    }

    return result;
}

u32 Barn::CountSheeps() const
{
    u32 capacity = GetCapacity();
    u32 result = 0;

    for (u32 idx = 0; idx < capacity; idx++)
    {
        if (stalls[idx].AsSheep() != nullptr)
            result++;
    }

    return result;
}

u32 Barn::CountBarnAnimals() const
{
    u32 capacity = GetCapacity();
    u32 result = 0;

    for (u32 idx = 0; idx < capacity; idx++)
    {
        if (!stalls[idx].IsEmpty())
            result++;
    }

    return result;
}

int Barn::GetContestAnimalIndex() const
{
    if (has_contest_animal)
        return contest_animal_index;

    return -1;
}

Vec2 Barn::GetStallPosition(u32 stall_index) const
{
    u32 capacity = GetCapacity();

    if (stall_index >= capacity)
        stall_index %= capacity;

    u32 x_off = (stall_index % STALLS_PER_ROW) * 40;

    return Vec2((stall_index < STALLS_PER_SECTION) ? 216 + x_off : 456 + x_off,
        (stall_index % STALLS_PER_SECTION < STALLS_PER_ROW) ? 104 : 144);
}

Vec2 Barn::GetPregnancyStallPosition(u32 pregnancy_stall_idx) const
{
    return Vec2(32, 112 + 96 * pregnancy_stall_idx);
}

int Barn::GetFreePregnancyStall() const
{
    int free_count = GetCapacity() - CountBarnAnimals();

    if (free_count <= 0)
        return -1;

    int result = -1;

    u32 count = GetPregnancyStallCapacity();

    for (u32 i = 0; i < count; ++i)
    {
        if (pregnancy_stall_occupant[i] == -1)
        {
            if (result == -1)
                result = i;

            continue;
        }

        BarnAnimal const * barn_animal = stalls[pregnancy_stall_occupant[i]].AsBarnAnimal();

        if (barn_animal == nullptr || !barn_animal->IsPregnant())
        {
            if (result == -1)
                result = i;

            continue;
        }

        free_count--;

        if (free_count <= 0)
            return -1;
    }

    return result;
}

bool Barn::IsReadyToGiveBirth(u32 pregnancy_stall_idx) const
{
    if (pregnancy_stall_idx < GetPregnancyStallCapacity())
    {
        int stall_index = pregnancy_stall_occupant[pregnancy_stall_idx];

        if (stall_index < 0 || stall_index >= GetCapacity())
            return false;

        BarnAnimal const * barn_animal = stalls[stall_index].AsBarnAnimal();

        if (barn_animal != nullptr)
            return barn_animal->GetDaysPregnantHealthy() > 20 || barn_animal->GetDaysPregnant() >= 30;
    }

    return false;
}

int Barn::GetPregnancyStallLinkedStall(u32 pregnancy_stall_idx) const
{
    if (pregnancy_stall_idx < GetPregnancyStallCapacity())
        return pregnancy_stall_occupant[pregnancy_stall_idx];

    return -1;
}

Vec2 Barn::GetNewbornPosition(u32 pregnancy_stall_idx) const
{
    Vec2 vec = GetPregnancyStallPosition(pregnancy_stall_idx);
    vec.x += 32;
    return vec;
}

u32 Barn::GetLongestLivedCowAge() const
{
    return longest_lived_cow_age;
}

char const * Barn::GetLongestLivedCowName() const
{
    return longest_lived_cow_name;
}

u32 Barn::GetLongestLivedSheepAge() const
{
    return longest_lived_sheep_age;
}

char const * Barn::GetLongestLivedSheepName() const
{
    return longest_lived_sheep_name;
}

void Barn::Upgrade()
{
    if (upgrade_level == FARM_BUILDING_STANDARD)
        upgrade_level += 1;
}

void Barn::AddStoredBushels(u32 amount)
{
    stored_bushel_count = std::min<u32>(MAX_STORED_BUSHELS, stored_bushel_count + amount);
}

void Barn::SubtractStoredBushels(u32 amount)
{
    if (stored_bushel_count <= amount)
        stored_bushel_count = 0;
    else
        stored_bushel_count -= amount;
}

void Barn::SetBushelForStall(u32 stall_index)
{
    if (stall_index < GetCapacity())
    {
        if ((stall_bushels & (1 << stall_index)) == 0)
            stall_bushels |= (1 << stall_index);
    }
}

void Barn::ClearBushelForStall(u32 stall_index)
{
    if (stall_index < GetCapacity())
    {
        if ((stall_bushels & (1 << stall_index)) != 0)
            stall_bushels &= ~(1 << stall_index);
    }
}

void Barn::SetBushelForPregnancyStall(u32 pregnancy_stall_idx)
{
    if (pregnancy_stall_idx < GetPregnancyStallCapacity())
    {
        if ((pregnancy_stall_bushels & (1 << pregnancy_stall_idx)) == 0)
            pregnancy_stall_bushels |= (1 << pregnancy_stall_idx);
    }
}

void Barn::ClearBushelForPregnancyStall(u32 pregnancy_stall_idx)
{
    if (pregnancy_stall_idx < GetPregnancyStallCapacity())
    {
        if ((pregnancy_stall_bushels & (1 << pregnancy_stall_idx)) != 0)
            pregnancy_stall_bushels &= ~(1 << pregnancy_stall_idx);
    }
}

void Barn::InstallCheeseMaker()
{
    if (!has_cheese_maker)
        has_cheese_maker = true;
}

void Barn::InstallYarnMaker()
{
    if (!has_yarn_maker)
        has_yarn_maker = true;
}

Cow * Barn::GetCow(u32 stall_index)
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].AsCow();

    return nullptr;
}

Sheep * Barn::GetSheep(u32 stall_index)
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].AsSheep();

    return nullptr;
}

BarnAnimal * Barn::GetBarnAnimal(u32 stall_index)
{
    if (stall_index < GetCapacity())
        return stalls[stall_index].AsBarnAnimal();

    return nullptr;
}

int Barn::InsertCow(Cow const & to_copy)
{
    for (int idx = GetNextFreeStall(0); idx >= 0; idx = GetNextFreeStall(idx + 1))
    {
        if (stalls[idx].InsertCow(to_copy))
            return idx;
    }

    return -1;
}

int Barn::InsertSheep(Sheep const & to_copy)
{
    for (int idx = GetNextFreeStall(0); idx >= 0; idx = GetNextFreeStall(idx + 1))
    {
        if (stalls[idx].InsertSheep(to_copy))
            return idx;
    }

    return -1;
}

void Barn::Remove(u32 stall_index)
{
    stalls[stall_index].Remove();
}

void Barn::RemoveAndRecordLifespan(u32 stall_index)
{
    BarnAnimal * barn_animal = GetBarnAnimal(stall_index);
    // Keep the sheep record inputs live across the cow lookup.
    BarnAnimal * sheep = barn_animal;

    if (barn_animal != nullptr)
    {
        u32 age = barn_animal->GetAge();
        u32 sheep_age = age;

        if (GetCow(stall_index) != nullptr)
        {
            if (longest_lived_cow_age < age)
            {
                longest_lived_cow_age = age;
                longest_lived_cow_name = barn_animal->GetName();
            }
        }
        else
        {
            if (longest_lived_sheep_age < sheep_age)
            {
                longest_lived_sheep_age = sheep_age;
                longest_lived_sheep_name = sheep->GetName();
            }
        }

        Remove(stall_index);
    }
}

void Barn::DayUpdate()
{
    u32 feed_count = popcnt(stall_bushels);
    stall_bushels = 0;

    feed_count += popcnt(pregnancy_stall_bushels);

    for (u32 capacity = GetPregnancyStallCapacity(), i = 0; i < capacity; ++i)
    {
        if (pregnancy_stall_occupant[i] < 0)
            continue;

        BarnAnimal * barn_animal = stalls[pregnancy_stall_occupant[i]].AsBarnAnimal();
        // Preserve the stall occupant across the feeding calls.
        BarnAnimal * occupant = barn_animal;

        if (barn_animal == nullptr)
            continue;

        if (!barn_animal->IsPregnant())
            continue;

        if ((pregnancy_stall_bushels & (1 << i)) != 0)
        {
            feed_count--;
            barn_animal->SetFed();
        }

        Vec2 const & position = GetPregnancyStallPosition(i);
        occupant->SetLocation(ActorLocation(Location(MAP_BARN, position.x, position.y), FACING_RIGHT));
    }

    pregnancy_stall_bushels = 0;

    for (u32 capacity = GetCapacity(), i = 0; i < capacity; ++i)
    {
        if (stalls[i].IsEmpty())
            continue;

        Cow * cow = stalls[i].AsCow();
        Sheep * sheep = stalls[i].AsSheep();

        if (cow == nullptr && sheep == nullptr)
            continue;

        BarnAnimal * barn_animal = cow == nullptr ? sheep : cow;

        if (has_contest_animal && i == contest_animal_index)
        {
            barn_animal->SetFed();
        }
        else
        {
            if (!barn_animal->HasBeenFed() && !barn_animal->IsPregnant() && feed_count != 0)
            {
                if (barn_animal->GetLocation().GetMap() == MAP_BARN)
                {
                    feed_count--;
                    barn_animal->SetFed();
                }
            }
        }

        if (cow != nullptr)
            cow->DayUpdate();
        else
            sheep->DayUpdate();
    }
}

void Barn::SetContestAnimalIndex(u32 stall_index)
{
    u32 capacity = GetCapacity();

    if (stall_index >= capacity)
        stall_index %= capacity;

    if (!stalls[stall_index].IsEmpty())
    {
        has_contest_animal = true;
        contest_animal_index = stall_index;
    }
}

void Barn::ClearContestAnimalIndex()
{
    has_contest_animal = false;
}

void Barn::MoveToPregnancyStall(u32 pregnancy_stall_idx, u32 stall_index)
{
    if (pregnancy_stall_idx < GetPregnancyStallCapacity() && stall_index < GetCapacity())
    {
        struct BarnAnimal const * barn_animal = stalls[stall_index].AsBarnAnimal();

        if (barn_animal != nullptr && barn_animal->IsPregnant())
            pregnancy_stall_occupant[pregnancy_stall_idx] = stall_index;
    }
}

int Barn::AttemptBirth(u32 pregnancy_stall_idx)
{
    Vec2 vec;

    if (!IsReadyToGiveBirth(pregnancy_stall_idx))
        return -1;

    int stall_index = pregnancy_stall_occupant[pregnancy_stall_idx];
    pregnancy_stall_occupant[pregnancy_stall_idx] = -1;

    vec = GetNewbornPosition(pregnancy_stall_idx);
    ActorLocation actor_location = ActorLocation(Location(MAP_BARN, vec.x, vec.y), FACING_LEFT);

    Cow * parent_cow = stalls[stall_index].AsCow();

    if (parent_cow != nullptr)
    {
        parent_cow->ResetPregnancy();

        Cow new_cow(actor_location, 0, 0);

        u32 max_new_affection = parent_cow->GetAffection() / 2;
        if (max_new_affection > 1)
            new_cow.AddAffection(rand() % max_new_affection);

        return InsertCow(new_cow);
    }

    Sheep * parent_sheep = stalls[stall_index].AsSheep();

    if (parent_sheep != nullptr)
    {
        parent_sheep->ResetPregnancy();

        Sheep new_sheep(actor_location, 0, 0);

        u32 max_new_affection = parent_sheep->GetAffection() / 2;
        if (max_new_affection > 1)
            new_sheep.AddAffection(rand() % max_new_affection);

        return InsertSheep(new_sheep);
    }

    return -1;
}

Barn::Stall::Stall()
    : occupied(false)
{
}

bool Barn::Stall::IsEmpty() const
{
    return !occupied;
}

BarnAnimal const * Barn::Stall::AsBarnAnimal() const
{
    return occupied ? reinterpret_cast<BarnAnimal const *>(&placeholder) : nullptr;
}

Cow const * Barn::Stall::AsCow() const
{
    return (occupied && kind == KIND_COW) ? reinterpret_cast<Cow const *>(&placeholder) : nullptr;
}

Sheep const * Barn::Stall::AsSheep() const
{
    return (occupied && kind == KIND_SHEEP) ? reinterpret_cast<Sheep const *>(&placeholder) : nullptr;
}

BarnAnimal * Barn::Stall::AsBarnAnimal()
{
    return occupied ? reinterpret_cast<BarnAnimal *>(&placeholder) : nullptr;
}

Cow * Barn::Stall::AsCow()
{
    return (occupied && kind == KIND_COW) ? reinterpret_cast<Cow *>(&placeholder) : nullptr;
}

Sheep * Barn::Stall::AsSheep()
{
    return (occupied && kind == KIND_SHEEP) ? reinterpret_cast<Sheep *>(&placeholder) : nullptr;
}

bool Barn::Stall::InsertCow(Cow const & to_copy)
{
    if (!occupied)
    {
        new (&placeholder) Cow(to_copy);

        kind = KIND_COW;
        occupied = true;

        return true;
    }

    return false;
}

bool Barn::Stall::InsertSheep(Sheep const & to_copy)
{
    if (!occupied)
    {
        new (&placeholder) Sheep(to_copy);

        kind = KIND_SHEEP;
        occupied = true;

        return true;
    }

    return false;
}

void Barn::Stall::Remove()
{
    if (occupied)
        occupied = false;
}
