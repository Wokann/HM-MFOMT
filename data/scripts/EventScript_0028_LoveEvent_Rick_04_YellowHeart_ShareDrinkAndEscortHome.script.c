#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0028_LoveEvent_Rick_04_YellowHeart_ShareDrinkAndEscortHome.h"

void EventScript_0028_LoveEvent_Rick_04_YellowHeart_ShareDrinkAndEscortHome(void)
{
    int var_0;
    ChangeMap(MAP_INN_1F, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_RICK, X(184), Y(139), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_ANN, X(236), Y(72), FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(316), Y(80), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(236), Y(120), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(216), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(236), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Ann_WelcomesPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Doug_WelcomesPlayer);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_InvitesPlayerToDrink);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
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
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityPosition(ENTITY_PLAYER, X(184), Y(188), FACING_UP);
    PanCameraTo(X(184), Y(164), CAMERA_MOVE_SPEED_NOMINAL_5_PIXELS_PER_UPDATE);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    WaitFrames(20);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_SharesStories);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_OffersEscortHome);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Rick_04_YellowHeart_ChoiceAcceptEscort, gText_LoveEvent_Rick_04_YellowHeart_ChoiceDeclineEscort);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddMarriageCandidateLove(ENTITY_RICK, 3000);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_ContinuesStoriesBeforeEscort);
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
            FadeOutBGM();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_FARM, X(228), Y(120));
            StopAllSoundSequences();
            if (VarGet(VAR_HOUR) < 20)
            {
                SetGameTime(20, 0);
                StopAllSoundSequences();
            }
            SetGameTime(23, 0);
            PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
            SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_RIGHT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityPosition(ENTITY_RICK, X(252), Y(120), FACING_LEFT);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_EnjoyedWalkHome);
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_SaysGoodNightAfterEscort);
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
            SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
            MoveEntityXTo(ENTITY_RICK, X(316), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
            WaitForEntityMovement(ENTITY_RICK);
            SetEntityFacing(ENTITY_RICK, FACING_UP);
            MoveEntityYTo(ENTITY_RICK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_RICK);
            MoveEntityOffMap(ENTITY_RICK);
            break;
        case CHOICE_OPTION_2:
            AddMarriageCandidateLove(ENTITY_RICK, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_AcceptsEscortDecline);
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Rick_04_YellowHeart_Rick_EncouragesFarmWorkAfterDecline);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_NORTH_SIDE_TOWN, X(632), Y(496));
            SetEntityPosition(ENTITY_PLAYER, X(632), Y(496), FACING_DOWN);
            SetGameTime(22, 30);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            break;
    }
    MarkNpcSpokenTo(ENTITY_RICK);
    MarkNpcSpokenTo(ENTITY_ANN);
    MarkNpcSpokenTo(ENTITY_DOUG);
    VarSet(VAR_RICK_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
