#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1005_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice.h"

void EventScript_1005_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    SetEntityPosition(ENTITY_MARY, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_WEDDING_IDLE);
    SetEntityPosition(ENTITY_GRAY, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(144), Y(152), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_SAIBARA, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    SetEntityPosition(ENTITY_ANNA, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityPosition(ENTITY_BASIL, X(296), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
    }
    if (GetEntityMapId(ENTITY_JEFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_JEFF);
    }
    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DOCTOR);
    }
    if (GetEntityMapId(ENTITY_DUKE) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DUKE);
    }
    if (GetEntityMapId(ENTITY_MANNA) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_MANNA);
    }
    if (GetEntityMapId(ENTITY_POPURI) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_POPURI);
    }
    if (VarGet(VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED) == FALSE)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        PanCameraTo(X(184), Y(160), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
        WaitForCameraMovement();
        SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CARTER);
        ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice_CarterInvitesPlayerToCelebrateWedding);
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice_ChoiceCelebrateWedding, gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice_ChoiceKeepWorking);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                AddNpcFriendship(ENTITY_CARTER, 20);
                AddNpcFriendship(ENTITY_SAIBARA, 20);
                AddNpcFriendship(ENTITY_ANNA, 20);
                AddNpcFriendship(ENTITY_BASIL, 20);
                SetNpcFriendship(ENTITY_MARY, 200);
                SetNpcFriendship(ENTITY_GRAY, 200);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice_CarterWelcomesPlayerToCelebration);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice_GuestsToastNewlyweds);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_CARTER);
                VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                VarSet(VAR_MARY_GRAY_WEDDING_MISSED, FALSE);
                VarSet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
                break;
            case CHOICE_OPTION_2:
                VarSet(VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED, TRUE);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceChoice_CarterInvitesPlayerToJoinWhenFree);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
                PanCameraTo(X(184), Y(320), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
                WaitForCameraMovement();
                EnableScriptedNpcControl();
                MarkNpcSpokenTo(ENTITY_CARTER);
                SetEntityEventScript(ENTITY_BASIL, EventScript_1006_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupBasilDialogue);
                SetEntityEventScript(ENTITY_MARY, EventScript_1007_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupMaryDialogue);
                SetEntityEventScript(ENTITY_ANNA, EventScript_1008_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupAnnaDialogue);
                SetEntityEventScript(ENTITY_CARTER, EventScript_1009_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice);
                SetEntityEventScript(ENTITY_GRAY, EventScript_1010_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupGrayDialogue);
                SetEntityEventScript(ENTITY_SAIBARA, EventScript_1011_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupSaibaraDialogue);
                VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                break;
        }
    }
    else
    {
        EnableScriptedNpcControl();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetEntityEventScript(ENTITY_BASIL, EventScript_1006_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupBasilDialogue);
        SetEntityEventScript(ENTITY_MARY, EventScript_1007_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupMaryDialogue);
        SetEntityEventScript(ENTITY_ANNA, EventScript_1008_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupAnnaDialogue);
        SetEntityEventScript(ENTITY_CARTER, EventScript_1009_RivalMarriageEvent_MaryAndGray_05_Wedding_AttendanceAfterWorkChoice);
        SetEntityEventScript(ENTITY_GRAY, EventScript_1010_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupGrayDialogue);
        SetEntityEventScript(ENTITY_SAIBARA, EventScript_1011_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupSaibaraDialogue);
        VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
    }
}
