#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0813_NPCEvent_Zack_VisitsSickLillia.h"

void EventScript_0813_NPCEvent_Zack_VisitsSickLillia(void)
{
    EnableScriptedNpcControl();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_LILLIA, X(216), Y(160), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_ZACK, X(176), Y(160), FACING_RIGHT);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(160), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(160), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaAsksWhyZackIsVisiting);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackClaimsHeWasPassingBy);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackAsksAboutLilliasHealth);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaSaysSheHasBeenWell);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackExpressesRelief);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackAdmitsHerIllnessKeepsHimAwake);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaThanksZackForCaring);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ZACK, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackThanksLilliaForRecognizingHisConcern);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaPromisesToRecoverForZack);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ZACK, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackHesitates);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_LILLIA, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaAsksWhatIsWrong);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackUrgesLilliaToRecover);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaPromisesToDoHerBest);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackSaysGoodbye);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_LilliaTellsZackToTakeCare);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ZACK, FACING_LEFT);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    MoveEntityXTo(ENTITY_ZACK, X(140), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_ZackGreetsPlayerWhileLeaving);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    MoveEntityYTo(ENTITY_ZACK, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_LEFT);
    MoveEntityXTo(ENTITY_ZACK, X(128), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
    MoveEntityYTo(ENTITY_ZACK, Y(240), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    MoveEntityOffMap(ENTITY_ZACK);
    MarkNpcSpokenTo(ENTITY_ZACK);
    EnableScriptedNpcControl();
    VarSet(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_0814_NPCEvent_Zack_VisitsSickLillia_FollowupLilliaDialogue);
    return;
}
