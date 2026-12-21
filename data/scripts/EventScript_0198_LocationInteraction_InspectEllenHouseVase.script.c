#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0198_LocationInteraction_InspectEllenHouseVase.h"

void EventScript_0198_LocationInteraction_InspectEllenHouseVase(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectEllenHouseVase);
    CloseTalkWindow();
}
