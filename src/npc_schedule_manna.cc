#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_manna.hh"
#include "game_state.hh"

extern "C" u32 SelectMannaSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 5;
    if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
        return 0;
    if (save.clock.weather_today == 0)
    {
        if (weekday == 6)
        {
            if ((u32)save.event_state.told_cliff_about_grape_harvest_job == 1
                && save.event_state.cliff_permanent_winery_job_event_state == 2)
                return 4;
            return 3;
        }
        return 1;
    }
    return 2;
}

#include "generated/npcs/manna.inc"
