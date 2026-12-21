#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0271_LocationInteraction_InspectInnBackRoomCookingUtensils.h"

void EventScript_0271_LocationInteraction_InspectInnBackRoomCookingUtensils(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectInnBackRoomCookingUtensils);
    CloseTalkWindow();
}
