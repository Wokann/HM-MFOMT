#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0876_NPCEvent_Gourmet_FamilyCelebrationChoice.h"

void EventScript_0876_NPCEvent_Gourmet_FamilyCelebrationChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_GOURMET, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_GOURMET);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_AreYouDoneWorkingForThe);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_Yes, gText_NPCEvent_Gourmet_FamilyCelebrationChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_ICookedAFeastForUs);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show3TalkChoices(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_MyBirthday, gText_NPCEvent_Gourmet_FamilyCelebrationChoice_GourmetsBirthday, gText_NPCEvent_Gourmet_FamilyCelebrationChoice_BabySBirthday);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GOURMET, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                    ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_NoHuhYouDontRememberBaby);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GOURMET, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                    ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_NoHuhYouDontRememberBaby);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    var_1 = 1;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GOURMET, 3000);
                    AddNpcFriendship(ENTITY_CHILD, 20);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                    ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_ThatsRightLetsCelebrate);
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
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_TodayIsASpecialDaySo);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == 1)
    {
        ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_NPCEvent_Gourmet_FamilyCelebrationChoice_IHaveToAppoligizeToHim);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_GOURMET);
    ClearEntityEventScript(ENTITY_CHILD);
    VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
