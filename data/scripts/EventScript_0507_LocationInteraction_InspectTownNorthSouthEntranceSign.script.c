#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0507_LocationInteraction_InspectTownNorthSouthEntranceSign.h"

void EventScript_0507_LocationInteraction_InspectTownNorthSouthEntranceSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTownNorthSouthEntranceSign);
    CloseTalkWindow();
}
