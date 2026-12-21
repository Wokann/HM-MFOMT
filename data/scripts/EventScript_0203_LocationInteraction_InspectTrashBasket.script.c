#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0203_LocationInteraction_InspectTrashBasket.h"

void EventScript_0203_LocationInteraction_InspectTrashBasket(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTrashBasket);
    CloseTalkWindow();
}
