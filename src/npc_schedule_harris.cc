#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_harris.hh"
#include "game_state.hh"

extern "C" u32 SelectHarrisSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.elli_and_doctor_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    if ((u8)IsNpcScheduleDateListed(date.season, date.day))
        return 2;
    return 1;
}

#include "generated/npcs/harris.inc"
