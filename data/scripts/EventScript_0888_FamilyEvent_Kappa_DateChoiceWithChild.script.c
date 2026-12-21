#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0888_FamilyEvent_Kappa_DateChoiceWithChild.h"

void EventScript_0888_FamilyEvent_Kappa_DateChoiceWithChild(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_KAPPA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_KAPPA);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_DoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Kappa_DateChoiceWithChild_Yes, gText_FamilyEvent_Kappa_DateChoiceWithChild_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_WhatsToday);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Kappa_DateChoiceWithChild_MyBirthday, gText_FamilyEvent_Kappa_DateChoiceWithChild_KappasBirthday, gText_FamilyEvent_Kappa_DateChoiceWithChild_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Kappa_DateChoiceWithChild_MyBirthday, gText_FamilyEvent_Kappa_DateChoiceWithChild_KappasBirthday, gText_FamilyEvent_Kappa_DateChoiceWithChild_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAPPA, NEG(2000));
                    if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                    ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_NoDontComeBack);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
                    if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                    ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_ConfirmsKappaBirthdayAnswer);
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
                    AddMarriageCandidateLove(ENTITY_KAPPA, NEG(2000));
                    if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                    if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                        ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_NoDontComeBack);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                        ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_NoDontComeBack);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_FinishItQuickly);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAPPA, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Kappa_DateChoiceWithChild_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_KAPPA);
    if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
