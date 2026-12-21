#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0183_LocationInteraction_InspectTree.h"

void EventScript_0183_LocationInteraction_InspectTree(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTree);
    CloseTalkWindow();
}
