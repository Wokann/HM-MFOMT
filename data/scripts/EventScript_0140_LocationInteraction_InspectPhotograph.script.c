#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0140_LocationInteraction_InspectPhotograph.h"

void EventScript_0140_LocationInteraction_InspectPhotograph(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectPhotograph);
    CloseTalkWindow();
}
