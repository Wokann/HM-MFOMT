#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0795_NPCEvent_DougAndDuke_ArgumentChoice.h"

void EventScript_0795_NPCEvent_DougAndDuke_ArgumentChoice(void)
{
    int var_0;
    EnableScriptedNpcControl();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_DOUG, X(174), Y(136), FACING_RIGHT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(194), Y(136), FACING_LEFT);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_ANN, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityPosition(ENTITY_THOMAS, X(80), Y(224), FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_HARRIS, X(16), Y(184), FACING_RIGHT);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_DOUG, ENTITY_EMOTE_ANGRY, TRUE);
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_ANGRY, TRUE);
    ShowEntityEmote(ENTITY_ANN, ENTITY_EMOTE_THINKING, TRUE);
    PanCameraTo(X(184), Y(128), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    MoveEntityYTo(ENTITY_PLAYER, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_AnnPleadsWithDougAndDukeToStop);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DougTellsAnnToStayOut);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DukeTellsAnnNotToIntervene);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(196), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_HOLDING_ITEM);
    }
    MoveEntityXTo(ENTITY_PLAYER, X(136), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(120), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    HideEntityEmote(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_AnnAsksPlayerToStopFight);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_DougAndDuke_ArgumentChoice_ChoiceInterveneToStopFight, gText_NPCEvent_DougAndDuke_ArgumentChoice_ChoiceDoNotIntervene);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_AnnThanksPlayerForIntervening);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_ANN, FACING_RIGHT);
            MoveEntityXTo(ENTITY_ANN, X(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_HOLDING_ITEM);
            }
            MoveEntityXTo(ENTITY_PLAYER, X(184), ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
            SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
            SetEntityFacing(ENTITY_ANN, FACING_DOWN);
            MoveEntityYTo(ENTITY_PLAYER, Y(128), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            MoveEntityXTo(ENTITY_DOUG, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            MoveEntityXTo(ENTITY_DUKE, X(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
            SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DougTellsPlayerFightIsNoneOfTheirBusiness);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DukeOrdersPlayerOutOfWay);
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
            SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DougAsksWhatFightWasAbout);
            HideEntityEmote(ENTITY_DOUG);
            HideEntityEmote(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DukeTriesToRecallCause);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_DOUG, ENTITY_EMOTE_QUESTION, FALSE);
            ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_QUESTION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DougCannotRememberCause);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DukeCannotRememberWhyHeWasAngry);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_AnnScoldsDougAndDukeForForgettingCause);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DOUG);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DougApologizesAndPromisesToStopFighting);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_DukeConfirmsFightEnded);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_AnnThanksPlayerAndPromisesToWatchDoug);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(30);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            }
            AddNpcFriendship(ENTITY_ANN, 20);
            AddNpcFriendship(ENTITY_THOMAS, 20);
            AddNpcFriendship(ENTITY_HARRIS, 20);
            AddNpcFriendship(ENTITY_DOUG, 20);
            AddNpcFriendship(ENTITY_DUKE, 20);
            VarSet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE, DOUG_DUKE_ARGUMENT_STOP_FIGHT);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowTalkMessage(gText_NPCEvent_DougAndDuke_ArgumentChoice_AnnRebukesPlayerForRefusingHelp);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_ANN, FACING_DOWN);
            HideEntityEmote(ENTITY_DOUG);
            HideEntityEmote(ENTITY_DUKE);
            AddNpcFriendship(ENTITY_ANN, NEG(10));
            AddNpcFriendship(ENTITY_THOMAS, NEG(10));
            AddNpcFriendship(ENTITY_HARRIS, NEG(10));
            AddNpcFriendship(ENTITY_DOUG, NEG(10));
            AddNpcFriendship(ENTITY_DUKE, NEG(10));
            VarSet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE, DOUG_DUKE_ARGUMENT_DO_NOT_INTERVENE);
            break;
    }
    MarkNpcSpokenTo(ENTITY_ANN);
    MarkNpcSpokenTo(ENTITY_DOUG);
    MarkNpcSpokenTo(ENTITY_DUKE);
    if (VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE) == DOUG_DUKE_ARGUMENT_STOP_FIGHT)
    {
        PanCameraTo(X(184), Y(128), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    }
    else
    {
        PanCameraTo(X(136), Y(120), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    }
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    VarSet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_ANN, EventScript_0797_NPCEvent_DougAndDuke_Argument_FollowupAnnDialogue);
    SetEntityEventScript(ENTITY_DOUG, EventScript_0796_NPCEvent_DougAndDuke_Argument_FollowupDougDialogue);
    SetEntityEventScript(ENTITY_DUKE, EventScript_0799_NPCEvent_DougAndDuke_Argument_FollowupDukeDialogue);
    SetEntityEventScript(ENTITY_THOMAS, EventScript_0798_NPCEvent_DougAndDuke_Argument_FollowupThomasDialogue);
    SetEntityEventScript(ENTITY_HARRIS, EventScript_0800_NPCEvent_DougAndDuke_Argument_FollowupHarrisDialogue);
    return;
}
