#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0138_LocationInteraction_InspectLilliaHouse2FLamp.h"

void EventScript_0138_LocationInteraction_InspectLilliaHouse2FLamp(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectLilliaHouse2FLamp);
    CloseTalkWindow();
}
