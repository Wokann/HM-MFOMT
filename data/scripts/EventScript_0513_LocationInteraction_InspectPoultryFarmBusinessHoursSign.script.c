#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0513_LocationInteraction_InspectPoultryFarmBusinessHoursSign.h"

void EventScript_0513_LocationInteraction_InspectPoultryFarmBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectPoultryFarmBusinessHoursSign);
    CloseTalkWindow();
}
