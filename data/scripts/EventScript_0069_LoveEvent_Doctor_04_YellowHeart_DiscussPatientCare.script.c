#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0069_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare.h"

void EventScript_0069_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare(void)
{
    int var_0;
    ChangeMap(MAP_MINERAL_CLINIC_1F, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_DOCTOR, X(248), Y(90), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(136), Y(106), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_ElliAsksPlayerForFavor);
    CloseTalkWindow();
    PanCameraTo(X(136), Y(140), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(232), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(140), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_ElliWorriesAboutDoctor);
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
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_ElliThanksPlayerForHelping);
    CloseTalkWindow();
    PanCameraTo(X(248), Y(124), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(220), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(220), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(124), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(248), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    ShowEntityEmote(ENTITY_DOCTOR, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorLearnsElliSentPlayer);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorAsksAboutPatientManner);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Doctor_04_YellowHeart_ChoiceAdviseDoctorToOpenHisHeart, gText_LoveEvent_Doctor_04_YellowHeart_ChoiceSayDoctorIsFine);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            VarSet(VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE, DOCTOR_YELLOW_HEART_RESPONSE_OPEN_YOUR_HEART);
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, 3000);
            AddNpcFriendship(ENTITY_ELLI, 20);
            ShowEntityEmote(ENTITY_DOCTOR, ENTITY_EMOTE_EXCLAMATION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorAcceptsOpenHeartAdvice);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorAdmitsNeverSharingFeelings);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorConsidersOpeningUp);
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
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorThanksPlayerForEncouragement);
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
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE, DOCTOR_YELLOW_HEART_RESPONSE_SAY_DOCTOR_IS_FINE);
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
            AddNpcFriendship(ENTITY_ELLI, NEG(10));
            ShowEntityEmote(ENTITY_DOCTOR, ENTITY_EMOTE_THINKING, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_LoveEvent_Doctor_04_YellowHeart_DoctorDoubtsHeIsFine);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
            WaitFrames(60);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            }
            break;
    }
    EnableScriptedNpcControl();
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityEventScript(ENTITY_DOCTOR, EventScript_0070_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare_FollowupDoctorDialogue);
    SetEntityEventScript(ENTITY_ELLI, EventScript_0071_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare_FollowupElliDialogue);
    VarSet(VAR_DOCTOR_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
