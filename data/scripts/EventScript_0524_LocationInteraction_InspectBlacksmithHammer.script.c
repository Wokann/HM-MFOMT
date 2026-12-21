#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0524_LocationInteraction_InspectBlacksmithHammer.h"

void EventScript_0524_LocationInteraction_InspectBlacksmithHammer(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithHammer);
    CloseTalkWindow();
}
