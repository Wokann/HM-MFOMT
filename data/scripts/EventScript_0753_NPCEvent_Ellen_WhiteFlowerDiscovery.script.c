#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0753_NPCEvent_Ellen_WhiteFlowerDiscovery.h"

void EventScript_0753_NPCEvent_Ellen_WhiteFlowerDiscovery(void)
{
    ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(236), Y(291));
    CreateEventIcon(EVENT_ICON_SLOT_0, X(236), Y(255), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER));
    SetEntityPosition(ENTITY_PLAYER, X(236), Y(443), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(332), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RUN_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(283), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(60 * 2);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_PlayerFindsWhiteFlowerOnMothersHillSummit);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    ChangeMap(MAP_ELLEN_HOUSE, X(143), Y(114));
    SetEntityPosition(ENTITY_ELLEN, X(128), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_BASIL, X(154), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    SetEntityPosition(ENTITY_STU, X(183), Y(102), FACING_LEFT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(128), Y(118), FACING_UP);
    PreparePlayerForScriptedAnimation();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(128), Y(118 - 21), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_ANGRY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_BasilRecognizesFlower);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_StuAdmiresFlower);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_EllenRealizesPlayerFoundFlower);
    CloseTalkWindow();
    WaitFrames(60);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PUT_AWAY_PRESENTED_ITEM);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_EllenConfirmsLegendaryWhiteFlower);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_BasilLearnsFlowerBloomsOnMothersHillSummit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_EllenThanksPlayerAndPromisesToTreasureFlower);
    CloseTalkWindow();
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerDiscovery_NarrationEllenIsVeryHappy);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_ELLEN);
    MarkNpcSpokenTo(ENTITY_BASIL);
    AddNpcFriendship(ENTITY_ELLEN, 20);
    AddNpcFriendship(ENTITY_BASIL, 20);
    AddNpcFriendship(ENTITY_STU, 20);
    VarSet(VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
