#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0171_LocationInteraction_InspectShipmentBox.h"

void EventScript_0171_LocationInteraction_InspectShipmentBox(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectShipmentBox);
    CloseTalkWindow();
}
