#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0375_LocationInteraction_InspectMailbox.h"

void EventScript_0375_LocationInteraction_InspectMailbox(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectMailbox);
    CloseTalkWindow();
}
