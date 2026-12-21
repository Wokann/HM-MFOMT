#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0416_LocationInteraction_InspectPestleAndMortar.h"

void EventScript_0416_LocationInteraction_InspectPestleAndMortar(void)
{
    OpenTalkWindow();
    ShowInstantTalkMessage(gText_LocationInteraction_InspectPestleAndMortar);
    CloseTalkWindow();
}
