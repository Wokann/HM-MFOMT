#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0805_NPCEvent_Kai_ReturnsForSummer.h"

void EventScript_0805_NPCEvent_Kai_ReturnsForSummer(void)
{
    ChangeMap(MAP_SOUTH_SIDE_TOWN, X(104), Y(194));
    SetEntityPosition(ENTITY_PLAYER, X(104), Y(316), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAI, X(104), Y(163), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityPosition(ENTITY_POPURI, X(135), Y(171), FACING_LEFT);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_MAY, X(135), Y(145), FACING_LEFT);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MAY);
    ShowTalkMessage(gText_NPCEvent_Kai_ReturnsForSummer_MayRecognizesKai);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Kai_ReturnsForSummer_PopuriWelcomesKaiAndMarksStartOfSummer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Kai_ReturnsForSummer_KaiInvitesEveryoneToBeachHouseOpening);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MAY);
    ShowTalkMessage(gText_NPCEvent_Kai_ReturnsForSummer_MayCheersForBeachHouse);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Kai_ReturnsForSummer_PopuriSaysGoodbye);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
    SetEntityFacing(ENTITY_MAY, FACING_RIGHT);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_WALK);
    MoveEntityXTo(ENTITY_POPURI, X(299), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityXTo(ENTITY_MAY, X(299), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    WaitForEntityMovement(ENTITY_MAY);
    MoveEntityOffMap(ENTITY_POPURI);
    MoveEntityOffMap(ENTITY_MAY);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(194), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_KAI, FACING_DOWN);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
    ShowTalkMessage(gText_NPCEvent_Kai_ReturnsForSummer_KaiIntroducesHimselfAndBeachHouseToPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAI, FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WALK);
    MoveEntityXTo(ENTITY_KAI, X(299), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    MoveEntityOffMap(ENTITY_KAI);
    MarkNpcSpokenTo(ENTITY_KAI);
    AddNpcFriendship(ENTITY_KAI, 20);
    VarSet(VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
