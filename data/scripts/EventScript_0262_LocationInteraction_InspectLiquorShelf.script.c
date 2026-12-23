#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0262_LocationInteraction_InspectLiquorShelf.h"

void EventScript_0262_LocationInteraction_InspectLiquorShelf(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectLiquorShelf);
    CloseTalkWindow();
}
