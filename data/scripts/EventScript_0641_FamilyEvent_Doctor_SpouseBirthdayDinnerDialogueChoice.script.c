#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0641_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice.h"

void EventScript_0641_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_DOCTOR, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_Yes, gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_IsItStrangeForMeTo);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_DoctorsBirthday, gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_DoctorsBirthday, gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
                    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
                    SetTalkNameplateCharacter(ENTITY_DOCTOR);
                    ShowTalkHeartIndicator(ENTITY_DOCTOR);
                    ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_NotOnlyYouDontRememberYour);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_DOCTOR, 3000);
                    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_DOCTOR);
                    ShowTalkHeartIndicator(ENTITY_DOCTOR);
                    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_YouRememberedThankYouYouAre);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_ThatsMyWifeYouRememberedMy);
                    }
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                    WaitFrames(60);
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
                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_DOCTOR);
                    ShowTalkHeartIndicator(ENTITY_DOCTOR);
                    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_IHaveALovelyWifeAnd);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_ItsNiceToCelebrateItWith);
                    }
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
                    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_DOCTOR);
                    ShowTalkHeartIndicator(ENTITY_DOCTOR);
                    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
                        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_WhatsWrongWithYouYouHave);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
                        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_ICantBelieveHowForgetfulYou);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_FinishUpYourWorkTodayIs);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Doctor_SpouseBirthdayDinnerDialogueChoice_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_DOCTOR);
    if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
