#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0139_LocationInteraction_InspectMountainPainting.h"

void EventScript_0139_LocationInteraction_InspectMountainPainting(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainPainting);
    CloseTalkWindow();
}
