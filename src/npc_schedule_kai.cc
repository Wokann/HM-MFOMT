#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_kai.hh"
#include "game_state.hh"

extern "C" u32 SelectKaiSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_KAI) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 5;
            return 7;
        }
        if (save.event_state.kai_spouse_collapse_event_state == 1)
            return 6;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 8;
        if (weekday == DAY_OF_WEEK_SUNDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 10;
            return 9;
        }
        return 11;
    }
    if (season == SEASON_SUMMER) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        if (!save.event_state.popuri_and_kai_rival_wedding_routing_state) {
            if (weekday == DAY_OF_WEEK_SUNDAY) {
                if (save.clock.weather_today == WEATHER_SUNNY)
                    return 2;
                return 3;
            }
            return 1;
        }
    }
    return 0;
}

#include "generated/npcs/kai.inc"
