#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0043_LoveEvent_Cliff_03_BlueHeart_DiscussWineryWorkAndReceiveFlowerDecoration.h"

void EventScript_0043_LoveEvent_Cliff_03_BlueHeart_DiscussWineryWorkAndReceiveFlowerDecoration(void)
{
    int var_0, var_1;
    ChangeMap(MAP_NORTH_SIDE_TOWN, X(112), Y(536));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_CLIFF, X(380), Y(458), FACING_DOWN);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(380), Y(482), FACING_UP);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    PanCameraTo(X(380), Y(458), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    if (GetEntityMapId(ENTITY_GRAY) == MAP_NORTH_SIDE_TOWN)
    {
        MoveEntityOffMap(ENTITY_GRAY);
    }
    if (GetEntityMapId(ENTITY_SAIBARA) == MAP_NORTH_SIDE_TOWN)
    {
        MoveEntityOffMap(ENTITY_SAIBARA);
    }
    if (GetEntityMapId(ENTITY_RICK) == MAP_NORTH_SIDE_TOWN)
    {
        MoveEntityOffMap(ENTITY_RICK);
    }
    if (GetEntityMapId(ENTITY_MANNA) == MAP_NORTH_SIDE_TOWN)
    {
        MoveEntityOffMap(ENTITY_MANNA);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitForCameraMovement();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_DukeThanksCliffForWork);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffSaysHeIsFine);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_DukeMentionsMannasConcern);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffReassuresDuke);
    CloseTalkWindow();
    SetEntityPosition(ENTITY_PLAYER, X(260), Y(536), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    MoveEntityXTo(ENTITY_PLAYER, X(304), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_DukeGreetsPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(256), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(482), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(356), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityFacing(ENTITY_DUKE, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_DukeAsksPlayerToHelpCliff);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffObjectsToPlayerHelping);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_DukeDismissesCliffsConcern);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffInsistsWorkIsHisResponsibility);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_DukePromptsCliffToThankPlayer);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffAgreesToAcceptHelp);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    SetGameTime(VarGet(VAR_HOUR) + 1, VarGet(VAR_MINUTE));
    ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(232), Y(252));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(220), Y(252), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_CLIFF, X(244), Y(252), FACING_UP);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffApologizesForDukesPressure);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffThanksPlayerForHelping);
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffDiscussesWineryWork);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffAsksIfPlayerLikesWineryWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Cliff_03_BlueHeart_ChoiceEnjoyWineryWork, gText_LoveEvent_Cliff_03_BlueHeart_ChoiceDislikeWineryWork);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            var_1 = 1;
            AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
            AddNpcFriendship(ENTITY_DUKE, 20);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffSharesGrowingFondnessForWork);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            var_1 = 2;
            AddMarriageCandidateLove(ENTITY_CLIFF, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffAcceptsDifferentOpinion);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffSuggestsReturningHome);
    CloseTalkWindow();
    if (var_1 == 1)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        ShowTalkHeartIndicator(ENTITY_CLIFF);
        ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffOffersFlowerDecoration);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_HAND_OVER_ITEM);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldArticle(ITEM_ARTICLE_CLIFFS_NECKLACE);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_LoveEvent_Cliff_03_BlueHeart_CliffSaysGoodbye);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
    MoveEntityYTo(ENTITY_CLIFF, Y(408), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WALK);
    WaitForEntityMovement(ENTITY_CLIFF);
    MoveEntityOffMap(ENTITY_CLIFF);
    PanCameraTo(X(220), Y(252), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    MarkNpcSpokenTo(ENTITY_CLIFF);
    MarkNpcSpokenTo(ENTITY_DUKE);
    VarSet(VAR_CLIFF_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    RefreshAllNpcSchedules();
}
