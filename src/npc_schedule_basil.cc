#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_basil.hh"
#include "game_state.hh"

extern "C" u32 SelectBasilSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;
    u32 rival_wedding;

    rival_wedding = save.event_state.mary_and_gray_rival_wedding_routing_state;

    if (rival_wedding != 0)
        return 0;

    GameDayDate date(save.clock.calendar);

    season = date.season;
    day = date.day;
    weekday = date.weekday;

    if (IsNpcScheduleDateListed(season, day) << 0x18)
        return 4;

    if (weekday == 1)
    {
        if (save.clock.weather_today == 0)
            return 2;

        return 3;
    }

    return 1;
}

#include "generated/npcs/basil.inc"
