#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0349_LocationInteraction_InspectWineryBasementStairs.h"

void EventScript_0349_LocationInteraction_InspectWineryBasementStairs(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_LocationInteraction_InspectWineryBasementStairs);
    CloseTalkWindow();
}
