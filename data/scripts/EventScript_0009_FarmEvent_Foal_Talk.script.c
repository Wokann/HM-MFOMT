#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0009_FarmEvent_Foal_Talk.h"

void EventScript_0009_FarmEvent_Foal_Talk(void)
{
    int var_0;
    var_0 = WasAnimalSpokenToToday(ANIMAL_KIND_HORSE, ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ZERO);
    OpenTalkWindow();
    ShowTalkMessage(gText_FarmEvent_Foal_Talk);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_FOAL_NEIGH);
    if (!var_0)
    {
        ShowEntityEmote(ENTITY_FARM_HORSE, ENTITY_EMOTE_HEART, FALSE);
        MarkAnimalSpokenTo(ANIMAL_KIND_HORSE, ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ZERO);
        AddAnimalAffection(ANIMAL_KIND_HORSE, ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ZERO, 1);
    }
}
