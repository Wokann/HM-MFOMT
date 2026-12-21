#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0987_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice.h"

void EventScript_0987_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    SetEntityPosition(ENTITY_ANN, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CLIFF, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WEDDING_IDLE);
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
    SetEntityPosition(ENTITY_MANNA, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(72), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    if (GetEntityMapId(ENTITY_JEFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_JEFF);
    }
    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DOCTOR);
    }
    if (GetEntityMapId(ENTITY_POPURI) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_POPURI);
    }
    if (VarGet(VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED) == FALSE)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        PanCameraTo(X(184), Y(160), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
        WaitForCameraMovement();
        SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CARTER);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice_CarterInvitesPlayerToCelebrateWedding);
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice_ChoiceCelebrateWedding, gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice_ChoiceKeepWorking);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                AddNpcFriendship(ENTITY_CARTER, 20);
                AddNpcFriendship(ENTITY_MANNA, 20);
                AddNpcFriendship(ENTITY_DUKE, 20);
                AddNpcFriendship(ENTITY_DOUG, 20);
                SetNpcFriendship(ENTITY_ANN, 200);
                SetNpcFriendship(ENTITY_CLIFF, 200);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice_CarterWelcomesPlayerToCelebration);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice_GuestsToastNewlyweds);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_CARTER);
                VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                VarSet(VAR_ANN_CLIFF_WEDDING_MISSED, FALSE);
                VarSet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
                break;
            case CHOICE_OPTION_2:
                VarSet(VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED, TRUE);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceChoice_CarterInvitesPlayerToJoinWhenFree);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
                PanCameraTo(X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER)), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
                WaitForCameraMovement();
                EnableScriptedNpcControl();
                MarkNpcSpokenTo(ENTITY_CARTER);
                SetEntityEventScript(ENTITY_CLIFF, EventScript_0988_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupCliffDialogue);
                SetEntityEventScript(ENTITY_DOUG, EventScript_0989_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDougDialogue);
                SetEntityEventScript(ENTITY_ANN, EventScript_0990_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupAnnDialogue);
                SetEntityEventScript(ENTITY_DUKE, EventScript_0991_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDukeDialogue);
                SetEntityEventScript(ENTITY_MANNA, EventScript_0992_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue);
                SetEntityEventScript(ENTITY_CARTER, EventScript_0993_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice);
                VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                break;
        }
    }
    else
    {
        EnableScriptedNpcControl();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetEntityEventScript(ENTITY_CLIFF, EventScript_0988_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupCliffDialogue);
        SetEntityEventScript(ENTITY_DOUG, EventScript_0989_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDougDialogue);
        SetEntityEventScript(ENTITY_ANN, EventScript_0990_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupAnnDialogue);
        SetEntityEventScript(ENTITY_DUKE, EventScript_0991_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDukeDialogue);
        SetEntityEventScript(ENTITY_MANNA, EventScript_0992_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue);
        SetEntityEventScript(ENTITY_CARTER, EventScript_0993_RivalMarriageEvent_AnnAndCliff_05_Wedding_AttendanceAfterWorkChoice);
        VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
    }
}
