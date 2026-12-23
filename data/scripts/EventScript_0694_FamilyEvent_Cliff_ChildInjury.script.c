#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0694_FamilyEvent_Cliff_ChildInjury.h"

void EventScript_0694_FamilyEvent_Cliff_ChildInjury(void)
{
    int var_0, var_1;
    ChangeMap(MAP_FARMHOUSE, X(400), Y(100));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(400), Y(100), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_CLIFF, X(450), Y(100), FACING_LEFT);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    SetEntityPosition(ENTITY_CHILD, X(432), Y(100), FACING_LEFT);
    if (VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
    {
        SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    }
    else
    {
        SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_PRE_WALKING_IDLE);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_COLLAPSED);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_NickNameWakeUpNow);
    CloseTalkWindow();
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_BabyFellFromTheBedI);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHILD_CRYING);
    SetTalkNameplateCharacter(ENTITY_CHILD);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_Waaaaaaaaahhh);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Cliff_ChildInjury_ShesOK, gText_FamilyEvent_Cliff_ChildInjury_TakeHerToTheClinic);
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
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_WhatWhatIfThereIsSomething);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_ImTakingHerToTheDoctor);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            var_1 = TRUE;
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
            AddNpcFriendship(ENTITY_CHILD, 20);
            AddNpcFriendship(ENTITY_DOCTOR, 20);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_MINERAL_CLINIC_1F, X(228), Y(148));
            PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
            SetEntityPosition(ENTITY_PLAYER, X(228), Y(124), FACING_RIGHT);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            }
            SetEntityPosition(ENTITY_CLIFF, X(228), Y(148), FACING_RIGHT);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
            SetEntityPosition(ENTITY_CHILD, X(262), Y(148), FACING_LEFT);
            if (VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
            {
                SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
            }
            else
            {
                SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_PRE_WALKING_IDLE);
            }
            SetEntityPosition(ENTITY_DOCTOR, X(262), Y(124), FACING_LEFT);
            SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_ShesFineNoBrokenBonesJust);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_ThankGoodnessIWasWorriedThat);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_DontWorryButShesVeryActive);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_DaddyWillTakeCareOfYou);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CHILD);
            ShowTalkMessage(gText_FamilyEvent_Cliff_ChildInjury_Mama);
            CloseTalkWindow();
            break;
    }
    MarkNpcSpokenTo(ENTITY_CLIFF);
    MarkNpcSpokenTo(ENTITY_CHILD);
    if (var_1 == TRUE)
    {
        MarkNpcSpokenTo(ENTITY_DOCTOR);
    }
    VarSet(VAR_CLIFF_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
