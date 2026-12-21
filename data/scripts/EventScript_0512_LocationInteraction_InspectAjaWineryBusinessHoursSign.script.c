#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0512_LocationInteraction_InspectAjaWineryBusinessHoursSign.h"

void EventScript_0512_LocationInteraction_InspectAjaWineryBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectAjaWineryBusinessHoursSign);
    CloseTalkWindow();
}
