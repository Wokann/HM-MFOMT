#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0519_LocationInteraction_InspectYodelRanchBusinessHoursSign.h"

void EventScript_0519_LocationInteraction_InspectYodelRanchBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectYodelRanchBusinessHoursSign);
    CloseTalkWindow();
}
