#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0509_LocationInteraction_InspectClinicBusinessHoursSign.h"

void EventScript_0509_LocationInteraction_InspectClinicBusinessHoursSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectClinicBusinessHoursSign);
    CloseTalkWindow();
}
