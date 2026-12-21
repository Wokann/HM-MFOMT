#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0600_FamilyEvent_Kai_AnniversaryDeferredGiftDelivery.h"

void EventScript_0600_FamilyEvent_Kai_AnniversaryDeferredGiftDelivery(void)
{
    SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
        ShowTalkMessage(gText_FamilyEvent_Kai_AnniversaryDeferredGiftDelivery_GiftDelivery);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_GESTURE);
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldArticle(GetRandomSpouseGiftArticleId());
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
        VarSet(VAR_KAI_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        WaitFrames(60);
        DisableScriptedNpcControl();
        ClearEntityEventScript(ENTITY_KAI);
        if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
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
        SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Kai_AnniversaryDeferredGiftDelivery_HandsOccupiedReminder);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_KAI);
    SetEntityFacing(ENTITY_KAI, FACING_DOWN);
}
