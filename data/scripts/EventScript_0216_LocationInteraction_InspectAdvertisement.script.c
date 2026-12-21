#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0216_LocationInteraction_InspectAdvertisement.h"

void EventScript_0216_LocationInteraction_InspectAdvertisement(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectAdvertisement);
    CloseTalkWindow();
}
