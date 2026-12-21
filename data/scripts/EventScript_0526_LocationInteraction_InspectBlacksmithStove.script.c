#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0526_LocationInteraction_InspectBlacksmithStove.h"

void EventScript_0526_LocationInteraction_InspectBlacksmithStove(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithStove);
    CloseTalkWindow();
}
