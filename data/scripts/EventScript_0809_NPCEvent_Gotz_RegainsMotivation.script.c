#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0809_NPCEvent_Gotz_RegainsMotivation.h"

void EventScript_0809_NPCEvent_Gotz_RegainsMotivation(void)
{
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_GOTZ, X(120), Y(80), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(100), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_NPCEvent_Gotz_RegainsMotivation_GotzGreetsPlayer);
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Gotz_RegainsMotivation_GotzAnnouncesReturnToWork);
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
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_NPCEvent_Gotz_RegainsMotivation_GotzOffersToHandleExpansion);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_GOTZ, FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_WALK);
    MoveEntityXTo(ENTITY_GOTZ, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOTZ);
    SetEntityFacing(ENTITY_GOTZ, FACING_DOWN);
    MoveEntityYTo(ENTITY_GOTZ, Y(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOTZ);
    SetEntityFacing(ENTITY_GOTZ, FACING_RIGHT);
    MoveEntityXTo(ENTITY_GOTZ, X(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOTZ);
    SetEntityFacing(ENTITY_GOTZ, FACING_DOWN);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    MarkNpcSpokenTo(ENTITY_GOTZ);
    VarSet(VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_GOTZ_WORK_SUSPENDED, FALSE);
    return;
}
