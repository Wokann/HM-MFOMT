#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0212_LocationInteraction_InspectSupermarketWestShelf.h"

void EventScript_0212_LocationInteraction_InspectSupermarketWestShelf(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectSupermarketWestShelf);
    CloseTalkWindow();
}
