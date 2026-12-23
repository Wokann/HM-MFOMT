#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0785_NPCEvent_ElliAndStu_StuColdClinicVisit.h"

void EventScript_0785_NPCEvent_ElliAndStu_StuColdClinicVisit(void)
{
    ChangeMap(MAP_ELLEN_HOUSE, X(152), Y(120));
    SetEntityPosition(ENTITY_ELLEN, X(127), Y(97), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(154), Y(97), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_STU, X(157), Y(127), FACING_LEFT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(121), Y(260), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliSuggestsDoctorVisit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_EllenAgreesDoctorVisit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_StuInsistsHeFeelsFine);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliPointsOutStusFever);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_StuSaysElliWorriesTooMuch);
    CloseTalkWindow();
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliPleadsStuToVisitClinic);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_STU, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_StuReluctantlyAgreesToClinicVisit);
    CloseTalkWindow();
    WaitFrames(30);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(127), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliGreetsPlayerAndRequestsHelp);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliAsksPlayerToAccompanyStu);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliThanksPlayerForHelping);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WALK);
    SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
    MoveEntityXTo(ENTITY_ELLI, X(177), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    MoveEntityYTo(ENTITY_ELLI, Y(150), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_LEFT);
    MoveEntityXTo(ENTITY_ELLI, X(121), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    MoveEntityYTo(ENTITY_ELLI, Y(220), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ELLI);
    MoveEntityOffMap(ENTITY_ELLI);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_MINERAL_CLINIC_1F, X(211), Y(85));
    SetEntityPosition(ENTITY_DOCTOR, X(237), Y(85), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(195), Y(85), FACING_RIGHT);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_STU, X(216), Y(85), FACING_RIGHT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(200), Y(106), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_DoctorDiagnosesColdAndPrescribesMedicine);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliRelievedByDiagnosis);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_STU, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_StuSaysHeWasRight);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliScoldsStuForDismissiveResponse);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_StuApologizesToElli);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    SetEntityFacing(ENTITY_STU, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ElliRemindsStuToThankPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_StuThanksElli);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_DoctorAsksPlayerToEscortStuHome);
    }
    else
    {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_ChoiceEscortStuHome);
#elif defined(REGION_US)
        ShowTalkMessage(gText_NPCEvent_ElliAndStu_StuColdClinicVisit_DoctorAsksPlayerToEscortStuHome);
#endif
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_NORTH_SIDE_TOWN, X(400), Y(168));
    SetEntityPosition(ENTITY_PLAYER, X(400), Y(168), FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    AddNpcFriendship(ENTITY_ELLI, 20);
    AddNpcFriendship(ENTITY_STU, 20);
    AddNpcFriendship(ENTITY_ELLEN, 20);
    AddNpcFriendship(ENTITY_DOCTOR, 20);
    MarkNpcSpokenTo(ENTITY_ELLI);
    MarkNpcSpokenTo(ENTITY_STU);
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    SetGameTime(15, 0);
    VarSet(VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
