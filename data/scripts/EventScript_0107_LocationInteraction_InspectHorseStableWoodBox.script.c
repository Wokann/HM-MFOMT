#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0107_LocationInteraction_InspectHorseStableWoodBox.h"

void EventScript_0107_LocationInteraction_InspectHorseStableWoodBox(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectHorseStableWoodBox);
    CloseTalkWindow();
}
