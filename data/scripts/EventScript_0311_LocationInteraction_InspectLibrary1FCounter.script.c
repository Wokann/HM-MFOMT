#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0311_LocationInteraction_InspectLibrary1FCounter.h"

void EventScript_0311_LocationInteraction_InspectLibrary1FCounter(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectLibrary1FCounter);
    CloseTalkWindow();
}
