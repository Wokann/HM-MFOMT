#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0647_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice.h"

void EventScript_0647_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_GRAY);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_Yes, gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_OfCourseYouKnowWhyIm);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_GraysBirthday, gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_GraysBirthday, gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GRAY, NEG(2000));
                    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_NickNameSBirthdayIDontLike);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GRAY, 3000);
                    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_OfCourseYouRememberYepThats);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_NickNameYouRememberedMyBirthdayIm);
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
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_LetsCelebrateOurBirthdaysTogetherFor);
                    }
                    else
                    {
                        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_IWasLookingForwardToCelebrating);
                    }
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GRAY, NEG(2000));
                    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_GRAY);
                    ShowTalkHeartIndicator(ENTITY_GRAY);
                    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_BabySBirthdayYouCantRemember);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_IsTodayOurWeddingAnniversaryFor);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_CanYouFinishUpYourWork);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Gray_SpouseBirthdayDinnerDialogueChoice_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_GRAY);
    if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
