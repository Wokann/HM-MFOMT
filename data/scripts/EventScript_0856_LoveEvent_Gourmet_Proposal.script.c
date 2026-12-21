#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0856_LoveEvent_Gourmet_Proposal.h"

void EventScript_0856_LoveEvent_Gourmet_Proposal(void)
{
    ChangeMap(MAP_FARMHOUSE, X(331), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(331), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_GOURMET, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkHeartIndicator(ENTITY_GOURMET);
    ShowTalkMessage(gText_LoveEvent_Gourmet_Proposal_ApprovesFarmhouseAsProposalLocation);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
    ShowPlayerHoldingTool(ITEM_TOOL_BLUE_FEATHER);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkHeartIndicator(ENTITY_GOURMET);
    ShowTalkMessage(gText_LoveEvent_Gourmet_Proposal_AcceptsProposal);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkHeartIndicator(ENTITY_GOURMET);
    ShowTalkMessage(gText_LoveEvent_Gourmet_Proposal_ReturnsToWorkAfterAcceptingProposal);
    CloseTalkWindow();
    ClearPlayerHeldTool();
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    MoveEntityYTo(ENTITY_GOURMET, Y(250), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOURMET);
    MoveEntityOffMap(ENTITY_GOURMET);
    MarkNpcSpokenTo(ENTITY_GOURMET);
    VarSet(VAR_GOURMET_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
