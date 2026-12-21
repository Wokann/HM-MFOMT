#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1389_FestivalEvent_StarryNight_WithKarenFamily.h"

void EventScript_1389_FestivalEvent_StarryNight_WithKarenFamily(void)
{
    ChangeMap(MAP_SUPERMARKET_BACK_ROOM, X(92), Y(272));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(160), Y(192), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(176), Y(192), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_WINE));
    SetEntityPosition(ENTITY_PLAYER, X(92), Y(320), FACING_UP);
    SetEntityPosition(ENTITY_KAREN, X(112), Y(232), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(168), Y(224), FACING_UP);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(200), Y(192), FACING_LEFT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    WaitFrames(10);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAREN);
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_HiPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_SASHA);
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_KarenWasAfraidYouWouldntCome);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_JEFF, FACING_UP);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_JEFF);
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_WhatDoYouMeanKarenWas);
    SetEntityFacing(ENTITY_JEFF, FACING_LEFT);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_Hesitates);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAREN);
    SetTalkPortrait(TALK_PORTRAIT_KAREN_BLUSHING);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_KarenDismissesHerEmbarrassment);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    SetTalkPortrait(TALK_PORTRAIT_KAREN_BLUSHING);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_AllISaidWasThatMaybe);
    CloseTalkWindow();
    AddNpcFriendship(ENTITY_KAREN, 30);
    AddNpcFriendship(ENTITY_JEFF, 30);
    AddNpcFriendship(ENTITY_SASHA, 30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithKarenFamily_SpendingTheStarryNightFestivalWith);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    VarSet(VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
