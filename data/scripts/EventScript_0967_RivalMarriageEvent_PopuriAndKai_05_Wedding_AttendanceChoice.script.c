#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0967_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice.h"

void EventScript_0967_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    SetEntityPosition(ENTITY_POPURI, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WEDDING_IDLE);
    SetEntityPosition(ENTITY_KAI, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WEDDING_IDLE);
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
    SetEntityPosition(ENTITY_LILLIA, X(264), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(296), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_RICK, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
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
    if (VarGet(VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED) == FALSE)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        PanCameraTo(X(184), Y(160), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
        WaitForCameraMovement();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_KaiThanksRickForWithholdingObjections);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_PopuriThanksRick);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_RickBeginsToRestateObjection);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_KarenInterruptsRick);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_RickRelents);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_KarenAsksKaiToMakePopuriHappy);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_WEDDING);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_KaiPromisesToMakePopuriHappy);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CARTER);
        ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_CarterInvitesPlayerToCelebrateWedding);
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_ChoiceCelebrateWedding, gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_ChoiceKeepWorking);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                AddNpcFriendship(ENTITY_CARTER, 20);
                AddNpcFriendship(ENTITY_LILLIA, 20);
                AddNpcFriendship(ENTITY_RICK, 20);
                AddNpcFriendship(ENTITY_KAREN, 20);
                SetNpcFriendship(ENTITY_POPURI, 200);
                SetNpcFriendship(ENTITY_KAI, 200);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_CarterBeginsWeddingCelebration);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_GuestsToastNewlyweds);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_CARTER);
                VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                VarSet(VAR_POPURI_KAI_WEDDING_MISSED, FALSE);
                VarSet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
                break;
            case CHOICE_OPTION_2:
                VarSet(VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED, TRUE);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CARTER);
                ShowTalkMessage(gText_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceChoice_CarterInvitesPlayerToJoinLater);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
                PanCameraTo(X(184), Y(320), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
                WaitForCameraMovement();
                EnableScriptedNpcControl();
                MarkNpcSpokenTo(ENTITY_CARTER);
                SetEntityEventScript(ENTITY_RICK, EventScript_0968_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupRickDialogue);
                SetEntityEventScript(ENTITY_POPURI, EventScript_0969_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupPopuriDialogue);
                SetEntityEventScript(ENTITY_LILLIA, EventScript_0970_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupLilliaDialogue);
                SetEntityEventScript(ENTITY_KAREN, EventScript_0971_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKarenDialogue);
                SetEntityEventScript(ENTITY_CARTER, EventScript_0972_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice);
                SetEntityEventScript(ENTITY_KAI, EventScript_0973_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKaiDialogue);
                VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                break;
        }
    }
    else
    {
        EnableScriptedNpcControl();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetEntityEventScript(ENTITY_RICK, EventScript_0968_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupRickDialogue);
        SetEntityEventScript(ENTITY_POPURI, EventScript_0969_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupPopuriDialogue);
        SetEntityEventScript(ENTITY_LILLIA, EventScript_0970_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupLilliaDialogue);
        SetEntityEventScript(ENTITY_KAREN, EventScript_0971_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKarenDialogue);
        SetEntityEventScript(ENTITY_CARTER, EventScript_0972_RivalMarriageEvent_PopuriAndKai_05_Wedding_AttendanceAfterWorkChoice);
        SetEntityEventScript(ENTITY_KAI, EventScript_0973_RivalMarriageEvent_PopuriAndKai_05_Wedding_FollowupKaiDialogue);
        VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
    }
}
