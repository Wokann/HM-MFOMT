#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0066_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory.h"

void EventScript_0066_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory(void)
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
    PanCameraTo(X(136), Y(140), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(232), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(140), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ElliGreetsAndChecksOnPlayer);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ElliSaysDoctorWantsToMeet);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Doctor_03_BlueHeart_ChoiceAskWhyDoctorCalled, gText_LoveEvent_Doctor_03_BlueHeart_ChoiceShowReluctance);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, 3000);
            AddNpcFriendship(ENTITY_ELLI, 20);
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ElliReassuresPlayerAboutVisit);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ElliSendsPlayerToDoctor);
            CloseTalkWindow();
            PanCameraTo(X(248), Y(124), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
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
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            ShowEntityEmote(ENTITY_DOCTOR, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_DoctorWelcomesPlayer);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_DoctorIntroducesUnconventionalItem);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_GESTURE);
            WaitFrames(20);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            SetPlayerHeldArticle(ITEM_ARTICLE_DOCTORS_GOODIES);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_DoctorExplainsNegativeIonAccessory);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_DoctorGladPlayerLikesAccessory);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_DoctorDiscussesMedicalExceptions);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_DoctorPlansToObserveEffect);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(2000));
            AddNpcFriendship(ENTITY_ELLI, NEG(10));
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
            PanCameraTo(X(136), Y(142), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            MoveEntityYTo(ENTITY_PLAYER, Y(142), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_LoveEvent_Doctor_03_BlueHeart_ElliWithdrawsRequestAfterDisinterest);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_NORTH_SIDE_TOWN, X(856), Y(168));
            SetEntityPosition(ENTITY_PLAYER, X(856), Y(168), FACING_DOWN);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            MarkNpcSpokenTo(ENTITY_DOCTOR);
            VarSet(VAR_DOCTOR_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            return;
        script_dead_jump:
    }
    EnableScriptedNpcControl();
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityEventScript(ENTITY_DOCTOR, EventScript_0067_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupDoctorDialogue);
    SetEntityEventScript(ENTITY_ELLI, EventScript_0068_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory_FollowupElliDialogue);
    VarSet(VAR_DOCTOR_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
