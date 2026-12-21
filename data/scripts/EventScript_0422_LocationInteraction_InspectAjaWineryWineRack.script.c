#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#if defined(REGION_US)
#include "EventScript_0422_LocationInteraction_InspectAjaWineryWineRack.h"

#endif
void EventScript_0422_LocationInteraction_InspectAjaWineryWineRack(void)
{
#if defined(REGION_JP)
    JumpToScript(EventScript_0262_LocationInteraction_InspectRefreshmentShelf);
#elif defined(REGION_US)
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectAjaWineryWineRack);
    CloseTalkWindow();
#endif
}
