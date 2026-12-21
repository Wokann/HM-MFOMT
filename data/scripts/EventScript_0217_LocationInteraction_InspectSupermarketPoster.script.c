#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0217_LocationInteraction_InspectSupermarketPoster.h"

void EventScript_0217_LocationInteraction_InspectSupermarketPoster(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectSupermarketPoster);
    CloseTalkWindow();
}
