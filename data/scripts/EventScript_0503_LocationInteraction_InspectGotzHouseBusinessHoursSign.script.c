#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0503_LocationInteraction_InspectGotzHouseBusinessHoursSign.h"

void EventScript_0503_LocationInteraction_InspectGotzHouseBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectGotzHouseBusinessHoursSign);
    CloseTalkWindow();
}
