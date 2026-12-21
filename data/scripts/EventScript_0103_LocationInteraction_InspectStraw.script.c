#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0103_LocationInteraction_InspectStraw.h"

void EventScript_0103_LocationInteraction_InspectStraw(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectStraw);
    CloseTalkWindow();
}
