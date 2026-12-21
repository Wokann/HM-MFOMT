#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0620_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice.h"

void EventScript_0620_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_KAI);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_Yes, gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_KaiAsksPlayerToIdentifyOccasion);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show3TalkChoices(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_MyBirthday, gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_KaisBirthday, gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_BabySBirthday);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAI, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAI_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_AreYouKiddingMeHowCan);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAI, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_YouCantBeSeriousDontYou);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_KAI, 3000);
                    AddNpcFriendship(ENTITY_CHILD, 20);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_YesThatsRightItsOurChilds);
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
                    ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_IWonderWhatHerDreamIs);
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
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_ComeHomeSoonTodayIsA);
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
        ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Kai_BabyBirthdayDateDialogueChoice_IHaveToAppoligizeToHim);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_KAI);
    ClearEntityEventScript(ENTITY_CHILD);
    VarSet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
