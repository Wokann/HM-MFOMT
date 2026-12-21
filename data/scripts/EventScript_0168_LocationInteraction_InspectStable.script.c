#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0168_LocationInteraction_InspectStable.h"

void EventScript_0168_LocationInteraction_InspectStable(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectStable);
    CloseTalkWindow();
}
