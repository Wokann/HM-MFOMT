#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0173_LocationInteraction_InspectWaterMill.h"

void EventScript_0173_LocationInteraction_InspectWaterMill(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectWaterMill);
    CloseTalkWindow();
}
