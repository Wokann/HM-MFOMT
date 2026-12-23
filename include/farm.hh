#ifndef FARM_HH
#define FARM_HH

#include "prelude.h"

#include "utility/fixed_str.hh"
#include "utility/vec2.hh"
#include "horse.hh"
#include "shipping_bin.hh"
#include "farm_house.hh"
#include "barn.hh"
#include "coop.hh"
#include "field.hh"

struct Farm
{
    // clang-format off

    enum { FIELD_WIDTH = 43 };
    enum { FIELD_HEIGHT = 25 };

    enum { MAX_STORED_LUMBER = 999 };

    // clang-format on

    // Optional horse storage is copied word-by-word even when unoccupied.
    typedef u32 HorseStorage[(sizeof(Horse) + sizeof(u32) - 1) / sizeof(u32)];

    Farm(char const * name);
    Farm(Farm const & other);

    static Vec2 GetBarnExitPosition();
    static Vec2 GetCoopExitPosition();

    char const * GetName() const;
    u32 GetStoredLumberCount() const;
    Horse const * GetHorse() const;
    bool HasBeehiveHoney() const;
    bool HasGoldenLumber() const;
    bool HasFoundFieldPowerBerry() const;

    void AddStoredLumber(u32 added);
    void SubtractStoredLumber(u32 taken);
    void SetHorse(Horse const & horse);
    Horse * GetHorse();
    void RemoveHorse();
    void ClearBeehiveHoney();
    void DayUpdate(int weather, GameDate const & date);
    void MarkFieldPowerBerryFound();

    /* +0000 */ FixedStr<12> name;
    /* +0010 */ u32 stored_lumber_count : 10;
    /* +0010 */ bool has_horse : 1;
    /* +0010 */ bool beehive_honey_available : 1;
    /* +0010 */ bool field_power_berry_found : 1;
    /* +0014 */ HorseStorage horse_storage;
    /* +0040 */ ShippingBin shipping_bin;
    /* +01E0 */ FarmHouse farm_house;
    /* +040C */ Coop coop;
    /* +05EC */ Barn barn;
    /* +09D8 */ Field<FIELD_WIDTH, FIELD_HEIGHT> field;
};


#endif // FARM_HH
