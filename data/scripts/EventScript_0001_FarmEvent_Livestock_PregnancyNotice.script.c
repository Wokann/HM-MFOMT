#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0001_FarmEvent_Livestock_PregnancyNotice.h"

void EventScript_0001_FarmEvent_Livestock_PregnancyNotice(void)
{
    int var_0, var_1;
    var_0 = GetInteractingAnimalIndex();
    var_1 = 54 + var_0;
    if (IsCowAtBarnSlot(var_0))
    {
        SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_COW, var_0);
    }
    else
    {
        SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_SHEEP, var_0);
    }
    OpenTalkWindow();
    ShowTalkMessage(gText_FarmEvent_Livestock_PregnancyNotice);
    CloseTalkWindow();
    ShowEntityEmote(var_1, ENTITY_EMOTE_HEART, FALSE);
}
