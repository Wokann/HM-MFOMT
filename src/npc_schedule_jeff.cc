#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_jeff.hh"
#include "game_state.hh"

extern "C" u32 SelectJeffSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.rick_and_karen_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 4;
    if (weekday == 2)
        return 2;
    if (weekday == 0)
        return 3;
    return 1;
}

#include "generated/npcs/jeff.inc"
