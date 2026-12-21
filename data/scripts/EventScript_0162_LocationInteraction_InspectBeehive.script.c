#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0162_LocationInteraction_InspectBeehive.h"

void EventScript_0162_LocationInteraction_InspectBeehive(void)
{
    if (!IsPlayerRidingHorse() && IsPlayerHoldingNothing() && VarGet(VAR_BEEHIVE_HONEY_AVAILABLE))
    {
        VarSet(VAR_BEEHIVE_HONEY_AVAILABLE, FALSE);
        SetPlayerHeldFood(ITEM_FOOD_HONEY);
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectBeehive);
        CloseTalkWindow();
    }
}
