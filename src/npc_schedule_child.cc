#include "constants/entities.h"
#include "constants/family.h"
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
        if (child->GetAgeDays() < CHILD_AGE_DAYS_PRE_WALKING_STAGE_START)
            return 1;
        if (IsNpcScheduleDateListed(season, day))
            return 3;
        return 2;
    }
    return 0;
}

#include "generated/npcs/child.inc"
