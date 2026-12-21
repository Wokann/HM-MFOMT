#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0514_LocationInteraction_InspectNorthSideOfMineralTownSouth.h"

void EventScript_0514_LocationInteraction_InspectNorthSideOfMineralTownSouth(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectNorthSideOfMineralTownSouth);
    CloseTalkWindow();
}
