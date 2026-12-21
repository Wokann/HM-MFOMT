#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0502_LocationInteraction_InspectKaiRestaurantBusinessHoursSign.h"

void EventScript_0502_LocationInteraction_InspectKaiRestaurantBusinessHoursSign(void)
{
    OpenTalkWindow();
    if (VarGet(VAR_KAI_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectKaiRestaurantBusinessHoursSign_KaisSeasideLodgeOpenSummerOnly);
    }
    else
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectKaiRestaurantBusinessHoursSign_KaisSeasideLodgeClosedSundaysHours);
    }
    CloseTalkWindow();
}
