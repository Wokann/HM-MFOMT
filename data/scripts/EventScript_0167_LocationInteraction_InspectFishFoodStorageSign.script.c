#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0167_LocationInteraction_InspectFishFoodStorageSign.h"

void EventScript_0167_LocationInteraction_InspectFishFoodStorageSign(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectFishFoodStorageSign);
    CloseTalkWindow();
}
