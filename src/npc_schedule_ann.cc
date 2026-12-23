#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_ann.hh"
#include "game_state.hh"

extern "C" u32 SelectAnnSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 6;
    if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
        return 0;
    if (season == SEASON_FALL && day == DAY_05)
        return 5;
    if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
        return 2;
    return 1;
}

#include "generated/npcs/ann.inc"
