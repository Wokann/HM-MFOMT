#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0206_LocationInteraction_InspectKappaPainting.h"

void EventScript_0206_LocationInteraction_InspectKappaPainting(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectKappaPainting);
    CloseTalkWindow();
}
