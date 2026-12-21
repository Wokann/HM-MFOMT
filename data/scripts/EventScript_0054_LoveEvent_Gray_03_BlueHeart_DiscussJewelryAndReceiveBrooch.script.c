#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0054_LoveEvent_Gray_03_BlueHeart_DiscussJewelryAndReceiveBrooch.h"

void EventScript_0054_LoveEvent_Gray_03_BlueHeart_DiscussJewelryAndReceiveBrooch(void)
{
    int var_0, var_1;
    ChangeMap(MAP_FARM, X(228), Y(120));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_GRAY, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayGreetsPlayer);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayMentionsSaibarasScolding);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayAsksIfPlayerLikesJewelry);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Gray_03_BlueHeart_ChoiceLikeJewelryALittle, gText_LoveEvent_Gray_03_BlueHeart_ChoiceDislikeJewelry);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_GRAY, 3000);
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayUnderstandsModerateInterest);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayClarifiesJewelryQuestion);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_AFRAID, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayWorriesHeUpsetPlayer);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayRelievedPlayerIsNotUpset);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayIntroducesHandmadeGift);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_GESTURE);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            SetPlayerHeldArticle(ITEM_ARTICLE_GRAYS_BROOCH);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayOffersBrooch);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_AFRAID, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayExplainsHeMadeBrooch);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayExplainsReasonForQuestion);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayHopesPlayerLikesBrooch);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            var_1 = 1;
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_GRAY, NEG(2000));
            ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_THINKING, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_03_BlueHeart_GrayWithdrawsGiftAfterRejection);
            CloseTalkWindow();
            break;
    }
    SetEntityFacing(ENTITY_GRAY, FACING_RIGHT);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_WALK);
    MoveEntityXTo(ENTITY_GRAY, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GRAY);
    SetEntityFacing(ENTITY_GRAY, FACING_UP);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityYTo(ENTITY_GRAY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GRAY);
    MoveEntityOffMap(ENTITY_GRAY);
    if (var_1 == 1)
    {
        ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
        WaitFrames(60);
    }
    MarkNpcSpokenTo(ENTITY_GRAY);
    VarSet(VAR_GRAY_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
