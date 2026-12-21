#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0511_LocationInteraction_InspectTownNorthLibraryHoursSign.h"

void EventScript_0511_LocationInteraction_InspectTownNorthLibraryHoursSign(void)
{
    OpenTalkWindow();
    if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectTownNorthLibraryHoursSign_InspectTownNorthLibraryHoursAfterMaryMarriage);
    }
    else
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectTownNorthLibraryHoursSign_InspectTownNorthLibraryHoursBeforeMaryMarriage);
    }
    CloseTalkWindow();
}
