#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1041_SystemEvent_BasketFull.h"

void EventScript_1041_SystemEvent_BasketFull(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_SystemEvent_BasketFull);
    CloseTalkWindow();
}
