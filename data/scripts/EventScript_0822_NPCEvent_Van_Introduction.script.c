#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0822_NPCEvent_Van_Introduction.h"

void EventScript_0822_NPCEvent_Van_Introduction(void)
{
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_VAN, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_VAN, ANIMATION_VAN_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_VAN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_VAN);
    ShowTalkMessage(gText_NPCEvent_Van_Introduction_VanIntroducesWednesdayTravelingShopAtInn);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_VAN, FACING_RIGHT);
    SetEntityAnimation(ENTITY_VAN, ANIMATION_VAN_WALK);
    MoveEntityXTo(ENTITY_VAN, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_VAN);
    SetEntityFacing(ENTITY_VAN, FACING_UP);
    MoveEntityYTo(ENTITY_VAN, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_VAN);
    MoveEntityOffMap(ENTITY_VAN);
    MarkNpcSpokenTo(ENTITY_VAN);
    VarSet(VAR_VAN_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
