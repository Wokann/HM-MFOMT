#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0547_LocationInteraction_InspectMirror.h"

void EventScript_0547_LocationInteraction_InspectMirror(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_LocationInteraction_InspectMirror);
    CloseTalkWindow();
}
