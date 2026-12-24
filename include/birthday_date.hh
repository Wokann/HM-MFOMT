#ifndef BIRTHDAY_DATE_HH
#define BIRTHDAY_DATE_HH

#include "constants/calendar.h"
#include "calendar_types.hh"

// Resolve dates from the zero-based saved day or the one-based display day.
static inline u32 NormalizeBirthdayDay(u32 day)
{
    if (day >= DAYS_PER_SEASON)
        day %= DAYS_PER_SEASON;
    return day;
}

static inline GameDate BirthdayDateFromDisplayedDay(Season season, i32 displayed_day)
{
    GameDate date;
    date.season = season;
    date.day = NormalizeBirthdayDay(displayed_day - 1);
    return date;
}

static inline void SetBirthdayDate(GameDate & destination, Season season,
    u32 const & requested_day)
{
    destination.season = season;
    destination.day = NormalizeBirthdayDay(requested_day);
}

#endif // BIRTHDAY_DATE_HH
