#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0417_LocationInteraction_InspectSquaresStreetLamp.h"

void EventScript_0417_LocationInteraction_InspectSquaresStreetLamp(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectSquaresStreetLamp);
    CloseTalkWindow();
}
