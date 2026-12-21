#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0443_LocationInteraction_InspectMenu.h"

void EventScript_0443_LocationInteraction_InspectMenu(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectMenu);
    CloseTalkWindow();
}
