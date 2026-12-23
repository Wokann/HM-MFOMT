#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_gourmet.hh"
#include "game_state.hh"

extern "C" u32 SelectGourmetSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (season == SEASON_SPRING && day == DAY_22)
        return 1;
    if (spouse == ENTITY_GOURMET && (day == DAY_10 || day == DAY_20 || day == DAY_30))
        return 2;
    return 0;
}

#include "generated/npcs/gourmet.inc"
