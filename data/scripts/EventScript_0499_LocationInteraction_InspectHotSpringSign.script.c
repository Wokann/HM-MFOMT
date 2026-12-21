#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0499_LocationInteraction_InspectHotSpringSign.h"

void EventScript_0499_LocationInteraction_InspectHotSpringSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectHotSpringSign);
    CloseTalkWindow();
}
