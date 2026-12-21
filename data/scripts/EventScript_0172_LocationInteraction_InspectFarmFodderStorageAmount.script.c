#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0172_LocationInteraction_InspectFarmFodderStorageAmount.h"

void EventScript_0172_LocationInteraction_InspectFarmFodderStorageAmount(void)
{
    OpenTalkWindow();
    SetTextVariableToFixedWidthNumber(TEXT_VARIABLE_1, VarGet(VAR_BARN_STORED_FODDER), 3);
    ShowInstantTalkMessage(gText_LocationInteraction_InspectFarmFodderStorageAmount);
    CloseTalkWindow();
}
