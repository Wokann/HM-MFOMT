#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/weather.h"
#include "npc_schedule_carter.hh"
#include "game_state.hh"

extern "C" u32 SelectCarterSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.rick_karen_rival_wedding_pending != 0
        || save.event_state.popuri_kai_rival_wedding_pending != 0
        || save.event_state.mary_gray_rival_wedding_pending != 0
        || save.event_state.elli_doctor_rival_wedding_pending != 0
        || save.event_state.ann_cliff_rival_wedding_pending != 0)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (season == 2 && day == 3)
        return 9;
    if (IsNpcScheduleDateListed(season, day))
        return 8;
    if (weekday == 1 || weekday == 3)
        return 1;
    if (save.clock.weather_today == WEATHER_SUNNY)
        return 2;
    return 1;
}

#include "generated/npcs/carter.inc"
