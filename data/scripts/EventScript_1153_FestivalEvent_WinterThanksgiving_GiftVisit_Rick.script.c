#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1153_FestivalEvent_WinterThanksgiving_GiftVisit_Rick.h"

void EventScript_1153_FestivalEvent_WinterThanksgiving_GiftVisit_Rick(void)
{
    int var_0;
    if (VarGet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK) == TRUE)
    {
        var_0 = GetEntityFacing(ENTITY_RICK);
        SetEntityFacing(ENTITY_RICK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_RICK);
        SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Rick_RickAsksWhetherPlayerLikesGift);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_RICK, var_0);
        return;
    }
    VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK, EVENT_LIFECYCLE_IN_PROGRESS);
    var_0 = GetEntityFacing(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_RICK);
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    ShowTalkHeartIndicator(ENTITY_RICK);
    if (IsPlayerHoldingNothing())
    {
        if (VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK) == FALSE)
        {
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Rick_IWantedToShowMyAppreciation);
        }
        else
        {
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Rick_ThanksForTheGiftOnThe);
        }
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_HAND_OVER_ITEM);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        if (GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_YELLOW_MIN)
        {
            if (VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == FALSE)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Rick_RingObtained);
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
                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Rick_AllSevenRingsCompletionAnnouncement);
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
            if (GetMarriageCandidateLove(ENTITY_RICK) < LOVE_HEART_YELLOW_MIN)
            {
                SetPlayerHeldWrappedFood(ITEM_FOOD_COOKIES);
            }
        }
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK, TRUE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK, FALSE);
        AddMarriageCandidateLove(ENTITY_RICK, 1000);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Rick_ThereIsSomethingIWantWant);
        CloseTalkWindow();
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK, EVENT_LIFECYCLE_NOT_STARTED);
    }
    SetEntityFacing(ENTITY_RICK, var_0);
    MarkNpcSpokenTo(ENTITY_RICK);
}
