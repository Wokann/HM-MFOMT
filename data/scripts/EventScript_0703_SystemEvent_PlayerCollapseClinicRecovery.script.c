#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0703_SystemEvent_PlayerCollapseClinicRecovery.h"

void EventScript_0703_SystemEvent_PlayerCollapseClinicRecovery(void)
{
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ExitHotSpringBathingState();
    VarSet(VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_MINERAL_TOWN);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_MINERAL_CLINIC_1F)
    {
        ChangeMap(MAP_MINERAL_CLINIC_1F, X(241), Y(306));
        SetEntityPosition(ENTITY_PLAYER, X(320 + 112), Y(232), FACING_DOWN);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_CLINIC_BED_SHADOW);
        SetEntityPosition(ENTITY_DOCTOR, X(219), Y(226), FACING_DOWN);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        SetEntityPosition(ENTITY_CLIFF, X(219), Y(245), FACING_DOWN);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
        SetEntityPosition(ENTITY_ELLI, X(100), Y(257), FACING_RIGHT);
        SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        WaitFrames(30);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_DOCTOR_EXAMINATION);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_GESTURE);
        WaitFrames(30);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_COLLAPSE_FORWARD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        WaitFrames(30);
        SetEntityFacing(ENTITY_DOCTOR, FACING_UP);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WALK);
        MoveEntityYTo(ENTITY_DOCTOR, Y(143), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_DOCTOR);
        SetEntityFacing(ENTITY_DOCTOR, FACING_RIGHT);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WALK);
        MoveEntityXTo(ENTITY_DOCTOR, X(287), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_DOCTOR);
        SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WALK);
        MoveEntityYTo(ENTITY_DOCTOR, Y(263), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_DOCTOR);
        SetEntityFacing(ENTITY_DOCTOR, FACING_RIGHT);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WALK);
        MoveEntityXTo(ENTITY_DOCTOR, X(311), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_DOCTOR);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        WaitFrames(60);
    }
    else
    {
        ChangeMap(MAP_MINERAL_CLINIC_1F, X(241), Y(306));
        SetEntityPosition(ENTITY_PLAYER, X(320 + 112), Y(232), FACING_DOWN);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_CLINIC_BED_SHADOW);
        SetEntityPosition(ENTITY_DOCTOR, X(311), Y(263), FACING_RIGHT);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_SystemEvent_PlayerCollapseClinicRecovery_HowDoYouFeelNickNameYou);
    }
    else
    {
        ShowTalkMessage(gText_SystemEvent_PlayerCollapseClinicRecovery_ISeeYoureAwakeNowYou);
    }
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_MINERAL_CLINIC_1F)
    {
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WALK);
        MoveEntityXTo(ENTITY_ELLI, X(199), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        WaitForEntityMovement(ENTITY_ELLI);
        SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
        WaitFrames(30);
        SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_GESTURE);
        WaitFrames(30);
        MoveEntityXTo(ENTITY_ELLI, X(152), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        MoveEntityXTo(ENTITY_CLIFF, X(169), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        WaitForEntityMovement(ENTITY_ELLI);
        WaitForEntityMovement(ENTITY_CLIFF);
        SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
        MoveEntityYTo(ENTITY_ELLI, Y(240), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        MoveEntityXTo(ENTITY_CLIFF, X(152), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        WaitFrames(30);
        MoveEntityYTo(ENTITY_ELLI, Y(66), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        MoveEntityYTo(ENTITY_CLIFF, Y(79), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
        WaitForEntityMovement(ENTITY_ELLI);
        WaitForEntityMovement(ENTITY_CLIFF);
        OpenTalkWindow();
    }
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_SystemEvent_PlayerCollapseClinicRecovery_YoullHaveToLearnToPace);
    }
    else
    {
        ShowTalkMessage(gText_SystemEvent_PlayerCollapseClinicRecovery_YoullHaveToLearnToPace);
    }
    CloseTalkWindow();
    WaitFrames(30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangePlayerStaminaAndFatigue(200, NEG(100));
    RelocateEntityToMap(ENTITY_PLAYER, MAP_FARMHOUSE, X(0), Y(0));
    if (VarGet(VAR_HOUR) < 6)
    {
        VarSet(VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        VarSet(VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
