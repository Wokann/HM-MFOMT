#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0517_LocationInteraction_InspectBlacksmithBusinessHoursSign.h"

void EventScript_0517_LocationInteraction_InspectBlacksmithBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBlacksmithBusinessHoursSign);
    CloseTalkWindow();
}
