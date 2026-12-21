#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0867_FamilyEvent_Kappa_AnniversaryDeferredCucumberGiftDelivery.h"

void EventScript_0867_FamilyEvent_Kappa_AnniversaryDeferredCucumberGiftDelivery(void)
{
    SetEntityFacing(ENTITY_KAPPA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryDeferredCucumberGiftDelivery_GiftDelivery);
        CloseTalkWindow();
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldFood(ITEM_FOOD_CUCUMBER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        DisableScriptedNpcControl();
        ClearEntityEventScript(ENTITY_KAPPA);
        if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            ClearEntityEventScript(ENTITY_CHILD);
        }
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
        MoveEntityOffMap(ENTITY_KAPPA);
        WaitFrames(30);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
        WaitFrames(60);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARMHOUSE, X(327), Y(112));
        SetEntityPosition(ENTITY_PLAYER, X(327), Y(112), FACING_LEFT);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Kappa_AnniversaryDeferredCucumberGiftDelivery_HandsOccupiedReminder);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_KAPPA);
    SetEntityFacing(ENTITY_KAPPA, FACING_DOWN);
}
