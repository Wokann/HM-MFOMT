#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0154_LocationInteraction_InspectBasket.h"

void EventScript_0154_LocationInteraction_InspectBasket(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBasket);
    CloseTalkWindow();
}
