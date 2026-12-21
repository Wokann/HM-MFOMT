#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0010_FarmEvent_Livestock_StatusNoWorriesMessage.h"

void EventScript_0010_FarmEvent_Livestock_StatusNoWorriesMessage(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_FarmEvent_Livestock_StatusNoWorriesMessage);
    CloseTalkWindow();
}
