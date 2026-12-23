#include "constants/entities.h"
#include "constants/maps.h"
#include "npc_schedule_doug.hh"
#include "game_state.hh"
#include "npc_collection.hh"

extern "C" u32 SelectDougSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    if (save.event_state.ann_and_cliff_rival_wedding_routing_state)
        return 0;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    if (IsNpcScheduleDateListed(season, day))
        return 2;
    u32 spouse = save.npcs.GetSpouseCharacterId();
    if (season == 2 && day == 5 && spouse != 25)
        return 3;
    return 1;
}

#include "generated/npcs/doug.inc"
