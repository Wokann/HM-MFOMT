#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0870_FamilyEvent_Won_AnniversaryDeferredGiftDelivery.h"

void EventScript_0870_FamilyEvent_Won_AnniversaryDeferredGiftDelivery(void)
{
    SetEntityFacing(ENTITY_WON, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_WON);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
        ShowTalkMessage(gText_FamilyEvent_Won_AnniversaryDeferredGiftDelivery_GiftDelivery);
        CloseTalkWindow();
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldArticle(GetRandomSpouseGiftArticleId());
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        DisableScriptedNpcControl();
        ClearEntityEventScript(ENTITY_WON);
        if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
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
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Won_AnniversaryDeferredGiftDelivery_HandsOccupiedReminder);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_WON);
    SetEntityFacing(ENTITY_WON, FACING_DOWN);
}
