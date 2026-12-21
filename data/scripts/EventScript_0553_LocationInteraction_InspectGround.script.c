#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0553_LocationInteraction_InspectGround.h"

void EventScript_0553_LocationInteraction_InspectGround(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectGround);
    CloseTalkWindow();
}
