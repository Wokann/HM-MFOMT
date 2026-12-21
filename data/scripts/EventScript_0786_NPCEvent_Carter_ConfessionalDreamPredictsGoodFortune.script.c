#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0786_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune.h"

void EventScript_0786_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune(void)
{
    ChangeMap(MAP_CHURCH, X(183), Y(125));
    SetEntityPosition(ENTITY_CARTER, X(183), Y(103), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_ZACK, X(161), Y(243), FACING_UP);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(183), Y(243), FACING_UP);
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
    MoveEntityYTo(ENTITY_PLAYER, Y(125), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterAsksPlayerToHearAboutDream);
    CloseTalkWindow();
    WaitFrames(30);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterDescribesHearingVoiceWhileDozingInConfessional);
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterSaysVoicePredictedGoodFortune);
    CloseTalkWindow();
    WaitFrames(60 * 2);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_ZackCallsForCarter);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    MoveEntityYTo(ENTITY_ZACK, Y(103), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityFacing(ENTITY_ZACK, FACING_RIGHT);
    WaitFrames(30);
    SetEntityFacing(ENTITY_CARTER, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterAsksWhyZackCameLate);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_ZackSaysCartersWantedItemWasFound);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CARTER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterReactsToItemBeingFound);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_ZackExplainsDifficultyFindingItem);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CARTER, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterThanksZack);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_ZackAsksCarterToCollectItem);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
    MoveEntityYTo(ENTITY_ZACK, Y(243), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    MoveEntityOffMap(ENTITY_ZACK);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_CarterCreditsDreamForGoodFortune);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_CARTER);
    EnableScriptedNpcControl();
    VarSet(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_CARTER, EventScript_0787_NPCEvent_Carter_ConfessionalDreamPredictsGoodFortune_FollowupCarterDialogue);
}
