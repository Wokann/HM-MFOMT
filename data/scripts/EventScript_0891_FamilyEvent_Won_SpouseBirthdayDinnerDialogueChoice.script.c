#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0891_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice.h"

void EventScript_0891_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_WON, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_WON);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_AreYouDoneWorkingForThe);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_AllDone, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_NotYet);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_DoYouKnowWhatTodayIs);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_YourBirthday, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_BabySBirthday);
            }
            else
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                var_0 = Show3TalkChoices(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_YourBirthday, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_ChoiceChildBirthday);
#elif defined(REGION_US)
                var_0 = Show3TalkChoices(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_MyBirthday, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_YourBirthday, gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_BabySBirthday);
#endif
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_WON, NEG(2000));
                    if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_WON);
                    ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_NoWhyWouldItBeYour);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_WON, 3000);
                    if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_WON);
                    ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_CorrectLetsGetStarted);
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
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_WON, NEG(2000));
                    if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_WON);
                    if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                        ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_NoWhyWouldItBeBaby);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                        ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_NoWhyWouldItBeOur);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_FinishUpYourWork);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_WON, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Won_SpouseBirthdayDinnerDialogueChoice_MustApologizeAfterThingsCoolDown);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_WON);
    if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
