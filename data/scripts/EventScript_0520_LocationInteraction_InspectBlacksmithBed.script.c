#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0520_LocationInteraction_InspectBlacksmithBed.h"

void EventScript_0520_LocationInteraction_InspectBlacksmithBed(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithBed);
    CloseTalkWindow();
}
