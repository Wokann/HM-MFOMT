#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_stu.hh"
#include "game_state.hh"

extern "C" u32 SelectStuSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.elli_doctor_rival_wedding_pending)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (season == 2 && day == 30
        && save.event_state.pumpkin_festival_stu_treat_visit_event_state != 2)
        return 5;
    if (IsNpcScheduleDateListed(season, day))
        return 4;
    if (save.event_state.stu_and_may_schedules_disabled == 1)
        return 0;
    if (weekday == 1 || weekday == 3)
        return 3;
    if (save.clock.weather_today == WEATHER_SUNNY)
        return 1;
    return 2;
}

#include "generated/npcs/stu.inc"
