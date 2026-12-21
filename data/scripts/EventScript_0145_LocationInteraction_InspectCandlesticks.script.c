#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0145_LocationInteraction_InspectCandlesticks.h"

void EventScript_0145_LocationInteraction_InspectCandlesticks(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectCandlesticks);
    CloseTalkWindow();
}
