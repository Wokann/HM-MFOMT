#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_thomas.hh"
#include "game_state.hh"

extern "C" u32 SelectThomasSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (season == SEASON_WINTER && day == DAY_02
        && save.event_state.thomas_random_item_request_event_state == EVENT_LIFECYCLE_COMPLETED
        && save.event_state.thomas_random_item_request_choice == THOMAS_RANDOM_ITEM_REQUEST_ACCEPTED) {
        if (save.event_state.thomas_random_item_request_delivery_state != THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_COMPLETED)
            return 7;
        return 0;
    }
    if (IsNpcScheduleDateListed(season, day))
        return 6;
    if (weekday == DAY_OF_WEEK_SATURDAY) {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 2;
        return 3;
    }
    if (weekday == DAY_OF_WEEK_SUNDAY) {
        if (save.clock.weather_today == WEATHER_SUNNY)
            return 4;
        return 5;
    }
    return 1;
}

#include "generated/npcs/thomas.inc"
