#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0002_FarmEvent_Livestock_SicknessRecoveryNotice.h"

void EventScript_0002_FarmEvent_Livestock_SicknessRecoveryNotice(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_FarmEvent_Livestock_SicknessRecoveryNotice);
    CloseTalkWindow();
}
