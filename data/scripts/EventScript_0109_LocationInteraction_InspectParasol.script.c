#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0109_LocationInteraction_InspectParasol.h"

void EventScript_0109_LocationInteraction_InspectParasol(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectParasol);
    CloseTalkWindow();
}
