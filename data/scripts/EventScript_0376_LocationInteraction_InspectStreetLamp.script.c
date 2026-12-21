#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0376_LocationInteraction_InspectStreetLamp.h"

void EventScript_0376_LocationInteraction_InspectStreetLamp(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectStreetLamp);
    CloseTalkWindow();
}
