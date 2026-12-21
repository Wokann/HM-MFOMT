#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0230_LocationInteraction_InspectChickenFeedStockpile.h"

void EventScript_0230_LocationInteraction_InspectChickenFeedStockpile(void)
{
    OpenTalkWindow();
    SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_1, VarGet(VAR_COOP_STORED_CHICKEN_FEED), 3);
    ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenFeedStockpile_StockAmount);
    CloseTalkWindow();
}
