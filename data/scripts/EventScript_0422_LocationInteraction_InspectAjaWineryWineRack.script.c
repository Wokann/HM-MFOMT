#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#if defined(I18N) || defined(LANGUAGE_US)
#include "EventScript_0422_LocationInteraction_InspectAjaWineryWineRack.h"
#endif

void EventScript_0422_LocationInteraction_InspectAjaWineryWineRack(void)
{
#if defined(LANGUAGE_JP) && !defined(I18N)
    JumpToScript(EventScript_0262_LocationInteraction_InspectLiquorShelf);
#elif defined(I18N) || defined(LANGUAGE_US)
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectAjaWineryWineRack);
    CloseTalkWindow();
#endif
}
