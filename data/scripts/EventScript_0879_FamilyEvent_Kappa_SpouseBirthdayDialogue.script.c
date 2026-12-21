#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0879_FamilyEvent_Kappa_SpouseBirthdayDialogue.h"

void EventScript_0879_FamilyEvent_Kappa_SpouseBirthdayDialogue(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_KAPPA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_KAPPA);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_DoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_Yes, gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_WhatsToday);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show3TalkChoices(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_MyBirthday, gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_KappasBirthday, gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_BabySBirthday);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAPPA, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                    ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_NoDontComeBack);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAPPA, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                    ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_NoDontComeBack);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
                    AddNpcFriendship(ENTITY_CHILD, 20);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                    ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_ConfirmsChildBirthdayAnswer);
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_FinishItQuickly);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAPPA, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    WaitFrames(30);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Kappa_SpouseBirthdayDialogue_IHaveToAppoligizeToHim);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_KAPPA);
    ClearEntityEventScript(ENTITY_CHILD);
    VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
