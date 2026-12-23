#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_rick.hh"
#include "game_state.hh"

extern "C" u32 SelectRickSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_RICK) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 6;
            return 10;
        }
        if (season == SEASON_SUMMER && day == DAY_06)
            return 8;
        if (save.event_state.rick_spouse_collapse_event_state == 1)
            return 9;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 11;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 12;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 14;
        return 13;
    }
    if (save.npcs.rick.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 3;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 1;
        return 2;
    }
    if (spouse != 0 && spouse != ENTITY_RICK) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        if (save.event_state.rick_and_karen_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 3;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 1;
        return 2;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
        if (season == SEASON_FALL && day == DAY_13)
            return 7;
        return 4;
    }
    if (season == SEASON_SPRING && day == DAY_14) {
        if (save.npcs.GetMarriageCandidate(ENTITY_RICK)->GetLove() >= LOVE_HEART_PURPLE_MIN)
            return 5;
        if (weekday == DAY_OF_WEEK_TUESDAY)
            return 3;
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 1;
        return 2;
    }
    if (save.event_state.rick_and_karen_rival_wedding_routing_state)
        return 0;
    if (weekday == DAY_OF_WEEK_TUESDAY)
        return 3;
    if (save.clock.weather_today == WEATHER_SUNNY)
        return 1;
    return 2;
}

#include "generated/npcs/rick.inc"
