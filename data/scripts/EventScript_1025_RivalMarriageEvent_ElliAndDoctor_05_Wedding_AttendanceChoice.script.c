#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1025_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice.h"

void EventScript_1025_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    SetEntityPosition(ENTITY_ELLI, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WEDDING_IDLE);
    SetEntityPosition(ENTITY_DOCTOR, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WEDDING_IDLE);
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
    SetEntityPosition(ENTITY_ELLEN, X(264), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_STU, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_HARRIS, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
    }
    if (GetEntityMapId(ENTITY_JEFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_JEFF);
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
    if (VarGet(VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED) == FALSE)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        PanCameraTo(X(184), Y(160), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
        WaitForCameraMovement();
        SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CARTER);
        ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice_CarterInvitesPlayerToWeddingCelebration);
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice_ChoiceAttendWedding, gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice_ChoiceKeepWorking);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                AddNpcFriendship(ENTITY_CARTER, 20);
                AddNpcFriendship(ENTITY_ELLEN, 20);
                AddNpcFriendship(ENTITY_STU, 20);
                AddNpcFriendship(ENTITY_HARRIS, 20);
                SetNpcFriendship(ENTITY_ELLI, 200);
                SetNpcFriendship(ENTITY_DOCTOR, 200);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice_CarterWelcomesPlayerToCelebration);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice_CarterToastsElliAndDoctor);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_CARTER);
                VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                VarSet(VAR_ELLI_DOCTOR_WEDDING_MISSED, FALSE);
                VarSet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
                break;
            case CHOICE_OPTION_2:
                VarSet(VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED, TRUE);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceChoice_CarterInvitesPlayerToComeLater);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
                PanCameraTo(X(184), Y(320), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
                WaitForCameraMovement();
                EnableScriptedNpcControl();
                MarkNpcSpokenTo(ENTITY_CARTER);
                SetEntityEventScript(ENTITY_DOCTOR, EventScript_1026_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupDoctorDialogue);
                SetEntityEventScript(ENTITY_ELLEN, EventScript_1027_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupEllenDialogue);
                SetEntityEventScript(ENTITY_ELLI, EventScript_1028_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupElliDialogue);
                SetEntityEventScript(ENTITY_STU, EventScript_1029_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupStuDialogue);
                SetEntityEventScript(ENTITY_HARRIS, EventScript_1030_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupHarrisDialogue);
                SetEntityEventScript(ENTITY_CARTER, EventScript_1031_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice);
                VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                break;
        }
    }
    else
    {
        EnableScriptedNpcControl();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetEntityEventScript(ENTITY_DOCTOR, EventScript_1026_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupDoctorDialogue);
        SetEntityEventScript(ENTITY_ELLEN, EventScript_1027_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupEllenDialogue);
        SetEntityEventScript(ENTITY_ELLI, EventScript_1028_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupElliDialogue);
        SetEntityEventScript(ENTITY_STU, EventScript_1029_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupStuDialogue);
        SetEntityEventScript(ENTITY_HARRIS, EventScript_1030_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupHarrisDialogue);
        SetEntityEventScript(ENTITY_CARTER, EventScript_1031_RivalMarriageEvent_ElliAndDoctor_05_Wedding_AttendanceAfterWorkChoice);
        VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
    }
}
