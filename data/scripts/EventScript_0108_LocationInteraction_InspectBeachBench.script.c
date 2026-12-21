#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0108_LocationInteraction_InspectBeachBench.h"

void EventScript_0108_LocationInteraction_InspectBeachBench(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBeachBench);
    CloseTalkWindow();
}
