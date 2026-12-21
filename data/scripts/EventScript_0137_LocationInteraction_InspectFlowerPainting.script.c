#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0137_LocationInteraction_InspectFlowerPainting.h"

void EventScript_0137_LocationInteraction_InspectFlowerPainting(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectFlowerPainting);
    CloseTalkWindow();
}
