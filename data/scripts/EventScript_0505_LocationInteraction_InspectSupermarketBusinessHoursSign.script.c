#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0505_LocationInteraction_InspectSupermarketBusinessHoursSign.h"

void EventScript_0505_LocationInteraction_InspectSupermarketBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectSupermarketBusinessHoursSign);
    CloseTalkWindow();
}
