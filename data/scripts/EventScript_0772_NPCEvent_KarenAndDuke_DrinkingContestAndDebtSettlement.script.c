#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0772_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement.h"

void EventScript_0772_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement(void)
{
    int var_0;
    ChangeMap(MAP_INN_1F, X(277), Y(129));
    SetEntityPosition(ENTITY_KAREN, X(308), Y(121), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(329), Y(121), FACING_LEFT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(315), Y(80), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(145), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenGreetsPlayerAsJudgeArrives);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenExplainsDukesSupermarketDebtAndContest);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeExplainsWagerToSettleDebt);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenAsksPlayerToJudgeContest);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_ChoiceRefuseJudging, gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_ChoiceAcceptJudging);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            WaitFrames(30);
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
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenObjectsToRefusalAndInvitesPlayerToWatch);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
            SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenStartsContestAfterRefusal);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_SharedKarenStartsContestAfterEitherChoice);
#endif
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeAcceptsContestAfterRefusal);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_SharedDukeAcceptsContestAfterEitherChoice);
#endif
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_KAREN, NEG(10));
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            WaitFrames(30);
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
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenThanksPlayerForAcceptingToJudge);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
            SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAREN);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenStartsContestAfterAcceptance);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_SharedKarenStartsContestAfterEitherChoice);
#endif
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeAcceptsContestAfterAcceptance);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_SharedDukeAcceptsContestAfterEitherChoice);
#endif
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_KAREN, 20);
            break;
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_COLLAPSED);
    WaitFrames(60 * 2);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenDrunkenlyDeclaresVictory);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_KarenLeavesAndRemindsDukeToPayDebt);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(277), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    WaitFrames(30);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_KAREN, Y(157), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_KAREN, Y(194), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
    WaitFrames(30);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(230), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    WaitFrames(30);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(185), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    WaitFrames(30);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    WaitFrames(30);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_KAREN, Y(283), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_KAREN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DougAsksPlayerToEscortDukeHome);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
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
    SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DougThanksPlayerForHelping);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_AJA_WINERY_1F, X(119), Y(168));
    SetEntityPosition(ENTITY_MANNA, X(156), Y(132), FACING_LEFT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(134), Y(132), FACING_RIGHT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(119), Y(168), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeDrunkenlyThanksPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeGroansAtHome);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaCallsToDuke);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeWakesConfused);
    CloseTalkWindow();
    WaitFrames(60);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaScoldsDuke);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeComplainsOfHeadache);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaSaysPlayerReportedDrinkingContest);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeAsksWhetherHeWon);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaSaysDukeLost);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeAdmitsKarensDrinkingStrength);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaRemindsDukeHeMustPayDebt);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeRemembersTheWager);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaAsksWhatDukeBought);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeAvoidsAnswering);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaSaysSheWillPayDebt);
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaSaysDebtWillComeFromDukesAllowance);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeReluctantlyAgrees);
    CloseTalkWindow();
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaOrdersDukeToThankPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeThanksAndApologizesToPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaApologizesForDukesBehavior);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_DukeObjectsToBeingCalledAnIdiot);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_MANNA, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_MannaRetortsAboutDukesFoolishness);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_KarenAndDuke_DrinkingContestAndDebtSettlement_PlayerLeavesBeforeDukeAndMannasArgument);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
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
    SetGameTime(23, 0);
    VarSet(VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MarkNpcSpokenTo(ENTITY_KAREN);
    MarkNpcSpokenTo(ENTITY_DOUG);
    MarkNpcSpokenTo(ENTITY_DUKE);
    MarkNpcSpokenTo(ENTITY_MANNA);
}
