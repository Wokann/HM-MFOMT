#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_elli.hh"
#include "game_state.hh"

extern "C" u32 SelectElliSchedule(GameStateSaveImage const * save)
{
    GameDayDate date(save->clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 3;
    if (save->event_state.elli_and_doctor_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_WEDNESDAY)
        return 2;
    return 1;
}

#include "generated/npcs/elli.inc"
