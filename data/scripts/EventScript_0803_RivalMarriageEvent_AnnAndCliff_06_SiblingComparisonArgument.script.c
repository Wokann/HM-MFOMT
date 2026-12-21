#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0803_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument.h"

void EventScript_0803_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument(void)
{
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_ANN, X(124), Y(192), FACING_LEFT);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_CLIFF, X(104), Y(192), FACING_RIGHT);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(114), Y(192), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_CliffCriticizesAnnForNotActingFeminine);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_AnnDefendsHerPersonality);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_CliffComparesAnnToHisSister);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ANN, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_AnnObjectsToComparisonAndQuestionsCliffsLove);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_CliffSaysHePaysAttentionToAnn);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_AnnSaysLoveMeansAcceptingHerAsSheIs);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_AnnDemandsCliffStopComparingHerToHisSister);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_CliffApologizesForHurtingAnn);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_AnnApologizesForOverreacting);
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_AnnPromisesToTryActingMoreFeminine);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_06_SiblingComparisonArgument_CliffAcceptsAnnPromise);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ANN, FACING_UP);
    SetEntityFacing(ENTITY_CLIFF, FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WALK);
    MoveEntityYTo(ENTITY_ANN, Y(72), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_CLIFF, Y(72), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    MoveEntityOffMap(ENTITY_ANN);
    MoveEntityOffMap(ENTITY_CLIFF);
    PanCameraTo(X(184), Y(320), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
