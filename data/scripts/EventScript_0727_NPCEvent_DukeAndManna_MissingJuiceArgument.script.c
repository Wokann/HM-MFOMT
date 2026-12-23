#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0727_NPCEvent_DukeAndManna_MissingJuiceArgument.h"

void EventScript_0727_NPCEvent_DukeAndManna_MissingJuiceArgument(void)
{
    EnableScriptedNpcControl();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_MANNA, X(88), Y(80), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(108), Y(80), FACING_LEFT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(80), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaAccusesDukeOfDrinkingWineryStock);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_DukeDeniesDrinkingStock);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaRevealsBottlesUnderBed);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_DukeHesitatesWhenConfronted);
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_DukeClaimsHeWasResearchingQuality);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaChallengesResearchExcuse);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_DukeDefendsModerateDrinkingAndResentsMonitoring);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaRecallsPromiseAndAjasDeparture);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_DukeFallsSilent);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaExplainsConcernAndRequestsModeration);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_DukeAgreesToCutBack);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaForgivesDuke);
    CloseTalkWindow();
    PanCameraTo(X(120), Y(208), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    VarSet(VAR_DUKE_AND_MANNA_SECRET_DRINKING_ARGUMENT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_MANNA, EventScript_0729_NPCEvent_DukeAndManna_MissingJuiceArgument_FollowupMannaDialogue);
    SetEntityEventScript(ENTITY_DUKE, EventScript_0728_NPCEvent_DukeAndManna_MissingJuiceArgument_FollowupDukeDialogue);
    return;
}
