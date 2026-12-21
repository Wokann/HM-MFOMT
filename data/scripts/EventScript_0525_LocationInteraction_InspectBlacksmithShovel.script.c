#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0525_LocationInteraction_InspectBlacksmithShovel.h"

void EventScript_0525_LocationInteraction_InspectBlacksmithShovel(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithShovel);
    CloseTalkWindow();
}
