#include "farm.hh"

#include <algorithm>
#include <new>

Farm::Farm(char const * name)
    : name(name), stored_lumber_count(0), has_horse(false), beehive_honey_available(true),
      field_power_berry_found(false)
{
}


Vec2 Farm::GetBarnExitPosition()
{
    return Vec2(0x1F8, 0x84);
}

Vec2 Farm::GetCoopExitPosition()
{
    return Vec2(0x8F, 0x20C);
}

char const * Farm::GetName() const
{
    return name;
}

u32 Farm::GetStoredLumberCount() const
{
    return stored_lumber_count;
}

Horse const * Farm::GetHorse() const
{
    return has_horse ? reinterpret_cast<Horse const *>(&horse_storage) : nullptr;
}

bool Farm::HasBeehiveHoney() const
{
    return beehive_honey_available;
}

bool Farm::HasGoldenLumber() const
{
    u32 row = 0, col = 0;

    for (row = 0; row < FIELD_HEIGHT; row++)
    {
        for (col = 0; col < FIELD_WIDTH; col++)
        {
            FieldPlot const & plot = field.PlotAt(col, row);

            if (plot.contents_stage != 0 && plot.contents_type == 0x1A)
                return true;
        }
    }

    return false;
}

bool Farm::HasFoundFieldPowerBerry() const
{
    return field_power_berry_found;
}

void Farm::AddStoredLumber(u32 added)
{
    stored_lumber_count = std::min<u32>(MAX_STORED_LUMBER, stored_lumber_count + added);
}

void Farm::SubtractStoredLumber(u32 taken)
{
    if (stored_lumber_count <= taken)
    {
        stored_lumber_count = 0;
    }
    else
    {
        stored_lumber_count = stored_lumber_count - taken;
    }
}

void Farm::SetHorse(Horse const & a_horse)
{
    if (!has_horse)
    {
        new (&horse_storage) Horse(a_horse);

        has_horse = true;
    }
}

Horse * Farm::GetHorse()
{
    return has_horse ? reinterpret_cast<Horse *>(&horse_storage) : nullptr;
}

void Farm::RemoveHorse()
{
    has_horse = false;
}

void Farm::ClearBeehiveHoney()
{
    beehive_honey_available = 0;
}

void Farm::DayUpdate(int weather, GameDate const & date)
{
    beehive_honey_available = true;

    Horse * horse = GetHorse();

    if (horse != nullptr)
        horse->DayUpdate();

    farm_house.DayUpdate(date.season);
    coop.DayUpdate();
    barn.DayUpdate();
    field.DayUpdate(weather, date);
}

void Farm::MarkFieldPowerBerryFound()
{
    field_power_berry_found = true;
}
