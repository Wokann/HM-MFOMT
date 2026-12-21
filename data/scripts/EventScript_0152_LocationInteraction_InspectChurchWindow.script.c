#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0152_LocationInteraction_InspectChurchWindow.h"

void EventScript_0152_LocationInteraction_InspectChurchWindow(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectChurchWindow);
    CloseTalkWindow();
}
