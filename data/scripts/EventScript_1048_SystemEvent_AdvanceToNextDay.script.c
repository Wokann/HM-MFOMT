#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1048_SystemEvent_AdvanceToNextDay(void)
{
    JumpToScript(EventScript_1050_SystemEvent_ResetDailyWorldState);
}
