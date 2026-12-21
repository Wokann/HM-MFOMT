#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0506_LocationInteraction_InspectChurchNorthSideOfMineralTown.h"

void EventScript_0506_LocationInteraction_InspectChurchNorthSideOfMineralTown(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectChurchNorthSideOfMineralTown);
    CloseTalkWindow();
}
