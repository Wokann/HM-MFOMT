#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0643_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice.h"

void EventScript_0643_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_RICK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_RICK);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_Yes, gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_ICookedTodayDoYouKnow);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_RicksBirthday, gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_RicksBirthday, gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_RICK, NEG(2000));
                    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
                    SetTalkNameplateCharacter(ENTITY_RICK);
                    ShowTalkHeartIndicator(ENTITY_RICK);
                    ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_AreYouJokingItsNotFunny);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_RICK, 3000);
                    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_RICK);
                    ShowTalkHeartIndicator(ENTITY_RICK);
                    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_GoodImGladYouRememberedYoure);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_YeahIKnewYoudNeverForget);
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
                    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_RICK);
                    ShowTalkHeartIndicator(ENTITY_RICK);
                    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_ImHappyToBeAbleTo);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_MyMomIsAmazingShesIll);
                    }
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_RICK, NEG(2000));
                    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_RICK);
                    ShowTalkHeartIndicator(ENTITY_RICK);
                    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
#if defined(BUGFIX) || defined(REGION_JP)
                        SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
#endif
                        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_YouCantBeSeriousBabyS);
                    }
                    else
                    {
#if defined(BUGFIX) || defined(REGION_JP)
                        SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
#endif
                        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_NoICantBelieveHowForgetful);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_FinishUpYourWorkItsA);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_RICK, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_RICK);
    if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
