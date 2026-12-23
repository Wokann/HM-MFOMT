#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0927_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice.h"

void EventScript_0927_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice(void)
{
    int var_0, var_1, var_2;
    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_PENDING;
    SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAREN);
    if (VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_INACTIVE)
    {
        VarSet(VAR_KAREN_COOKING_REQUEST_STATE, RandomIntInclusive(
            GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_1, GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_2));
        var_1 = (VarGet(VAR_KAREN_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case KAREN_COOKING_REQUEST_DISH_FRENCH_FRIES:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishFrenchFries);
                break;
            case KAREN_COOKING_REQUEST_DISH_POPCORN:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishPopcorn);
                break;
            case KAREN_COOKING_REQUEST_DISH_PIZZA:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishPizza);
                break;
            case KAREN_COOKING_REQUEST_DISH_SASHIMI:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishSashimi);
                break;
            case KAREN_COOKING_REQUEST_DISH_TEMPURA:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishTempura);
                break;
        }
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_InitialRequestedDishAnnouncement);
    }
    else
    {
        var_1 = (VarGet(VAR_KAREN_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case KAREN_COOKING_REQUEST_DISH_FRENCH_FRIES:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishFrenchFries);
                break;
            case KAREN_COOKING_REQUEST_DISH_POPCORN:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishPopcorn);
                break;
            case KAREN_COOKING_REQUEST_DISH_PIZZA:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishPizza);
                break;
            case KAREN_COOKING_REQUEST_DISH_SASHIMI:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishSashimi);
                break;
            case KAREN_COOKING_REQUEST_DISH_TEMPURA:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishTempura);
                break;
        }
        if (VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
        {
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_PraisesPreviouslyDeliveredDish);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_GESTURE);
        }
        else
        {
            if (IsPlayerHoldingNothing() == TRUE || IsPlayerHoldingNothing() == FALSE && GetPlayerHeldItemKind() != HELD_ITEM_KIND_FOOD)
            {
                SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RequestedDishReminderAndAbandonPrompt);
                var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_ChoiceAbandonRequest);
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
                if (GetPlayerHeldFoodId() == ITEM_FOOD_FRENCH_FRIES && var_1 == KAREN_COOKING_REQUEST_DISH_FRENCH_FRIES || GetPlayerHeldFoodId() == ITEM_FOOD_POPCORN && var_1 == KAREN_COOKING_REQUEST_DISH_POPCORN || GetPlayerHeldFoodId() == ITEM_FOOD_PIZZA && var_1 == KAREN_COOKING_REQUEST_DISH_PIZZA || GetPlayerHeldFoodId() == ITEM_FOOD_SASHIMI && var_1 == KAREN_COOKING_REQUEST_DISH_SASHIMI || GetPlayerHeldFoodId() == ITEM_FOOD_TEMPURA && var_1 == KAREN_COOKING_REQUEST_DISH_TEMPURA)
                {
                    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_AcceptsRequestedDish);
                    CloseTalkWindow();
                    VarSet(VAR_KAREN_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_COMPLETED);
                    AddNpcFriendship(ENTITY_KAREN, 10);
                    UsePlayerHeldItem();
                    switch (var_1)
                    {
                        case KAREN_COOKING_REQUEST_DISH_FRENCH_FRIES:
                            CreateEventIcon(EVENT_ICON_SLOT_1, X(296), Y(100), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_FRENCH_FRIES));
                            break;
                        case KAREN_COOKING_REQUEST_DISH_POPCORN:
                            CreateEventIcon(EVENT_ICON_SLOT_1, X(296), Y(100), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_POPCORN));
                            break;
                        case KAREN_COOKING_REQUEST_DISH_PIZZA:
                            CreateEventIcon(EVENT_ICON_SLOT_1, X(296), Y(100), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_PIZZA));
                            break;
                        case KAREN_COOKING_REQUEST_DISH_SASHIMI:
                            CreateEventIcon(EVENT_ICON_SLOT_1, X(296), Y(100), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_SASHIMI));
                            break;
                        case KAREN_COOKING_REQUEST_DISH_TEMPURA:
                            CreateEventIcon(EVENT_ICON_SLOT_1, X(296), Y(100), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_TEMPURA));
                            break;
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_KAREN);
                    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_TastesRequestedDish);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_GESTURE);
                    if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
                    {
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                        RemoveEventIcon(EVENT_ICON_SLOT_2);
                        RemoveEventIcon(EVENT_ICON_SLOT_3);
                        RemoveEventIcon(EVENT_ICON_SLOT_4);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_KAREN);
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_FinishesMealAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_KAREN);
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_ThanksPlayerAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_KAREN);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_LeavesAfterCookingRequest);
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
                    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_RejectsWrongDishAndOffersAbandonChoice);
                    var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_ChoiceAbandonRequest);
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
        SetTalkNameplateCharacter(ENTITY_KAREN);
        SetTalkPortrait(TALK_PORTRAIT_KAREN_AFRAID);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_AcceptsAbandoningRequestAndEndsEvent);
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
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_LeavesAfterCookingRequest);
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
        SetTalkNameplateCharacter(ENTITY_KAREN);
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice_EncouragesPlayerToCompleteRequest);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
}
