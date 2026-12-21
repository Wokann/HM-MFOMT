#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0427_LocationInteraction_InspectLargeBarrel.h"

void EventScript_0427_LocationInteraction_InspectLargeBarrel(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectLargeBarrel);
    CloseTalkWindow();
}
