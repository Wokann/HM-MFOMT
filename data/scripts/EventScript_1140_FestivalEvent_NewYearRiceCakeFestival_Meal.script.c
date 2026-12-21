#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1140_FestivalEvent_NewYearRiceCakeFestival_Meal.h"

void EventScript_1140_FestivalEvent_NewYearRiceCakeFestival_Meal(void)
{
    CreateEventIcon(EVENT_ICON_SLOT_0, X(20 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(23 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_2, X(26 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_3, X(29 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_4, X(32 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_5, X(35 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_CAKE));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldFood(ITEM_FOOD_RICE_CAKE);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_NewYearRiceCakeFestival_Meal_ThomasStartsMeal);
        CloseTalkWindow();
        ClearPlayerHeldItem();
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_EAT);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_EAT);
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_NewYearRiceCakeFestival_Meal_ThomasStartsMeal);
        CloseTalkWindow();
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_NewYearRiceCakeFestival_Meal_ThomasOffersLeftoverRiceCakes);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == FALSE && GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_NewYearRiceCakeFestival_Meal_ThomasNotesNoInventorySpace);
        CloseTalkWindow();
        WaitFrames(20);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_NewYearRiceCakeFestival_Meal_PlayerLeavesWithoutLeftoverRiceCakes);
        CloseTalkWindow();
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(20);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldFood(ITEM_FOOD_RICE_CAKE);
        AddFoodToRucksack(ITEM_FOOD_RICE_CAKE, 8);
        WaitFrames(20);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_NewYearRiceCakeFestival_Meal_PlayerReceivesLeftoverRiceCakes);
        CloseTalkWindow();
    }
    ClearEntityEventScript(ENTITY_THOMAS);
    ClearEntityEventScript(ENTITY_ANN);
    ClearEntityEventScript(ENTITY_SAIBARA);
    ClearEntityEventScript(ENTITY_ELLI);
    ClearEntityEventScript(ENTITY_MAY);
    ClearEntityEventScript(ENTITY_STU);
    ClearEntityEventScript(ENTITY_DOUG);
    ClearEntityEventScript(ENTITY_DUKE);
    ClearEntityEventScript(ENTITY_MANNA);
    ClearEntityEventScript(ENTITY_GOTZ);
    ClearEntityEventScript(ENTITY_ZACK);
    ClearEntityEventScript(ENTITY_CARTER);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    RemoveEventIcon(EVENT_ICON_SLOT_2);
    RemoveEventIcon(EVENT_ICON_SLOT_3);
    RemoveEventIcon(EVENT_ICON_SLOT_4);
    RemoveEventIcon(EVENT_ICON_SLOT_5);
    DisableScriptedNpcControl();
    VarSet(VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
