#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0342_LocationInteraction_InspectMayorHouseClock.h"

void EventScript_0342_LocationInteraction_InspectMayorHouseClock(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectMayorHouseClock);
    CloseTalkWindow();
}
