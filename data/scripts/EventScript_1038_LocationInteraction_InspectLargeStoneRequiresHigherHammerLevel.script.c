#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1038_LocationInteraction_InspectLargeStoneRequiresHigherHammerLevel.h"

void EventScript_1038_LocationInteraction_InspectLargeStoneRequiresHigherHammerLevel(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectLargeStoneRequiresHigherHammerLevel);
    CloseTalkWindow();
}
