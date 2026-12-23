#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_lillia.hh"
#include "game_state.hh"

extern "C" u32 SelectLilliaSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.rick_and_karen_rival_wedding_routing_state
        || save.event_state.popuri_and_kai_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 3;
    if (weekday == 0)
        return 2;
    return 1;
}

#include "generated/npcs/lillia.inc"
