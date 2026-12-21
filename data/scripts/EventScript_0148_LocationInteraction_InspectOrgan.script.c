#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0148_LocationInteraction_InspectOrgan.h"

void EventScript_0148_LocationInteraction_InspectOrgan(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectOrgan);
    CloseTalkWindow();
}
