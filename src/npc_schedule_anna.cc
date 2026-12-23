#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_anna.hh"
#include "game_state.hh"

extern "C" u32 SelectAnnaSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 5;
    if (weekday == 1)
    {
        if (save.clock.weather_today == 0)
            return 3;
        else
            return 4;
    }
    if (save.clock.weather_today == 0)
        return 1;
    return 2;
}

#include "generated/npcs/anna.inc"
