#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0111_LocationInteraction_InspectBeachBoat.h"

void EventScript_0111_LocationInteraction_InspectBeachBoat(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBeachBoat);
    CloseTalkWindow();
}
