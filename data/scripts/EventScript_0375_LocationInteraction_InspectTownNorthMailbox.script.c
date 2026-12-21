#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0375_LocationInteraction_InspectTownNorthMailbox.h"

void EventScript_0375_LocationInteraction_InspectTownNorthMailbox(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTownNorthMailbox);
    CloseTalkWindow();
}
