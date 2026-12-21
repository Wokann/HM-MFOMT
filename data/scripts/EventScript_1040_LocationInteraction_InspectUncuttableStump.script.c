#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1040_LocationInteraction_InspectUncuttableStump.h"

void EventScript_1040_LocationInteraction_InspectUncuttableStump(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectUncuttableStump);
    CloseTalkWindow();
}
