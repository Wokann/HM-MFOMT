#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_anna.hh"
#include "game_state.hh"

extern "C" u32 SelectAnnaSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.mary_gray_rival_wedding_pending)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 5;
    if (weekday == 1) {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 3;
        return 4;
    }
    if (save.clock.weather_today == WEATHER_SUNNY)
        return 1;
    return 2;
}

#include "generated/npcs/anna.inc"
