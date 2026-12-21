#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0044_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery.h"

void EventScript_0044_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery(void)
{
    int var_0;
    ChangeMap(MAP_AJA_WINERY_1F, X(100), Y(80));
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
    SetEntityPosition(ENTITY_DUKE, X(64), Y(80), FACING_LEFT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(40), Y(80), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeWondersAboutCliffAndPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaTellsDukeNotToInterfere);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeQuestionsMannasConcernForCliff);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaDefendsHerConcernForCliff);
    CloseTalkWindow();
    MoveEntityYTo(ENTITY_PLAYER, Y(144), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_EXCLAMATION, FALSE);
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    MoveEntityXTo(ENTITY_PLAYER, X(100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
    SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(80), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeGreetsPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaGreetsPlayer);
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
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeIntroducesQuestionAboutCliff);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaTriesToStopDuke);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeInsistsOnAskingPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaReactsToDuke);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeAsksAboutCliffsFault);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Cliff_04_YellowHeart_ChoiceSayCliffOverthinks, gText_LoveEvent_Cliff_04_YellowHeart_ChoiceSayCliffHasNoFaults);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_CLIFF, 3000);
            AddNpcFriendship(ENTITY_DUKE, 20);
            AddNpcFriendship(ENTITY_MANNA, 20);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeApprovesPlayersInsight);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaAgreesCliffOverthinks);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeExplainsKnowingStrengthsAndFaults);
            CloseTalkWindow();
            SetEntityPosition(ENTITY_CLIFF, X(120), Y(188), FACING_UP);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WALK);
            MoveEntityYTo(ENTITY_CLIFF, Y(144), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CLIFF);
            SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
            ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_EXCLAMATION, FALSE);
            ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_EXCLAMATION, FALSE);
            MoveEntityXTo(ENTITY_CLIFF, X(64), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CLIFF);
            SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
            SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
            SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
            SetEntityFacing(ENTITY_CLIFF, FACING_UP);
            MoveEntityYTo(ENTITY_CLIFF, Y(124), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CLIFF);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_CliffFinishesWorkAndGreetsPlayer);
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
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukePraisesCliffsWork);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_CliffSurprisedByPraise);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaConfirmsPraise);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeSendsCliffWithPlayer);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_CliffInvitesPlayerToLeaveTogether);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
            ChangeMap(MAP_FARM, X(228), Y(120));
            StopAllSoundSequences();
            if (VarGet(VAR_HOUR) < 20)
            {
                SetGameTime(20, 0);
                StopAllSoundSequences();
            }
            SetGameTime(21, 0);
            PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
            SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_RIGHT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityPosition(ENTITY_CLIFF, X(252), Y(120), FACING_LEFT);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_CliffThanksPlayerForDinner);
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
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_CliffSaysGoodbyeAfterDinner);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CLIFF, FACING_RIGHT);
            MoveEntityXTo(ENTITY_CLIFF, X(316), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WALK);
            WaitForEntityMovement(ENTITY_CLIFF);
            SetEntityFacing(ENTITY_CLIFF, FACING_UP);
            MoveEntityYTo(ENTITY_CLIFF, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CLIFF);
            MoveEntityOffMap(ENTITY_CLIFF);
            MarkNpcSpokenTo(ENTITY_CLIFF);
            break;
        case CHOICE_OPTION_2:
            AddNpcFriendship(ENTITY_DUKE, NEG(10));
            AddNpcFriendship(ENTITY_MANNA, NEG(10));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeQuestionsHisAssumption);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_MANNA, FACING_LEFT);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaCorrectsDukesAssumption);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaExplainsDougsSuspicion);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DukeAdmitsMistakingTheirRelationship);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_MannaApologizesForDuke);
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
            SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
            MoveEntityYTo(ENTITY_PLAYER, Y(180), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            WaitFrames(60);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
            ChangeMap(MAP_NORTH_SIDE_TOWN, X(232), Y(488));
            SetEntityPosition(ENTITY_PLAYER, X(232), Y(488), FACING_DOWN);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            }
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            break;
    }
    MarkNpcSpokenTo(ENTITY_MANNA);
    MarkNpcSpokenTo(ENTITY_DUKE);
    VarSet(VAR_CLIFF_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
