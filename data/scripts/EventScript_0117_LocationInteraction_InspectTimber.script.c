#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0117_LocationInteraction_InspectTimber.h"

void EventScript_0117_LocationInteraction_InspectTimber(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTimber);
    CloseTalkWindow();
}
