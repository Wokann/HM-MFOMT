#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0527_LocationInteraction_InspectBlacksmithTable.h"

void EventScript_0527_LocationInteraction_InspectBlacksmithTable(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithTable);
    CloseTalkWindow();
}
