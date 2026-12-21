#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0252_LocationInteraction_InspectDesk.h"

void EventScript_0252_LocationInteraction_InspectDesk(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectDesk);
    CloseTalkWindow();
}
