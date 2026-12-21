#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0270_LocationInteraction_InspectBigKitchen.h"

void EventScript_0270_LocationInteraction_InspectBigKitchen(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectBigKitchen);
    CloseTalkWindow();
}
