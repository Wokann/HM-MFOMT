#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0733_NPCEvent_Basil_LetterAdvice.h"

void EventScript_0733_NPCEvent_Basil_LetterAdvice(void)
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
    SetEntityPosition(ENTITY_BASIL, X(32), Y(80), FACING_DOWN);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(48), Y(80), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_BASIL, FACING_RIGHT);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_WALK);
    MoveEntityXTo(ENTITY_BASIL, X(56), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(10);
    SetEntityFacing(ENTITY_BASIL, FACING_LEFT);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_WALK);
    MoveEntityXTo(ENTITY_BASIL, X(32), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(10);
    SetEntityFacing(ENTITY_BASIL, FACING_RIGHT);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_WALK);
    MoveEntityXTo(ENTITY_BASIL, X(56), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(10);
    SetEntityFacing(ENTITY_BASIL, FACING_LEFT);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_WALK);
    MoveEntityXTo(ENTITY_BASIL, X(32), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_THINKING, TRUE);
    SetEntityFacing(ENTITY_BASIL, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilPacesWhileWorried);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(80), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(48), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_BASIL, FACING_LEFT);
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_EXCLAMATION, FALSE);
    MoveEntityXTo(ENTITY_BASIL, X(24), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BASIL);
    SetEntityFacing(ENTITY_BASIL, FACING_RIGHT);
    WaitFrames(50);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilGreetsPlayerAndIntroducesDilemma);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilExplainsPoisonMushroomMisreading);
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilExplainsReadersComplaintLetter);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Basil_LetterAdvice_ChoiceExplainTheWritersMistake, gText_NPCEvent_Basil_LetterAdvice_ChoiceRecommendApologizing);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilAgreesToExplainReadersError);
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
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilThanksPlayerAndPreparesReply);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_BASIL, 20);
            VarSet(VAR_BASIL_LETTER_ADVICE_CHOICE, BASIL_LETTER_ADVICE_EXPLAIN_ERROR);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BASIL_AFRAID);
            SetTalkNameplateCharacter(ENTITY_BASIL);
            ShowTalkMessage(gText_NPCEvent_Basil_LetterAdvice_BasilLosesConfidenceAfterApologyAdvice);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_BASIL, NEG(10));
            VarSet(VAR_BASIL_LETTER_ADVICE_CHOICE, BASIL_LETTER_ADVICE_APOLOGIZE);
            break;
    }
    SetEntityFacing(ENTITY_BASIL, FACING_UP);
    MarkNpcSpokenTo(ENTITY_BASIL);
    EnableScriptedNpcControl();
    VarSet(VAR_BASIL_LETTER_ADVICE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_BASIL, EventScript_0734_NPCEvent_Basil_LetterAdvice_FollowupBasilDialogue);
    return;
}
