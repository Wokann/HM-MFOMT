#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0608_FamilyEvent_Doctor_AnniversaryDeferredGiftDelivery.h"

void EventScript_0608_FamilyEvent_Doctor_AnniversaryDeferredGiftDelivery(void)
{
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
        ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDeferredGiftDelivery_GiftDelivery);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_GESTURE);
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldArticle(GetRandomSpouseGiftArticleId());
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        VarSet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        WaitFrames(60);
        DisableScriptedNpcControl();
        ClearEntityEventScript(ENTITY_DOCTOR);
        if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            ClearEntityEventScript(ENTITY_CHILD);
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARMHOUSE, X(327), Y(112));
        SetEntityPosition(ENTITY_PLAYER, X(327), Y(112), FACING_LEFT);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Doctor_AnniversaryDeferredGiftDelivery_HandsOccupiedReminder);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
}
