#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0750_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue.h"

void EventScript_0750_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue(void)
{
    SetEntityPosition(ENTITY_HARRIS, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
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
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue_HarrisReturnsLateAtNight);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue_HarrisExplainsConfessionLetterAndReply);
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue_HarrisRevealsAjaHasBoyfriend);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue_HarrisThanksPlayerForHelpingHimMoveOn);
    CloseTalkWindow();
    AddNpcFriendship(ENTITY_HARRIS, 20);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_WALK);
    SetEntityFacing(ENTITY_HARRIS, FACING_RIGHT);
    MoveEntityXTo(ENTITY_HARRIS, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_HARRIS);
    SetEntityFacing(ENTITY_HARRIS, FACING_UP);
    MoveEntityYTo(ENTITY_HARRIS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_HARRIS);
    MoveEntityOffMap(ENTITY_HARRIS);
    VarSet(VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    MarkNpcSpokenTo(ENTITY_HARRIS);
}
