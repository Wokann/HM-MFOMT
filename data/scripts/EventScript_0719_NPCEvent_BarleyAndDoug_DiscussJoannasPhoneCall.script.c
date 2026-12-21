#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0719_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall.h"

void EventScript_0719_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall(void)
{
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_DOUG, X(316), Y(80), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityYTo(ENTITY_PLAYER, Y(248), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BARLEY, X(184), Y(336), FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    MoveEntityYTo(ENTITY_BARLEY, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
    MoveEntityXTo(ENTITY_BARLEY, X(208), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_UP);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityYTo(ENTITY_BARLEY, Y(196), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
    MoveEntityXTo(ENTITY_BARLEY, X(336), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    PanCameraTo(X(336), Y(120), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    SetEntityFacing(ENTITY_BARLEY, FACING_UP);
    MoveEntityYTo(ENTITY_BARLEY, Y(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyGreetsJoannaOnPhone);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_BARLEY, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(120);
    ShowEntityEmote(ENTITY_BARLEY, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(120);
    ShowEntityEmote(ENTITY_BARLEY, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    WaitFrames(60);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    ShowEntityEmote(ENTITY_BARLEY, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyAcknowledgesJoannaWillNotReturn);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    MoveEntityXTo(ENTITY_BARLEY, X(316), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_DougAsksWhetherCallerWasJoanna);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyExplainsMayWaitsForJoanna);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_DougSuggestsJoannaHasReasons);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyQuestionsPriorityOverDaughter);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_DougRecallsJoannaLeavingMayWithBarley);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyExplainsJoannaHandlesProblemsAlone);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_BARLEY, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_ANGRY);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyCondemnsJoannaForAbandoningMayWithoutExplanation);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DOUG, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_DougNotesMayStillNeedsMother);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyQuestionsJoannasUnfinishedBusiness);
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    ShowTalkMessage(gText_NPCEvent_BarleyAndDoug_DiscussJoannasPhoneCall_BarleyPlansToCookMaysFavoriteAndLeaves);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    MoveEntityXTo(ENTITY_BARLEY, X(240), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
    MoveEntityYTo(ENTITY_BARLEY, Y(224), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    MoveEntityOffMap(ENTITY_BARLEY);
    WaitFrames(100);
    PanCameraTo(X(184), Y(248), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
