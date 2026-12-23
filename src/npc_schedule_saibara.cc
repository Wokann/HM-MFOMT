#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_saibara.hh"
#include "game_state.hh"
#include "saibara.hh"
#include "game_state_types.hh"
extern "C" u32 SelectSaibaraSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    Saibara const * saibara;
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    season = date.season;
    day = date.day;
    weekday = date.weekday;
    if ((u8)IsNpcScheduleDateListed(season, day))
        return 4;
    saibara = &save.npcs.saibara;
    if (saibara->GetOrder() != 0 && !saibara->IsOrderComplete())
        return 5;
    if (weekday == 4)
    {
        if (save.clock.weather_today == 0)
            return 2;
        else
            return 3;
    }
    return 1;
}

#include "generated/npcs/saibara.inc"
