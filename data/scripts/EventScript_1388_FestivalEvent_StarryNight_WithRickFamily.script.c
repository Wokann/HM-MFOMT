#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1388_FestivalEvent_StarryNight_WithRickFamily.h"

void EventScript_1388_FestivalEvent_StarryNight_WithRickFamily(void)
{
    ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(120), Y(168));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(104), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(136), Y(104), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_FRUIT_JUICE));
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(210), FACING_UP);
    SetEntityPosition(ENTITY_RICK, X(160), Y(120), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
    {
        SetEntityPosition(ENTITY_POPURI, X(128), Y(88), FACING_DOWN);
        SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    }
    SetEntityPosition(ENTITY_LILLIA, X(96), Y(120), FACING_RIGHT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    WaitFrames(10);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_RICK);
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_RickWelcomesPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_LilliaInvitesPlayerToSit);
    CloseTalkWindow();
    if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_POPURI);
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_LilliaServesTheFamilyFeast);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_POPURI);
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_PopuriSaysRickLooksHappy);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_RICK, FACING_LEFT);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_RICK);
        SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
        ShowTalkHeartIndicator(ENTITY_RICK);
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_RickCallsOutPopuri);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_LILLIA, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_LilliaSuggestsEatingBeforeFoodGetsCold);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_RICK);
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_RickAgreesToEat);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
    AddMarriageCandidateLove(ENTITY_RICK, 2000);
    AddNpcFriendship(ENTITY_RICK, 30);
    AddNpcFriendship(ENTITY_LILLIA, 30);
    if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
    {
        AddNpcFriendship(ENTITY_POPURI, 30);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithRickFamily_FestivalClosingNarration);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    VarSet(VAR_STARRY_NIGHT_RICK_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
