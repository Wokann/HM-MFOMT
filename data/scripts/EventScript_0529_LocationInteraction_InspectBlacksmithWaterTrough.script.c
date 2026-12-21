#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0529_LocationInteraction_InspectBlacksmithWaterTrough.h"

void EventScript_0529_LocationInteraction_InspectBlacksmithWaterTrough(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithWaterTrough);
    CloseTalkWindow();
}
