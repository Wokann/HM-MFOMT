#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0374_LocationInteraction_InspectGrapeVine.h"

void EventScript_0374_LocationInteraction_InspectGrapeVine(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectGrapeVine);
    CloseTalkWindow();
}
