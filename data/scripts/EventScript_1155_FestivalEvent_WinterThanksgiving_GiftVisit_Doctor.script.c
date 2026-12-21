#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1155_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor.h"

void EventScript_1155_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor(void)
{
    int var_0;
    if (VarGet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR) == TRUE)
    {
        var_0 = GetEntityFacing(ENTITY_DOCTOR);
        SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_DOCTOR);
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor_IHopeYouLikeIt);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DOCTOR, var_0);
        return;
    }
    VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR, EVENT_LIFECYCLE_IN_PROGRESS);
    var_0 = GetEntityFacing(ENTITY_DOCTOR);
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    if (IsPlayerHoldingNothing())
    {
        if (VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR) == FALSE)
        {
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor_YouHelpMeOutALot);
        }
        else
        {
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor_PlayerThisIsForYouYou);
        }
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_GESTURE);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        if (GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_YELLOW_MIN)
        {
            if (VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == FALSE)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor_RingObtained);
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
                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor_AllSevenRingsCompletionAnnouncement);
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
            if (GetMarriageCandidateLove(ENTITY_DOCTOR) < LOVE_HEART_YELLOW_MIN)
            {
                SetPlayerHeldWrappedFood(ITEM_FOOD_COOKIES);
            }
        }
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR, TRUE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR, FALSE);
        AddMarriageCandidateLove(ENTITY_DOCTOR, 1000);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_GiftVisit_Doctor_ThereIsSomethingIWantWant);
        CloseTalkWindow();
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR, EVENT_LIFECYCLE_NOT_STARTED);
    }
    SetEntityFacing(ENTITY_DOCTOR, var_0);
    MarkNpcSpokenTo(ENTITY_DOCTOR);
}
