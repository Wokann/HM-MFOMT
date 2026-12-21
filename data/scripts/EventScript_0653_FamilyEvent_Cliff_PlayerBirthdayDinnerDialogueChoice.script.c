#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0653_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice.h"

void EventScript_0653_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_CLIFF);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_Yes, gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_ICookedAFeastForYou);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_CliffsBirthday, gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_CliffsBirthday, gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_HappyBirthdayNickNameYouHaveBecome);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_ThatsRightYoureAYearWiser);
                    }
                    CloseTalkWindow();
                    if (VarGet(VAR_BIRTHDAY_RING_OBTAINED) == FALSE)
                    {
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_CLIFF);
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                        ShowTalkHeartIndicator(ENTITY_CLIFF);
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_AndHereIsAPresentFor);
                        CloseTalkWindow();
                        PreparePlayerForScriptedAnimation();
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                        WaitFrames(60);
                        OpenTalkWindow();
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_RingObtained);
                        CloseTalkWindow();
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
                        WaitFrames(60);
                        RestorePlayerAfterScriptedAnimation();
                        VarSet(VAR_BIRTHDAY_RING_OBTAINED, TRUE);
                        if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
                        {
                            FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                            FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                            OpenTalkWindow();
                            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                            ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_AllSevenRingsCompletionAnnouncement);
                            CloseTalkWindow();
                            MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
                            VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                        }
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                        WaitFrames(60);
                    }
                    if (IsPlayerHoldingNothing())
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                    WaitFrames(60);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_LetsGrowOldTogetherThatsA);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_IllDoSomethingSpecialForYou);
                    }
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_CLIFF, NEG(2000));
                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_MyBirthdayNickNameYouveGotTo);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_CLIFF, NEG(2000));
                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_BabySBirthdayAreYouSerious);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
                        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_HuhOurAnniversaryHowCouldYou);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_FinishUpYourWorkTodayIs);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Cliff_PlayerBirthdayDinnerDialogueChoice_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_CLIFF);
    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
