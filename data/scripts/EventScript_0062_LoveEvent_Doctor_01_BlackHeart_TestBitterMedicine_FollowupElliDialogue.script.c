#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0062_LoveEvent_Doctor_01_BlackHeart_TestBitterMedicine_FollowupElliDialogue.h"

void EventScript_0062_LoveEvent_Doctor_01_BlackHeart_TestBitterMedicine_FollowupElliDialogue(void)
{
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_DOCTOR_BLACK_HEART_EVENT_CHOICE) == DOCTOR_BLACK_HEART_RESPONSE_REFUSE_MEDICINE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
        SetTalkNameplateCharacter(ENTITY_ELLI);
        ShowTalkHeartIndicator(ENTITY_ELLI);
        ShowTalkMessage(gText_LoveEvent_Doctor_01_BlackHeart_RefusalResponse_FollowupElliSurprised);
        CloseTalkWindow();
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ELLI);
        ShowTalkHeartIndicator(ENTITY_ELLI);
        ShowTalkMessage(gText_LoveEvent_Doctor_01_BlackHeart_TryMedicineResponse_FollowupElliPraisesDoctor);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_ELLI);
}
