#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1039_LocationInteraction_InspectUnbreakableStone.h"

void EventScript_1039_LocationInteraction_InspectUnbreakableStone(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectUnbreakableStone);
    CloseTalkWindow();
}
