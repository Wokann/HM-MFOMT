#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_thomas.hh"
#include "game_state.hh"

extern "C" u32 SelectThomasSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if (season == SEASON_WINTER && day == DAY_02
        && save.event_state.thomas_random_item_request_event_state == 2
        && (u32)save.event_state.thomas_random_item_request_choice == 0)
    {
        if (save.event_state.thomas_random_item_request_delivery_state != 2)
            return 7;
        return 0;
    }
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 6;
    if (weekday == DAY_OF_WEEK_SATURDAY)
    {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 2;
        else
            return 3;
    }
    if (weekday == DAY_OF_WEEK_SUNDAY)
    {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 4;
        else
            return 5;
    }
    return 1;
}

#include "generated/npcs/thomas.inc"
