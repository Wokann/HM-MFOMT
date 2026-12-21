#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0510_LocationInteraction_InspectInnBusinessHoursSign.h"

void EventScript_0510_LocationInteraction_InspectInnBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectInnBusinessHoursSign);
    CloseTalkWindow();
}
