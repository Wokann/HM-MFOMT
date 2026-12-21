#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay(void)
{
    FadeOutBGM();
    PreservePlayerLocationForNextDay();
    SetGameTime(6, 0);
    JumpToScript(EventScript_1048_SystemEvent_AdvanceToNextDay);
}
