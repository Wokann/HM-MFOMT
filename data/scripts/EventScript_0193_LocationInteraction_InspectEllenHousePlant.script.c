#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0193_LocationInteraction_InspectEllenHousePlant.h"

void EventScript_0193_LocationInteraction_InspectEllenHousePlant(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectEllenHousePlant);
    CloseTalkWindow();
}
