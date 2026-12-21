#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0428_LocationInteraction_InspectAjaWineryBasementBarrelShelf.h"

void EventScript_0428_LocationInteraction_InspectAjaWineryBasementBarrelShelf(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectAjaWineryBasementBarrelShelf);
    CloseTalkWindow();
}
