#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_barley.hh"
#include "game_state.hh"

extern "C" u32 SelectBarleySchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    u8 season;
    u8 day;
    u8 weekday;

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

#include "generated/npcs/barley.inc"
