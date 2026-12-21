#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0504_LocationInteraction_InspectChurch.h"

void EventScript_0504_LocationInteraction_InspectChurch(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectChurch);
    CloseTalkWindow();
}
