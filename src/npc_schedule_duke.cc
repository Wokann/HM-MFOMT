#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_duke.hh"
#include "game_state.hh"

extern "C" u32 SelectDukeSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 5;
    if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
        return 0;
    if (save.event_state.told_cliff_about_grape_harvest_job == 1
        && save.event_state.cliff_permanent_winery_job_event_state == 2) {
        if (weekday == 6)
            return 4;
        return 3;
    }
    if (weekday == 6)
        return 2;
    return 1;
}

#include "generated/npcs/duke.inc"
