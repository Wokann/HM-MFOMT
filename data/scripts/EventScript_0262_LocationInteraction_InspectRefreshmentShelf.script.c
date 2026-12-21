#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0262_LocationInteraction_InspectRefreshmentShelf.h"

void EventScript_0262_LocationInteraction_InspectRefreshmentShelf(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectRefreshmentShelf);
    CloseTalkWindow();
}
