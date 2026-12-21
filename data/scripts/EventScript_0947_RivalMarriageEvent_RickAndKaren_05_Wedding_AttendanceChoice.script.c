#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0947_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice.h"

void EventScript_0947_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice(void)
{
    int var_0, var_1;
    script_nodisc(var_1 = 1);
    var_1 = 0;
    ChangeMap(MAP_CHURCH, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    SetEntityPosition(ENTITY_KAREN, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WEDDING_IDLE);
    SetEntityPosition(ENTITY_RICK, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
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
    SetEntityPosition(ENTITY_LILLIA, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(296), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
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
    if (VarGet(VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED) == FALSE)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        PanCameraTo(X(184), Y(160), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
        WaitForCameraMovement();
        SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CARTER);
        ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice_CarterInvitesPlayerToWedding);
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice_ChoiceAttendWedding, gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice_ChoiceKeepWorking);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                AddNpcFriendship(ENTITY_KAREN, 20);
                AddNpcFriendship(ENTITY_CARTER, 20);
                AddNpcFriendship(ENTITY_LILLIA, 20);
                AddNpcFriendship(ENTITY_JEFF, 20);
                AddNpcFriendship(ENTITY_SASHA, 20);
                SetNpcFriendship(ENTITY_RICK, 200);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice_CarterBeginsWeddingCelebration);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice_GuestsToastNewlyweds);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_CARTER);
                VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                VarSet(VAR_RICK_KAREN_WEDDING_MISSED, FALSE);
                VarSet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
                break;
            case CHOICE_OPTION_2:
                VarSet(VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED, TRUE);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceChoice_CarterInvitesPlayerAfterWork);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
                PanCameraTo(X(184), Y(320), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
                WaitForCameraMovement();
                EnableScriptedNpcControl();
                MarkNpcSpokenTo(ENTITY_CARTER);
                SetEntityEventScript(ENTITY_CARTER, EventScript_0953_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice);
                SetEntityEventScript(ENTITY_RICK, EventScript_0948_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupRickDialogue);
                SetEntityEventScript(ENTITY_LILLIA, EventScript_0949_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupLilliaDialogue);
                SetEntityEventScript(ENTITY_JEFF, EventScript_0950_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupJeffDialogue);
                SetEntityEventScript(ENTITY_KAREN, EventScript_0951_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupKarenDialogue);
                SetEntityEventScript(ENTITY_SASHA, EventScript_0952_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupSashaDialogue);
                VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                break;
        }
    }
    else
    {
        EnableScriptedNpcControl();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetEntityEventScript(ENTITY_CARTER, EventScript_0953_RivalMarriageEvent_RickAndKaren_05_Wedding_AttendanceAfterWorkChoice);
        SetEntityEventScript(ENTITY_RICK, EventScript_0948_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupRickDialogue);
        SetEntityEventScript(ENTITY_LILLIA, EventScript_0949_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupLilliaDialogue);
        SetEntityEventScript(ENTITY_JEFF, EventScript_0950_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupJeffDialogue);
        SetEntityEventScript(ENTITY_KAREN, EventScript_0951_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupKarenDialogue);
        SetEntityEventScript(ENTITY_SASHA, EventScript_0952_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupSashaDialogue);
        VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
    }
}
