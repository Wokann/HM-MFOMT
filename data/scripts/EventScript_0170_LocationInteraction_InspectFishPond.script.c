#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0170_LocationInteraction_InspectFishPond.h"

void EventScript_0170_LocationInteraction_InspectFishPond(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectFishPond);
    CloseTalkWindow();
}
