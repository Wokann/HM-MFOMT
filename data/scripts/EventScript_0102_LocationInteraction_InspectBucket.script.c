#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0102_LocationInteraction_InspectBucket.h"

void EventScript_0102_LocationInteraction_InspectBucket(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBucket);
    CloseTalkWindow();
}
