#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0523_LocationInteraction_InspectBlacksmithSmeltingFurnace.h"

void EventScript_0523_LocationInteraction_InspectBlacksmithSmeltingFurnace(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithSmeltingFurnace);
    CloseTalkWindow();
}
