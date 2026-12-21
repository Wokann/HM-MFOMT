#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0378_LocationInteraction_InspectGrave.h"

void EventScript_0378_LocationInteraction_InspectGrave(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectGrave);
    CloseTalkWindow();
}
