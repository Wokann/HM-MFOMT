#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1015_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall.h"

void EventScript_1015_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall(void)
{
    ChangeMap(MAP_ELLEN_HOUSE, X(120), Y(96));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(216), FACING_UP);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_ELLI, X(112), Y(224), FACING_UP);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_DOCTOR, X(128), Y(224), FACING_UP);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityPosition(ENTITY_ELLEN, X(120), Y(72), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_STU, X(208), Y(112), FACING_LEFT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WALK);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WALK);
    MoveEntityYTo(ENTITY_DOCTOR, Y(112), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitFrames(40);
    MoveEntityYTo(ENTITY_ELLI, Y(112), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DOCTOR);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_THINKING, FALSE);
    ShowEntityEmote(ENTITY_STU, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_ElliAsksEllenHowSheFeels);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_EllenSaysSheFeelsMuchBetter);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_StuIsRelievedEllenFeelsBetter);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_DoctorDiagnosesEllenWithAColdAndPrescribesRest);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_EllenThanksDoctor);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_DoctorSaysHeIsDoingHisDutyAndAsksAboutEllensLegs);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_EllenSaysHerLegsStillHurt);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_ElliFallsSilentOverEllensLegs);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DOCTOR, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_DoctorRegretsBeingUnableToHealEllensLegs);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_AFRAID, FALSE);
    ShowEntityEmote(ENTITY_ELLEN, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_EllenTellsDoctorNotToApologize);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_ElliSaysDoctorAlreadyDoesMoreThanEnough);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DOCTOR, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_DoctorThanksElliAndEllen);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_ElliRemindsDoctorToReturnToClinic);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_DoctorAgreesAndTellsEllenToTakeCare);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_EllenThanksDoctor);
#elif defined(REGION_US)
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_EllenThanksDoctor_2);
#endif
    CloseTalkWindow();
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_WALK);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WALK);
    MoveEntityYTo(ENTITY_DOCTOR, Y(224), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_ELLI, Y(224), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DOCTOR);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    MoveEntityOffMap(ENTITY_DOCTOR);
    MoveEntityOffMap(ENTITY_ELLI);
    WaitFrames(30);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    PanCameraTo(X(120), Y(144), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_ELLEN, EventScript_1016_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_FollowupEllenDialogue);
    SetEntityEventScript(ENTITY_STU, EventScript_1017_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_FollowupStuDialogue);
    VarSet(VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    return;
}
