#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0429_LocationInteraction_InspectWineRack.h"

void EventScript_0429_LocationInteraction_InspectWineRack(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectWineRack);
    CloseTalkWindow();
}
