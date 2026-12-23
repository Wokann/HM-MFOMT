#ifndef BARN_HH
#define BARN_HH

#include "constants/animals.h"
#include "prelude.h"

#include "utility/fixed_str.hh"
#include "utility/vec2.hh"
#include "placeholder.hh"
#include "sheep.hh"
#include "cow.hh"

struct Barn
{
    enum
    {
        STALLS_PER_ROW = 4,
        STALLS_PER_SECTION = STALLS_PER_ROW * 2,
        MAX_CAPACITY = STALLS_PER_SECTION * 2,
        MAX_STORED_BUSHELS = 999,
    };

    struct Stall
    {
        enum Kind
        {
            KIND_SHEEP,
            KIND_COW,
        };

        Stall();

        bool IsEmpty() const;
        BarnAnimal const * AsBarnAnimal() const;
        Cow const * AsCow() const;
        Sheep const * AsSheep() const;
        BarnAnimal * AsBarnAnimal();
        Cow * AsCow();
        Sheep * AsSheep();
        bool InsertCow(Cow const & to_copy);
        bool InsertSheep(Sheep const & to_copy);
        void Remove();

        /* +00 */ bool occupied : 1;
        /* +00 */ Kind kind : 1;
        /* +04 */ PlaceholderEither<Sheep, Cow> placeholder;
    };

    Barn();
    Barn(Barn const & other);

    static Vec2 GetEntrancePosition();

    u32 GetUpgradeLevel() const;
    u32 GetStoredBushelCount() const;
    u32 GetCapacity() const;
    u32 GetPregnancyStallCapacity() const;
    bool HasBushelForStall(u32 stall_index) const;
    bool HasBushelForPregnancyStall(u32 pregnancy_stall_idx) const;
    bool HasCheeseMaker() const;
    bool HasYarnMaker() const;
    Cow const * GetCow(u32 stall_index) const;
    Sheep const * GetSheep(u32 stall_index) const;
    BarnAnimal const * GetBarnAnimal(u32 stall_index) const;
    int GetNextFreeStall(u32 stall_index) const;
    u32 CountCows() const;
    u32 CountSheeps() const;
    u32 CountBarnAnimals() const;
    int GetContestAnimalIndex() const;
    Vec2 GetStallPosition(u32 stall_index) const;
    Vec2 GetPregnancyStallPosition(u32 pregnancy_stall_idx) const;
    int GetFreePregnancyStall() const;
    bool IsReadyToGiveBirth(u32 pregnancy_stall_idx) const;
    int GetPregnancyStallLinkedStall(u32 pregnancy_stall_idx) const;
    Vec2 GetNewbornPosition(u32 pregnancy_stall_idx) const;
    u32 GetLongestLivedCowAge() const;
    char const * GetLongestLivedCowName() const;
    u32 GetLongestLivedSheepAge() const;
    char const * GetLongestLivedSheepName() const;
    void Upgrade();
    void AddStoredBushels(u32 amount);
    void SubtractStoredBushels(u32 amount);
    void SetBushelForStall(u32 stall_index);
    void ClearBushelForStall(u32 stall_index);
    void SetBushelForPregnancyStall(u32 pregnancy_stall_idx);
    void ClearBushelForPregnancyStall(u32 pregnancy_stall_idx);
    void InstallCheeseMaker();
    void InstallYarnMaker();
    Cow * GetCow(u32 stall_index);
    Sheep * GetSheep(u32 stall_index);
    BarnAnimal * GetBarnAnimal(u32 stall_index);
    int InsertCow(Cow const & to_copy);
    int InsertSheep(Sheep const & to_copy);
    void Remove(u32 stall_index);
    void RemoveAndRecordLifespan(u32 stall_index);
    void DayUpdate();
    void SetContestAnimalIndex(u32 stall_index);
    void ClearContestAnimalIndex();
    void MoveToPregnancyStall(u32 pregnancy_stall_idx, u32 stall_index);
    int AttemptBirth(u32 pregnancy_stall_idx);

    /* +00 */ u32 upgrade_level : 1;
    /* +00 */ u32 stored_bushel_count : 10;
    /* +01 */ bool has_cheese_maker : 1;
    /* +01 */ bool has_yarn_maker : 1;
    /* +01 */ u32 stall_bushels : MAX_CAPACITY;
    /* +03 */ u32 pregnancy_stall_bushels : BARN_PREGNANCY_STALL_CAPACITY_EXPANDED;
    /* +03 */ bool has_contest_animal : 1;
    /* +04 */ u32 contest_animal_index : 4;
    /* +04 */ u32 longest_lived_cow_age : 10;
    /* +05 */ u32 longest_lived_sheep_age : 10;
    /* +07 */ i8 pregnancy_stall_occupant[BARN_PREGNANCY_STALL_CAPACITY_EXPANDED];
    /* +0C */ FixedStr<12> longest_lived_cow_name;
    /* +1C */ FixedStr<12> longest_lived_sheep_name;
    /* +2C */ Stall stalls[MAX_CAPACITY];
};


#endif // BARN_HH
