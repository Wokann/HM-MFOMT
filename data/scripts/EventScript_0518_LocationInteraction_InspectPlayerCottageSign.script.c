#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0518_LocationInteraction_InspectPlayerCottageSign.h"

void EventScript_0518_LocationInteraction_InspectPlayerCottageSign(void)
{
    OpenTalkWindow();
    if (VarGet(VAR_COTTAGE_TOWN_OWNED) == TRUE)
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectPlayerCottageSign_CottageSign);
    }
    else
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectPlayerCottageSign_EmptyLotSign);
    }
    CloseTalkWindow();
}
