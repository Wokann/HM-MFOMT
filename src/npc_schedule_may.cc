#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_may.hh"
#include "game_state.hh"

extern "C" u32 SelectMaySchedule(GameStateSaveImage const * context)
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
    if (season == 2 && day == 30
        && save.event_state.pumpkin_festival_may_treat_visit_state != 2)
        return 6;
    if (save.event_state.stu_and_may_schedules_disabled == 1)
        return 0;
    if (save.clock.weather_today == 0)
    {
        if (weekday == 1)
            return 1;
        if (weekday == 3)
            return 2;
        return 3;
    }
    return 4;
}

#include "generated/npcs/may.inc"
