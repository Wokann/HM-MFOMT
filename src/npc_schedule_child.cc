#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_child.hh"
#include "game_state.hh"

extern "C" u32 SelectChildSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    Child const * child = save.npcs.GetChild();
    if (child != nullptr) {
        if (child->GetAgeDays() <= 59)
            return 1;
        if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
            return 3;
        return 2;
    }
    return 0;
}

#include "generated/npcs/child.inc"
