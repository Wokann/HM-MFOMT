#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0508_LocationInteraction_InspectTownNorthCentralDistrictSign.h"

void EventScript_0508_LocationInteraction_InspectTownNorthCentralDistrictSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectTownNorthCentralDistrictSign);
    CloseTalkWindow();
}
