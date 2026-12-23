#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_may.hh"
#include "game_state.hh"

extern "C" u32 SelectMaySchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 5;
    if (season == 2 && day == 30
        && save.event_state.pumpkin_festival_may_treat_visit_event_state != 2)
        return 6;
    if (save.event_state.stu_and_may_schedules_disabled == 1)
        return 0;
    if (save.clock.weather_today == WEATHER_SUNNY) {
        if (weekday == 1)
            return 1;
        if (weekday == 3)
            return 2;
        return 3;
    }
    return 4;
}

#include "generated/npcs/may.inc"
