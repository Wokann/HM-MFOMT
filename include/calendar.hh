#ifndef CALENDAR_HH
#define CALENDAR_HH

#include "constants/calendar.h"
#include "unknown_types.hh"

struct GameCalendar;

enum {
#if defined(REGION_JP)
    CALENDAR_SEASON_NAME_WIDTH = 3,
    CALENDAR_WEEKDAY_NAME_WIDTH = 3,
#elif defined(REGION_US)
    CALENDAR_SEASON_NAME_WIDTH = 7,
    CALENDAR_WEEKDAY_NAME_WIDTH = 5,
#endif
};
extern char const gText_Calendar_SeasonNames[4][CALENDAR_SEASON_NAME_WIDTH];
extern char const gText_Calendar_WeekdayNames[7][CALENDAR_WEEKDAY_NAME_WIDTH];
extern char const gText_Calendar_None[];

// Borrowed ROM label, returned as one word and consumed through its C-string view.
struct CalendarSeasonLabel
{
    char const * value;
    explicit CalendarSeasonLabel(char const * text) : value(text) {}
    operator char const *() const { return value; }
};

CalendarSeasonLabel GetCalendarSeasonLabel(Season season);
// Returns a borrowed weekday label, or the calendar fallback for an invalid index.
extern "C" char const * GetCalendarWeekdayLabel(unsigned int week_day);
// The first day before 06:00 still uses the preceding season.
// Keep the original word-sized return ABI for its native callers.
extern "C" u32 GetCalendarEffectiveSeason(GameCalendar const & calendar);
#endif // CALENDAR_HH
