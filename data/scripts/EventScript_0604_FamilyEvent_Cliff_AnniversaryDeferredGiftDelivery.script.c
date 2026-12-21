#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0604_FamilyEvent_Cliff_AnniversaryDeferredGiftDelivery.h"

void EventScript_0604_FamilyEvent_Cliff_AnniversaryDeferredGiftDelivery(void)
{
    SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
        ShowTalkMessage(gText_FamilyEvent_Cliff_AnniversaryDeferredGiftDelivery_GiftDelivery);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_HAND_OVER_ITEM);
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldArticle(GetRandomSpouseGiftArticleId());
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
        VarSet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        WaitFrames(60);
        DisableScriptedNpcControl();
        ClearEntityEventScript(ENTITY_CLIFF);
        if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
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
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Cliff_AnniversaryDeferredGiftDelivery_HandsOccupiedReminder);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_CLIFF);
    SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
}
