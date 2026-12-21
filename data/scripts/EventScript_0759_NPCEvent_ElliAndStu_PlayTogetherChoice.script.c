#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0759_NPCEvent_ElliAndStu_PlayTogetherChoice.h"

void EventScript_0759_NPCEvent_ElliAndStu_PlayTogetherChoice(void)
{
    int var_0;
    ChangeMap(MAP_ELLEN_HOUSE, X(143), Y(114));
    SetEntityPosition(ENTITY_ELLEN, X(128), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_STU, X(128), Y(118), FACING_UP);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(154), Y(96), FACING_LEFT);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(128), Y(260), FACING_UP);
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
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuCallsForGrandmother);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_EllenAnswersStu);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuAsksEllenToReadStory);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_EllenAgreesToReadStory);
    CloseTalkWindow();
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(138), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliGreetsPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_STU, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuGreetsPlayerAsOlderSibling);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_EllenExplainsStuLooksUpToPlayerAsOlderSibling);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuInvitesPlayerToPlay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliSaysPlayerMayBeBusy);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuPleadsWithPlayerToPlay);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ChoicePlayWithStu, gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ChoiceTooBusy);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliConfirmsPlayerDoesNotMind);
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
            SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuCelebratesAcceptance);
            CloseTalkWindow();
            WaitFrames(30);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            WaitFrames(30);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            WaitFrames(30);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SWEAT);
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
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuAsksToKeepPlaying);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliEndsPlaytime);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_STU, FACING_UP);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuReluctantlyAgrees);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_EllenPromptsStuToThankPlayer);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_STU, FACING_DOWN);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuThanksPlayer);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliThanksPlayerForHelpingWithStu);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLEN);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_EllenInvitesPlayerBack);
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
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            AddNpcFriendship(ENTITY_STU, 20);
            AddNpcFriendship(ENTITY_ELLI, 20);
            AddNpcFriendship(ENTITY_ELLEN, 20);
            SetGameTime(19, 0);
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
            break;
        case CHOICE_OPTION_2:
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
            SetTalkPortrait(TALK_PORTRAIT_STU_CRYING);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuCriesAfterRefusal);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_AFRAID, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliReassuresStuAfterRefusal);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_STU_CRYING);
            SetTalkNameplateCharacter(ENTITY_STU);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_StuAcceptsRefusal);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliOffersStuTreatAndTakesHimHome);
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
            SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_ElliAndStu_PlayTogetherChoice_ElliApologizesToPlayer);
            CloseTalkWindow();
            WaitFrames(30);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            AddNpcFriendship(ENTITY_STU, NEG(10));
            AddNpcFriendship(ENTITY_ELLI, NEG(10));
            AddNpcFriendship(ENTITY_ELLEN, NEG(10));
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
            break;
    }
    VarSet(VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    MarkNpcSpokenTo(ENTITY_STU);
    MarkNpcSpokenTo(ENTITY_ELLI);
    MarkNpcSpokenTo(ENTITY_ELLEN);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
