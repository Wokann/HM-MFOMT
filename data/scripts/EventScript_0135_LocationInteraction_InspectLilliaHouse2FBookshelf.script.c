#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0135_LocationInteraction_InspectLilliaHouse2FBookshelf.h"

void EventScript_0135_LocationInteraction_InspectLilliaHouse2FBookshelf(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectLilliaHouse2FBookshelf);
    CloseTalkWindow();
}
