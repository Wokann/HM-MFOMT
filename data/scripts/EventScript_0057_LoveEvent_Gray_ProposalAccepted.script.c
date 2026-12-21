#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0057_LoveEvent_Gray_ProposalAccepted.h"

void EventScript_0057_LoveEvent_Gray_ProposalAccepted(void)
{
    ChangeMap(MAP_FARMHOUSE, X(331), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(331), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_GRAY, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_Proposal_GraySuggestsTalkingPrivately);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
    ShowPlayerHoldingTool(ITEM_TOOL_BLUE_FEATHER);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_Proposal_GrayAcceptsProposalInDisbelief);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_Proposal_GrayLeavesToTellSaibara);
    CloseTalkWindow();
    ClearPlayerHeldTool();
    SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_WALK);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    MoveEntityYTo(ENTITY_GRAY, Y(250), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GRAY);
    MoveEntityOffMap(ENTITY_GRAY);
    MarkNpcSpokenTo(ENTITY_GRAY);
    VarSet(VAR_GRAY_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
