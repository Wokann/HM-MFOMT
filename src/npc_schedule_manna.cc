#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_manna.hh"
#include "game_state.hh"

extern "C" u32 SelectMannaSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 5;
    if (save.event_state.ann_cliff_rival_wedding_pending)
        return 0;
    if (save.clock.weather_today == WEATHER_SUNNY) {
        if (weekday == 6) {
            if (save.event_state.grape_harvest_job_told_cliff == 1
                && save.event_state.cliff_permanent_winery_job_event_state == 2)
                return 4;
            return 3;
        }
        return 1;
    }
    return 2;
}

#include "generated/npcs/manna.inc"
