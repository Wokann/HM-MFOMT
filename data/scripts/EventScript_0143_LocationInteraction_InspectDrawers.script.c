#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0143_LocationInteraction_InspectDrawers.h"

void EventScript_0143_LocationInteraction_InspectDrawers(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectDrawers);
    CloseTalkWindow();
}
