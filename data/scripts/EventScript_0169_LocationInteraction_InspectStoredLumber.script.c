#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0169_LocationInteraction_InspectStoredLumber.h"

void EventScript_0169_LocationInteraction_InspectStoredLumber(void)
{
    OpenTalkWindow();
    SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_1, VarGet(VAR_FARM_STORED_LUMBER), 3);
    ShowInstantTalkMessage(gText_LocationInteraction_InspectStoredLumber_StockAmount);
    CloseTalkWindow();
}
