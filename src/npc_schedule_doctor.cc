#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_doctor.hh"
#include "game_state.hh"

extern "C" u32 SelectDoctorSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (spouse == ENTITY_DOCTOR) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 2;
            return 5;
        }
        if (save.event_state.doctor_spouse_collapse_event_state == 1)
            return 4;
        if (save.clock.weather_today == WEATHER_TYPHOON || save.clock.weather_today == WEATHER_SNOWSTORM)
            return 7;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 9;
            return 8;
        }
        return 10;
    }

    if (save.npcs.doctor.GetRivalEventCount() > 4) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 6;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 12;
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 11;
        } else {
            return 13;
        }
    } else if (spouse != 0 && spouse != ENTITY_DOCTOR) {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 6;
        if (save.event_state.elli_and_doctor_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 12;
            return 11;
        }
        return 13;
    } else {
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day))) {
            if (season == SEASON_FALL && day == DAY_13)
                return 3;
            return 6;
        }
        if (season == SEASON_SPRING && day == DAY_14) {
            if (save.npcs.GetMarriageCandidate(ENTITY_DOCTOR)->GetLove() >= LOVE_HEART_PURPLE_MIN)
                return 1;
            if (weekday == DAY_OF_WEEK_WEDNESDAY)
                return 12;
            return 13;
        }
        if (save.event_state.elli_and_doctor_rival_wedding_routing_state)
            return 0;
        if (weekday == DAY_OF_WEEK_WEDNESDAY) {
            if (save.clock.weather_today == WEATHER_SUNNY)
                return 12;
            if (save.clock.weather_today == WEATHER_RAIN || save.clock.weather_today == WEATHER_SNOW)
                return 11;
        } else {
            return 13;
        }
    }

    // The original stormy Wednesday paths fall through without a return.
    // With -O2, agbcp leaves the zero from IsNpcScheduleDateListed in r0.
}

#include "generated/npcs/doctor.inc"
