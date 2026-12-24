#ifndef CALENDAR_TYPES_HH
#define CALENDAR_TYPES_HH

#include "prelude.h"
#include "constants/calendar.h"

struct PACKED GameDate
{
    struct PACKED SeasonValue {
        Season value : 2;

        explicit SeasonValue(Season input) : value(input) {}
        SeasonValue & operator+=(u32 seasons)
        {
            value = static_cast<Season>(static_cast<u32>(value) + seasons);
            return *this;
        }

        SeasonValue & operator-=(u32 seasons)
        {
            value = static_cast<Season>(static_cast<u32>(value) - seasons);
            return *this;
        }
    };

    /* bit 0 */ Season season : 2;
    /* bit 2 */ u8 day : 5;

    GameDate() {}
    // Explicit construction stores the supplied packed day field.
    GameDate(Season season, u32 day)
        : season(season), day(day) {}

    Season GetSeason() const { return season; }
    unsigned int GetDay() const { return day; }
    bool operator==(GameDate other) const { return season == other.season && day == other.day; }
    GameDate & operator++()
    {
        u32 next_day = day;
        if (++next_day == DAYS_PER_SEASON) {
            SeasonValue next_season(GetSeason());
            next_season.value = static_cast<Season>(next_season.value + 1);
            season = next_season.value;
            next_day = 0;
        }
        day = next_day;
        return *this;
    }
    GameDate & operator--()
    {
        u32 previous_day = GetDay();
        if (previous_day == 0) {
            SeasonValue previous(GetSeason());
            previous -= 1;
            season = previous.value;
            previous_day = DAYS_PER_SEASON - 1;
        } else {
            --previous_day;
        }
        day = previous_day;
        return *this;
    }
    GameDate & operator+=(u32 days)
    {
        u32 remainder;
        u32 seasons;
        if (days < DAYS_PER_SEASON) {
            remainder = days;
            seasons = 0;
        } else {
            remainder = days % DAYS_PER_SEASON;
            seasons = days / DAYS_PER_SEASON;
        }
        u32 next_day = GetDay() + remainder;
        if (next_day >= DAYS_PER_SEASON) {
            ++seasons;
            next_day -= DAYS_PER_SEASON;
        }
        SeasonValue next_season(GetSeason());
        next_season += seasons;
        season = next_season.value;
        day = next_day;
        return *this;
    }
    GameDate const operator+(u32 days) const
    {
        return GameDate(*this) += days;
    }
    GameDate & operator-=(u32 days)
    {
        u32 remainder;
        u32 seasons;
        if (days < DAYS_PER_SEASON) {
            remainder = days;
            seasons = 0;
        } else {
            remainder = days % DAYS_PER_SEASON;
            seasons = days / DAYS_PER_SEASON;
        }
        u32 current_day = GetDay();
        u32 borrowed_days = remainder - DAYS_PER_SEASON;
        u32 previous_day = current_day - borrowed_days;
        if (previous_day < DAYS_PER_SEASON)
            ++seasons;
        else
            previous_day -= DAYS_PER_SEASON;
        SeasonValue previous_season(GetSeason());
        previous_season -= seasons;
        season = previous_season.value;
        day = previous_day;
        return *this;
    }
    GameDate const operator-(u32 days) const
    {
        return GameDate(*this) -= days;
    }
    void AdvanceDay(u32 days_per_season)
    {
        u32 next_day = day + 1;
        if (next_day == days_per_season) {
            u8 & encoded = *reinterpret_cast<u8 *>(this);
            u32 next_season = GetSeason();
            // Keep the day and reserved high bit while carrying the season.
            i32 preserve_mask = ~3;
            ++next_season;
            next_season &= 3;
            i8 old_bits = static_cast<i8>(encoded) & preserve_mask;
            encoded = old_bits | next_season;
            next_day = 0;
        }
        day = next_day;
    }
};

struct PACKED ALIGN(2) GameTime
{
    /* bit 0 */ u8 clock_hour : 5;
    /* bit 5 */ u8 clock_minute : 6;

    GameTime() : clock_hour(0), clock_minute(0) {}
    GameTime(u8 hour, u8 minute) : clock_hour(hour), clock_minute(minute) {}

    unsigned int GetHour() const { return clock_hour; }
};

#endif // CALENDAR_TYPES_HH
