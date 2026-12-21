#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0623_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice.h"

void EventScript_0623_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_CLIFF);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_Yes, gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_ICookedUsASpecialDinner);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show3TalkChoices(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_MyBirthday, gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_CliffsBirthday, gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_BabySBirthday);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_CLIFF, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_TodayIsBabySBirthdayYou);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_CLIFF, NEG(2000));
                    AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_MyBirthdayNoICantBelieve);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_3:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
                    AddNpcFriendship(ENTITY_CHILD, 20);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_ThatsRightWeHaveToCelebrate);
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
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_ThereIsNothingLikeWatchingHer);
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
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_FinishUpYourWorkTodayIs);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Cliff_BabyBirthdayDateDialogueChoice_IHaveToAppoligizeToHim);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_CLIFF);
    ClearEntityEventScript(ENTITY_CHILD);
    VarSet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
