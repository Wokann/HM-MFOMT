#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_saibara.hh"
#include "game_state.hh"
#include "saibara.hh"
#include "game_state_types.hh"

extern "C" u32 SelectSaibaraSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.mary_gray_rival_wedding_pending)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (IsNpcScheduleDateListed(season, day))
        return 4;
    Saibara const * saibara = &save.npcs.saibara;
    if (saibara->GetOrder() != 0 && !saibara->IsOrderComplete())
        return 5;
    if (weekday == 4) {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 2;
        return 3;
    }
    return 1;
}

#include "generated/npcs/saibara.inc"
