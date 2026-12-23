#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_won.hh"
#include "game_state.hh"

extern "C" u32 SelectWonSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_WON) {
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 2;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 3;
            return 4;
        }
        return 5;
    }
    return 1;
}

#include "generated/npcs/won.inc"
