#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1154_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff.h"

void EventScript_1154_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff(void)
{
    int var_0;
    if (VarGet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF) == TRUE)
    {
        var_0 = GetEntityFacing(ENTITY_CLIFF);
        SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
        ShowTalkHeartIndicator(ENTITY_CLIFF);
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff_DoesThisKindOfThingMake);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_CLIFF, var_0);
        return;
    }
    VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF, EVENT_LIFECYCLE_IN_PROGRESS);
    var_0 = GetEntityFacing(ENTITY_CLIFF);
    SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    if (IsPlayerHoldingNothing())
    {
        if (VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF) == FALSE)
        {
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff_AhThisIsForYouThank);
        }
        else
        {
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff_ThisIsForYou);
        }
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_HAND_OVER_ITEM);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        if (GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_YELLOW_MIN)
        {
            if (VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == FALSE)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff_RingObtained);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
                WaitFrames(60);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                VarSet(VAR_WINTER_THANKSGIVING_RING_OBTAINED, TRUE);
                if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
                {
                    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff_AllSevenRingsCompletionAnnouncement);
                    CloseTalkWindow();
                    MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
                    VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
                    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                }
            }
            else
            {
                SetPlayerHeldWrappedFood(ITEM_FOOD_CHOCOLATE_COOKIES);
            }
        }
        else
        {
            if (GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_YELLOW_MIN)
            {
                SetPlayerHeldWrappedFood(ITEM_FOOD_COOKIES);
            }
        }
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF, TRUE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF, FALSE);
        AddMarriageCandidateLove(ENTITY_CLIFF, 1000);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Cliff_ThereIsSomethingIWantWant);
        CloseTalkWindow();
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF, EVENT_LIFECYCLE_NOT_STARTED);
    }
    SetEntityFacing(ENTITY_CLIFF, var_0);
    MarkNpcSpokenTo(ENTITY_CLIFF);
}
