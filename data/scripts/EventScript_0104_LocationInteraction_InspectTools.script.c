#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0104_LocationInteraction_InspectTools.h"

void EventScript_0104_LocationInteraction_InspectTools(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTools);
    CloseTalkWindow();
}
