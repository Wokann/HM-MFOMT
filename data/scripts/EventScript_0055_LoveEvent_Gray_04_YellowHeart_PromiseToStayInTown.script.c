#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0055_LoveEvent_Gray_04_YellowHeart_PromiseToStayInTown.h"

void EventScript_0055_LoveEvent_Gray_04_YellowHeart_PromiseToStayInTown(void)
{
    int var_0;
    ChangeMap(MAP_BLACKSMITH, X(120), Y(208));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_GRAY, X(72), Y(144), FACING_UP);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    SetEntityPosition(ENTITY_SAIBARA, X(120), Y(114), FACING_DOWN);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraGreetsPlayer);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    MoveEntityYTo(ENTITY_PLAYER, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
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
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraNoticesPlayerEnjoysGraysCompany);
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraPraisesGraysProgress);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_SAIBARA, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraCallsGray);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_GRAY, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayRespondsAndGreetsPlayer);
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
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraEndsTrainingEarly);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GraySurprisedByEarlyFinish);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraCreditsPlayerForGraysProgress);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_SAIBARA, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_SaibaraAsksPlayerToSpendTimeWithGray);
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
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    SetGameTime(14, 0);
    ChangeMap(MAP_INN_2F, X(232), Y(176));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(232), Y(176), FACING_LEFT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_GRAY, X(208), Y(176), FACING_RIGHT);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayApologizesForSaibarasInterference);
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
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayAsksIfPlayerWillStayInTown);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Gray_04_YellowHeart_ChoicePromiseToStayInTown, gText_LoveEvent_Gray_04_YellowHeart_ChoiceUnsureAboutStaying);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            VarSet(VAR_GRAY_YELLOW_HEART_EVENT_CHOICE, GRAY_YELLOW_HEART_RESPONSE_BELIEVE_HE_WILL_STAY);
            AddMarriageCandidateLove(ENTITY_GRAY, 3000);
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayRelievedPlayerWillStay);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayDiscussesPeopleLeavingTown);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_AFRAID, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayHesitatesToConfess);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GraySaysHeWillStayInTown);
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
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GraySaysGoodbyeAfterPromise);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            VarSet(VAR_GRAY_YELLOW_HEART_EVENT_CHOICE, GRAY_YELLOW_HEART_RESPONSE_EXPRESS_UNCERTAINTY);
            AddMarriageCandidateLove(ENTITY_GRAY, NEG(2000));
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_THINKING, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayWorriesPlayerMayLeave);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GrayWithdrawsQuestion);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
            ShowTalkMessage(gText_LoveEvent_Gray_04_YellowHeart_GraySaysGoodbyeAfterUncertainAnswer);
            CloseTalkWindow();
            break;
    }
    EnableScriptedNpcControl();
    MarkNpcSpokenTo(ENTITY_GRAY);
    SetEntityEventScript(ENTITY_GRAY, EventScript_0056_LoveEvent_Gray_04_YellowHeart_PromiseToStayInTown_FollowupGrayDialogue);
    VarSet(VAR_GRAY_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
