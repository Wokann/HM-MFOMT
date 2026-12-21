#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1000_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement.h"

void EventScript_1000_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement(void)
{
    ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(237), Y(276));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    SetEntityPosition(ENTITY_MARY, X(224), Y(406), FACING_UP);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityPosition(ENTITY_GRAY, X(255), Y(406), FACING_UP);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_WALK);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_WALK);
    MoveEntityYTo(ENTITY_MARY, Y(284), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_GRAY, Y(284), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MARY);
    WaitForEntityMovement(ENTITY_GRAY);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_MARY, FACING_RIGHT);
    SetEntityFacing(ENTITY_GRAY, FACING_LEFT);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayPraisesMarysNovel);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryIsGladGrayEnjoyedNovel);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MARY, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GraySaysMaryWillImproveWithPractice);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayComparesHisLackOfProgress);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryAsksWhatTroublesGray);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_THINKING, FALSE);
    ShowEntityEmote(ENTITY_MARY, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayDoubtsHisBlacksmithingTalent);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MARY, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryRejectsGraysSelfDoubt);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayAsksWhySheDisagrees);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryAsksWhetherGrayLovesBlacksmithing);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayTentativelySaysYes);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryPressesGrayForHonestAnswer);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryExplainsLovingCraftIsEssentialToMastery);
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryAdmitsHerOwnNovelIsNotYetMasterful);
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MarySaysSheWorksHardToBecomeARealNovelist);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayBeginsToUnderstandMarysAdvice);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MaryEncouragesGrayToImproveThroughLoveOfBlacksmithing);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_GRAY, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_MarySuggestsReturningToTown);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_RivalEvent_MaryAndGray_03_GreenHeart_SummitEncouragement_GrayAgreesToReturn);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MARY, FACING_DOWN);
    SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_WALK);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_WALK);
    MoveEntityYTo(ENTITY_MARY, Y(406), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_GRAY, Y(406), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MARY);
    WaitForEntityMovement(ENTITY_GRAY);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    MoveEntityOffMap(ENTITY_MARY);
    MoveEntityOffMap(ENTITY_GRAY);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_COMPLETED);
    ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(236), Y(411));
    SetEntityPosition(ENTITY_PLAYER, X(236), Y(500), FACING_UP);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(464), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    return;
}
