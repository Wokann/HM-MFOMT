#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_van.hh"
#include "game_state.hh"

extern "C" u32 IsVanWednesdayScheduleActive(GameStateSaveImage const * context)
{
    GameStateSaveImage const & state = *context;
    GameDayDate date(state.clock.calendar);
    u8 const weekday = date.weekday;
    u32 const introduction = state.event_state.van_introduction_event_state;
    if (introduction == 2 && weekday == DAY_OF_WEEK_WEDNESDAY)
        return 1;
    return 0;
}

#include "generated/npcs/van.inc"
