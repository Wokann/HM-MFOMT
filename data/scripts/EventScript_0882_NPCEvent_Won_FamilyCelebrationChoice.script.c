#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0882_NPCEvent_Won_FamilyCelebrationChoice.h"

void EventScript_0882_NPCEvent_Won_FamilyCelebrationChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_WON, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_WON);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_AreYouDoneWorkingForThe);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Won_FamilyCelebrationChoice_AllDone, gText_NPCEvent_Won_FamilyCelebrationChoice_NotYet);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_DoYouKnowWhatTodayIs);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show3TalkChoices(gText_NPCEvent_Won_FamilyCelebrationChoice_MyBirthday, gText_NPCEvent_Won_FamilyCelebrationChoice_YourBirthday, gText_NPCEvent_Won_FamilyCelebrationChoice_BabySBirthday);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_WON, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_WON);
                    ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_NoWhyWouldItBeYour);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_WON, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_WON);
                    ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_NoWhyWouldItBeMy);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    var_1 = 1;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_WON, 3000);
                    AddNpcFriendship(ENTITY_CHILD, 20);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_WON);
                    ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_CorrectLetsGetStarted);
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
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_FinishUpYourWork);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_WON, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == 1)
    {
        ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_NPCEvent_Won_FamilyCelebrationChoice_IHaveToAppoligizeToHim);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_WON);
    ClearEntityEventScript(ENTITY_CHILD);
    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
