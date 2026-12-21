#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0013_FarmEvent_Sheep_InteractionStatus.h"

void EventScript_0013_FarmEvent_Sheep_InteractionStatus(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    var_0 = GetInteractingAnimalIndex();
    var_1 = GetAnimalHealthyPregnancyDays(ANIMAL_KIND_SHEEP, var_0);
    var_2 = 21;
    var_3 = var_2 - var_1;
    var_4 = WasAnimalSpokenToToday(ANIMAL_KIND_SHEEP, var_0);
    SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_SHEEP, var_0);
    if (IsAnimalSick(ANIMAL_KIND_SHEEP, var_0))
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_FarmEvent_Sheep_InteractionStatus_Sick);
        CloseTalkWindow();
        ShowEntityEmote(ENTITY_BARN_ANIMAL_SLOT_1 + var_0, ENTITY_EMOTE_SKULL, FALSE);
    }
    else
    {
        if (IsAnimalPregnant(ANIMAL_KIND_SHEEP, var_0))
        {
            SetTextVariableToNumber(TEXT_VARIABLE_2, var_3);
            OpenTalkWindow();
            if (var_3 < 2)
            {
                ShowTalkMessage(gText_FarmEvent_Sheep_InteractionStatus_PregnantBirthSoon);
                CloseTalkWindow();
            }
            else
            {
                ShowTalkMessage(gText_FarmEvent_Sheep_InteractionStatus_PregnantBirthLater);
                CloseTalkWindow();
            }
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_SHEEP_BLEAT);
            if (!var_4)
            {
                ShowEntityEmote(ENTITY_BARN_ANIMAL_SLOT_1 + var_0, ENTITY_EMOTE_HEART, FALSE);
            }
        }
        else
        {
            if (IsAnimalUnhappy(ANIMAL_KIND_SHEEP, var_0))
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FarmEvent_Sheep_InteractionStatus_Unhappy);
                CloseTalkWindow();
                ShowEntityEmote(ENTITY_BARN_ANIMAL_SLOT_1 + var_0, ENTITY_EMOTE_THINKING, FALSE);
            }
            else
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FarmEvent_Sheep_InteractionStatus_Happy);
                CloseTalkWindow();
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_SHEEP_BLEAT);
                if (!var_4)
                {
                    ShowEntityEmote(ENTITY_BARN_ANIMAL_SLOT_1 + var_0, ENTITY_EMOTE_HEART, FALSE);
                }
            }
        }
    }
    if (!var_4)
    {
        MarkAnimalSpokenTo(ANIMAL_KIND_SHEEP, var_0);
        AddAnimalAffection(ANIMAL_KIND_SHEEP, var_0, 1);
    }
}
