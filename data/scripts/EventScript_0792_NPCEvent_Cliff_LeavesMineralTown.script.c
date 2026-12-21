#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0792_NPCEvent_Cliff_LeavesMineralTown.h"

void EventScript_0792_NPCEvent_Cliff_LeavesMineralTown(void)
{
    ChangeMap(MAP_MINERAL_BEACH, X(211), Y(164));
    SetEntityPosition(ENTITY_CLIFF, X(241), Y(138), FACING_DOWN);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(241), Y(168), FACING_UP);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_DougAsksCliffToStay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_CliffThanksDougButSaysHeMustLeave);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_DougSaysLikingTownIsNoReasonToLeave);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_CliffAsksDougToThankEveryone);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_DougSaysAnnWillMissCliff);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_CliffSaysGoodbyeAndLeaves);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CLIFF, FACING_RIGHT);
    SetEntityFacing(ENTITY_DOUG, FACING_RIGHT);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WALK);
    MoveEntityXTo(ENTITY_CLIFF, X(289), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CLIFF);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_DougWishesCliffGoodLuck);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_CliffThanksDougAndTownBeforeDeparture);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_NPCEvent_Cliff_LeavesMineralTown_DougInvitesCliffToReturnAnytime);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityFacing(ENTITY_CLIFF, FACING_RIGHT);
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_WALK);
    MoveEntityXTo(ENTITY_CLIFF, X(385), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CLIFF);
    MoveEntityOffMap(ENTITY_CLIFF);
    SetEntityFacing(ENTITY_DOUG, FACING_DOWN);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_WALK);
    MoveEntityYTo(ENTITY_DOUG, Y(307), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DOUG);
    MoveEntityOffMap(ENTITY_DOUG);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_MINERAL_BEACH, X(24), Y(280));
    SetEntityPosition(ENTITY_PLAYER, X(24), Y(280), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    VarSet(VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
