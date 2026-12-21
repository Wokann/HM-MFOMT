#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0153_LocationInteraction_InspectZackHouseBarrel.h"

void EventScript_0153_LocationInteraction_InspectZackHouseBarrel(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectZackHouseBarrel);
    CloseTalkWindow();
}
