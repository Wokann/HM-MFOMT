#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0500_LocationInteraction_InspectHotSpringEggSign.h"

void EventScript_0500_LocationInteraction_InspectHotSpringEggSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectHotSpringEggSign);
    CloseTalkWindow();
}
