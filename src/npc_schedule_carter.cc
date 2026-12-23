#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_carter.hh"
#include "game_state.hh"

extern "C" u32 SelectCarterSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    if ((u32)save.event_state.rick_and_karen_rival_wedding_routing_state != 0
        || (u32)save.event_state.popuri_and_kai_rival_wedding_routing_state != 0
        || (u32)save.event_state.mary_and_gray_rival_wedding_routing_state != 0
        || (u32)save.event_state.elli_and_doctor_rival_wedding_routing_state != 0
        || (u32)save.event_state.ann_and_cliff_rival_wedding_routing_state != 0)
        return 0;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if (season == 2 && day == 3)
        return 9;
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 8;
    if (weekday == 1 || weekday == 3)
        return 1;
    if (save.clock.weather_today == 0)
        return 2;
    return 1;
}

#include "generated/npcs/carter.inc"
