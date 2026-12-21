#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0158_LocationInteraction_InspectZackHouseLilliaPhoto.h"

void EventScript_0158_LocationInteraction_InspectZackHouseLilliaPhoto(void)
{
    OpenTalkWindow();
    if (HasMetNpc(ENTITY_LILLIA) == FALSE)
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectZackHouseLilliaPhoto_UnidentifiedBeforeMeetingLillia);
    }
    else
    {
        ShowInstantTalkMessage(gText_LocationInteraction_InspectZackHouseLilliaPhoto_IdentifiesLilliaAfterMeeting);
    }
    CloseTalkWindow();
}
