#ifndef SCENE_CALENDAR_CORE_HH
#define SCENE_CALENDAR_CORE_HH

#include "prelude.h"

struct PACKED CalendarFestivalDate
{
    u8 season;
    u8 day;
};


extern CalendarFestivalDate const gCalendarFestivalDates[];

extern char const gText_Calendar_Spring[];
extern char const gText_Calendar_Summer[];
extern char const gText_Calendar_Autumn[];
extern char const gText_Calendar_Winter[];
extern char const gText_Calendar_Festival_NewYearFestival[];
extern char const gText_Calendar_Festival_SpringThanksgiving[];
extern char const gText_Calendar_Festival_SpringHorseRace[];
extern char const gText_Calendar_Festival_CookingFestival[];
extern char const gText_Calendar_Festival_BeachDay[];
extern char const gText_Calendar_Festival_ChickenFestival[];
extern char const gText_Calendar_Festival_CowFestival[];
extern char const gText_Calendar_Festival_FireworksFestival[];
extern char const gText_Calendar_Festival_MusicFestival[];
extern char const gText_Calendar_Festival_HarvestFestival[];
extern char const gText_Calendar_Festival_FullMoonFestival[];
extern char const gText_Calendar_Festival_FallHorseRace[];
extern char const gText_Calendar_Festival_SheepFestival[];
extern char const gText_Calendar_Festival_PumpkinFestival[];
extern char const gText_Calendar_Festival_WinterThanksgiving[];
extern char const gText_Calendar_Festival_StarryNightFestival[];
extern char const gText_Calendar_Festival_YearEndGathering[];
extern char const gText_Calendar_Festival_Marriage[];
extern char const gText_Calendar_Festival_WeddingAnniversary[];
extern char const gText_Calendar_Festival_NoPlans[];

#endif // SCENE_CALENDAR_CORE_HH
