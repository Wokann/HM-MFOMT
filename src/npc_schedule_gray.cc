#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_gray.hh"
#include "game_state.hh"

extern "C" u32 SelectGraySchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    u32 count = save.npcs.gray.GetRivalEventCount();
    if (spouse == ENTITY_GRAY) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 11;
            return 14;
        }
        if (save.event_state.gray_spouse_collapse_event_state == 1)
            return 13;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 15;
        return 16;
    }
    if (save.npcs.gray.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 9;
        if (weekday == DAY_OF_WEEK_THURSDAY) {
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 7;
            return 6;
        }
        return 5;
    }
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
        if (spouse != 0 && spouse != ENTITY_DOCTOR)
            return 8;
        if (season == SEASON_FALL && day == DAY_13)
            return 12;
        return 8;
    }
    if (season == SEASON_SPRING && day == DAY_14) {
        if (save.npcs.GetMarriageCandidate(ENTITY_GRAY)->GetLove() >= LOVE_HEART_PURPLE_MIN)
            return 10;
        if (count != 0) {
            if (weekday == DAY_OF_WEEK_MONDAY)
                return 3;
            if (weekday == DAY_OF_WEEK_THURSDAY)
                return 4;
            return 2;
        }
        return 1;
    }
    if (save.event_state.mary_and_gray_rival_wedding_routing_state)
        return 0;
    if (count != 0) {
        if (weekday == DAY_OF_WEEK_MONDAY)
            return 3;
        if (weekday == DAY_OF_WEEK_THURSDAY)
            return 4;
        return 2;
    }
    return 1;
}

#include "generated/npcs/gray.inc"
