#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0725_NPCEvent_Duke_GrapeHarvestInvitation.h"

void EventScript_0725_NPCEvent_Duke_GrapeHarvestInvitation(void)
{
    int var_0;
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_DUKE, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_Duke_GrapeHarvestInvitation_DukeInvitesPlayerToGrapeHarvest);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Duke_GrapeHarvestInvitation_ChoiceAcceptHelp, gText_NPCEvent_Duke_GrapeHarvestInvitation_ChoiceDeclineHelp);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_Duke_GrapeHarvestInvitation_DukeSchedulesTenAmPaidWork);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
            SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_WALK);
            MoveEntityXTo(ENTITY_DUKE, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_DUKE);
            SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
            WaitFrames(30);
            SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
            SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_Duke_GrapeHarvestInvitation_DukeAsksPlayerToInviteAnotherWorker);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_WALK);
            SetEntityFacing(ENTITY_DUKE, FACING_UP);
            MoveEntityYTo(ENTITY_DUKE, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_DUKE);
            MoveEntityOffMap(ENTITY_DUKE);
            AddNpcFriendship(ENTITY_DUKE, 20);
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_NPCEvent_Duke_GrapeHarvestInvitation_DukeAcceptsDeclineAndStillRequestsRecruitment);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
            SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_WALK);
            MoveEntityXTo(ENTITY_DUKE, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_DUKE);
            SetEntityFacing(ENTITY_DUKE, FACING_UP);
            MoveEntityYTo(ENTITY_DUKE, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_DUKE);
            MoveEntityOffMap(ENTITY_DUKE);
            AddNpcFriendship(ENTITY_DUKE, NEG(10));
            break;
    }
    VarSet(VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    MarkNpcSpokenTo(ENTITY_DUKE);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
}
