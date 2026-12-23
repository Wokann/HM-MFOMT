#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_mary.hh"
#include "game_state.hh"

extern "C" u32 SelectMarySchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.npcs.gray.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 8;
        if (weekday == DAY_OF_WEEK_THURSDAY) {
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 6;
            return 5;
        }
        return 4;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 7;
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_MONDAY) {
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 3;
        return 2;
    }
    return 1;
}

#include "generated/npcs/mary.inc"
