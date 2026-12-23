#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_cliff.hh"
#include "game_state.hh"

extern "C" u32 SelectCliffSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 year = date.year;
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_CLIFF) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 7;
            return 10;
        }
        if (save.event_state.cliff_spouse_collapse_event_state == 1)
            return 9;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 5;
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 11;
        return 12;
    }
    if (save.npcs.cliff.GetRivalEventCount() > 4) {
        if (save.event_state.told_cliff_about_grape_harvest_job) {
            if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
                return 4;
            if (weekday == DAY_OF_WEEK_SATURDAY)
                return 3;
            return 2;
        }
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 4;
        return 1;
    }
    if (year > 1 || (year == 1 && season == SEASON_WINTER && day > DAY_28)
        || save.event_state.cliff_leaves_mineral_town_event_state == 1) {
        if (!save.event_state.told_cliff_about_grape_harvest_job)
            return 0;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if ((spouse == 0 || spouse == ENTITY_CLIFF) && season == SEASON_FALL && day == DAY_13)
                return 8;
            return 4;
        }
        if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
            return 0;
        if (season == SEASON_SPRING && day == DAY_14) {
            if (save.npcs.GetMarriageCandidate(ENTITY_CLIFF)->GetLove() >= LOVE_HEART_PURPLE_MIN)
                return 6;
            if (weekday == DAY_OF_WEEK_SATURDAY)
                return 3;
            return 2;
        }
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 3;
        return 2;
    }
    if (save.event_state.cliff_collapse_followup_event_state == 1)
        return 13;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
        if ((spouse == 0 || spouse == ENTITY_CLIFF) && season == SEASON_FALL && day == DAY_13)
            return 8;
        return 4;
    }
    if (save.event_state.told_cliff_about_grape_harvest_job) {
        if (season == SEASON_SPRING && day == DAY_14) {
            if (save.npcs.GetMarriageCandidate(ENTITY_CLIFF)->GetLove() >= LOVE_HEART_PURPLE_MIN)
                return 6;
            if (weekday == DAY_OF_WEEK_SATURDAY)
                return 3;
            return 2;
        }
        if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_SATURDAY)
            return 3;
        return 2;
    }
    if (season == SEASON_SPRING && day == DAY_14) {
        if (save.npcs.GetMarriageCandidate(ENTITY_CLIFF)->GetLove() >= LOVE_HEART_PURPLE_MIN)
            return 6;
    }
    return 1;
}

#include "generated/npcs/cliff.inc"
