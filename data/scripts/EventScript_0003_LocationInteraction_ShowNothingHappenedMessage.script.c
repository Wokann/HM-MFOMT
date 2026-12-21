#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0003_LocationInteraction_ShowNothingHappenedMessage.h"

void EventScript_0003_LocationInteraction_ShowNothingHappenedMessage(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_LocationInteraction_ShowNothingHappenedMessage);
    CloseTalkWindow();
}
