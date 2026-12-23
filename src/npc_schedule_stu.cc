#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_stu.hh"
#include "game_state.hh"

extern "C" u32 SelectStuSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    if (save.event_state.elli_and_doctor_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if (season == 2 && day == 30
        && save.event_state.pumpkin_festival_stu_treat_visit_state != 2)
        return 5;
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 4;
    if (save.event_state.stu_and_may_schedules_disabled == 1)
        return 0;
    if (weekday == 1 || weekday == 3)
        return 3;
    if (save.clock.weather_today == 0)
        return 1;
    return 2;
}

#include "generated/npcs/stu.inc"
