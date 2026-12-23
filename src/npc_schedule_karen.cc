#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_karen.hh"
#include "game_state.hh"

extern "C" u32 SelectKarenSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.npcs.rick.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 9;
        if (weekday == DAY_OF_WEEK_SUNDAY)
            return 7;
        return 6;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 8;
    if (save.event_state.rick_and_karen_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_TUESDAY) {
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 5;
        return 4;
    }
    if (weekday == DAY_OF_WEEK_SUNDAY)
        return 3;
    if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
        return 2;
    return 1;
}

#include "generated/npcs/karen.inc"
