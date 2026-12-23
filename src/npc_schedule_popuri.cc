#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_popuri.hh"
#include "game_state.hh"

extern "C" u32 SelectPopuriSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (save.npcs.kai.GetRivalEventCount() > 4) {
        if (season != SEASON_SUMMER)
            return 0;
        if (static_cast<u8>(IsNpcScheduleDateListed(SEASON_SUMMER, day)))
            return 8;
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 10;
        return 9;
    }
    if (season == SEASON_FALL && day == DAY_30
        && save.event_state.pumpkin_festival_popuri_treat_visit_state != 2)
        return 7;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 6;
    if (save.event_state.popuri_and_kai_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_SUNDAY) {
        if (season == SEASON_SUMMER)
            return 5;
        if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
            return 4;
        return 3;
    }
    if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
        return 2;
    return 1;
}

#include "generated/npcs/popuri.inc"
