#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0635_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice.h"

void EventScript_0635_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_KAI);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_Yes, gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_NickNameDoYouRememberWhatToday);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_KaisBirthday, gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_KaisBirthday, gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAI, NEG(2000));
                    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_HuhImDisappointedIGuessIm);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAI, 3000);
                    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_ThatsRightIThoughtYouForgot);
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
                    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_AmIMoreAttractiveNowThan);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAI, NEG(2000));
                    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
                        ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_BabySBirthdayHuhComeOn);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_KAI_ANGRY);
                        ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_IsItSoHardToRemember);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_FinishUpYourWorkTodayIs);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAI, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Kai_SpouseBirthdayDinnerDialogueChoice_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_KAI);
    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
