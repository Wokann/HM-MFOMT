#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0929_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice.h"

void EventScript_0929_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice(void)
{
    int var_0, var_1, var_2;
    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_PENDING;
    SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_MARY);
    if (VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_INACTIVE)
    {
        VarSet(VAR_MARY_COOKING_REQUEST_STATE, RandomIntInclusive(
            GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_1, GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_2));
        var_1 = (VarGet(VAR_MARY_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case MARY_COOKING_REQUEST_DISH_VEGETABLE_JUICE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishVeggieJuice);
                break;
            case MARY_COOKING_REQUEST_DISH_RELAXATION_TEA:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishRelaxTea);
                break;
            case MARY_COOKING_REQUEST_DISH_RAISIN_BREAD:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishRaisinBread);
                break;
            case MARY_COOKING_REQUEST_DISH_CHOCOLATE_CAKE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishChocolateCake);
                break;
            case MARY_COOKING_REQUEST_DISH_VEGETABLE_LATTE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishVeggieLatte);
                break;
        }
        SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_InitialRequestedDishAnnouncement);
    }
    else
    {
        var_1 = (VarGet(VAR_MARY_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case MARY_COOKING_REQUEST_DISH_VEGETABLE_JUICE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishVeggieJuice);
                break;
            case MARY_COOKING_REQUEST_DISH_RELAXATION_TEA:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishRelaxTea);
                break;
            case MARY_COOKING_REQUEST_DISH_RAISIN_BREAD:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishRaisinBread);
                break;
            case MARY_COOKING_REQUEST_DISH_CHOCOLATE_CAKE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishChocolateCake);
                break;
            case MARY_COOKING_REQUEST_DISH_VEGETABLE_LATTE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishVeggieLatte);
                break;
        }
        if (VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
        {
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
            SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
            ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_PraisesPreviouslyDeliveredDish);
            SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_GESTURE);
        }
        else
        {
            if (IsPlayerHoldingNothing() == TRUE || IsPlayerHoldingNothing() == FALSE && GetPlayerHeldItemKind() != HELD_ITEM_KIND_FOOD)
            {
                SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RequestedDishReminderAndAbandonPrompt);
                var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ChoiceAbandonRequest);
                if (var_0 == CHOICE_OPTION_1)
                {
                    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_ACCEPTED;
                }
                else
                {
                    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_DECLINED;
                }
            }
            else
            {
                if (GetPlayerHeldFoodId() == ITEM_FOOD_VEGETABLE_JUICE && var_1 == MARY_COOKING_REQUEST_DISH_VEGETABLE_JUICE || GetPlayerHeldFoodId() == ITEM_FOOD_RELAXATION_TEA && var_1 == MARY_COOKING_REQUEST_DISH_RELAXATION_TEA || GetPlayerHeldFoodId() == ITEM_FOOD_RAISIN_BREAD && var_1 == MARY_COOKING_REQUEST_DISH_RAISIN_BREAD || GetPlayerHeldFoodId() == ITEM_FOOD_CHOCOLATE_CAKE && var_1 == MARY_COOKING_REQUEST_DISH_CHOCOLATE_CAKE || GetPlayerHeldFoodId() == ITEM_FOOD_VEGETABLE_LATTE && var_1 == MARY_COOKING_REQUEST_DISH_VEGETABLE_LATTE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_AcceptsRequestedDish);
                    CloseTalkWindow();
                    VarSet(VAR_MARY_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_COMPLETED);
                    AddNpcFriendship(ENTITY_MARY, 10);
                    UsePlayerHeldItem();
                    switch (var_1)
                    {
                        case MARY_COOKING_REQUEST_DISH_VEGETABLE_JUICE:
                            CreateEventIcon(EVENT_ICON_SLOT_3, X(304), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_VEGETABLE_JUICE));
                            break;
                        case MARY_COOKING_REQUEST_DISH_RELAXATION_TEA:
                            CreateEventIcon(EVENT_ICON_SLOT_3, X(304), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_RELAXATION_TEA));
                            break;
                        case MARY_COOKING_REQUEST_DISH_RAISIN_BREAD:
                            CreateEventIcon(EVENT_ICON_SLOT_3, X(304), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_RAISIN_BREAD));
                            break;
                        case MARY_COOKING_REQUEST_DISH_CHOCOLATE_CAKE:
                            CreateEventIcon(EVENT_ICON_SLOT_3, X(304), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_CHOCOLATE_CAKE));
                            break;
                        case MARY_COOKING_REQUEST_DISH_VEGETABLE_LATTE:
                            CreateEventIcon(EVENT_ICON_SLOT_3, X(304), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_VEGETABLE_LATTE));
                            break;
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_MARY);
                    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_TastesRequestedDish);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_GESTURE);
                    if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
                    {
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                        RemoveEventIcon(EVENT_ICON_SLOT_2);
                        RemoveEventIcon(EVENT_ICON_SLOT_3);
                        RemoveEventIcon(EVENT_ICON_SLOT_4);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_MARY);
                        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_FinishesMealAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_MARY);
                        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ThanksPlayerAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_MARY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_LeavesAfterCookingRequest);
                        CloseTalkWindow();
                        VarSet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                        VarSet(VAR_POPURI_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
                        VarSet(VAR_KAREN_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
                        VarSet(VAR_ANN_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
                        VarSet(VAR_MARY_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
                        VarSet(VAR_ELLI_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
                        AddNpcFriendship(ENTITY_POPURI, 10);
                        AddNpcFriendship(ENTITY_KAREN, 10);
                        AddNpcFriendship(ENTITY_ANN, 10);
                        AddNpcFriendship(ENTITY_MARY, 10);
                        AddNpcFriendship(ENTITY_ELLI, 10);
                        MoveEntityOffMap(ENTITY_POPURI);
                        MoveEntityOffMap(ENTITY_MARY);
                        MoveEntityOffMap(ENTITY_KAREN);
                        MoveEntityOffMap(ENTITY_ELLI);
                        MoveEntityOffMap(ENTITY_ANN);
                        ClearEntityEventScript(ENTITY_POPURI);
                        ClearEntityEventScript(ENTITY_KAREN);
                        ClearEntityEventScript(ENTITY_ANN);
                        ClearEntityEventScript(ENTITY_MARY);
                        ClearEntityEventScript(ENTITY_ELLI);
                        SetGameTime(VarGet(VAR_HOUR) + 1, VarGet(VAR_MINUTE));
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        DisableScriptedNpcControl();
                        return;
                    }
                }
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_RejectsWrongDishAndOffersAbandonChoice);
                    var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_ChoiceAbandonRequest);
                    if (var_0 == CHOICE_OPTION_1)
                    {
                        var_2 = GIRLS_COOKING_REQUEST_RESPONSE_ACCEPTED;
                    }
                    else
                    {
                        var_2 = GIRLS_COOKING_REQUEST_RESPONSE_DECLINED;
                    }
                }
            }
        }
    }
    CloseTalkWindow();
    if (var_2 == GIRLS_COOKING_REQUEST_RESPONSE_DECLINED)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_MARY);
        SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_AcceptsAbandoningRequestAndEndsEvent);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        MoveEntityOffMap(ENTITY_POPURI);
        MoveEntityOffMap(ENTITY_MARY);
        MoveEntityOffMap(ENTITY_KAREN);
        MoveEntityOffMap(ENTITY_ELLI);
        MoveEntityOffMap(ENTITY_ANN);
        RemoveEventIcon(EVENT_ICON_SLOT_0);
        RemoveEventIcon(EVENT_ICON_SLOT_1);
        RemoveEventIcon(EVENT_ICON_SLOT_2);
        RemoveEventIcon(EVENT_ICON_SLOT_3);
        RemoveEventIcon(EVENT_ICON_SLOT_4);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_MARY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_LeavesAfterCookingRequest);
        CloseTalkWindow();
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        VarSet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_POPURI_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
        VarSet(VAR_KAREN_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
        VarSet(VAR_ANN_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
        VarSet(VAR_MARY_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
        VarSet(VAR_ELLI_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_INACTIVE);
        ClearEntityEventScript(ENTITY_POPURI);
        ClearEntityEventScript(ENTITY_KAREN);
        ClearEntityEventScript(ENTITY_ANN);
        ClearEntityEventScript(ENTITY_MARY);
        ClearEntityEventScript(ENTITY_ELLI);
        DisableScriptedNpcControl();
        return;
    }
    if (var_2 == GIRLS_COOKING_REQUEST_RESPONSE_ACCEPTED)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_MARY);
        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice_EncouragesPlayerToCompleteRequest);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_MARY, FACING_LEFT);
}
