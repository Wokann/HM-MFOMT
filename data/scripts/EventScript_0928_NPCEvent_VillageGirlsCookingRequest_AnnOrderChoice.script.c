#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0928_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice.h"

void EventScript_0928_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice(void)
{
    int var_0, var_1, var_2;
    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_PENDING;
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ANN);
    if (VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_INACTIVE)
    {
        VarSet(VAR_ANN_COOKING_REQUEST_STATE, RandomIntInclusive(
            GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_1, GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_2));
        var_1 = (VarGet(VAR_ANN_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case ANN_COOKING_REQUEST_DISH_CHEESE_FONDUE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishCheeseFondue);
                break;
            case ANN_COOKING_REQUEST_DISH_TRUFFLE_RICE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishTruffleRice);
                break;
            case ANN_COOKING_REQUEST_DISH_CAKE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishCake);
                break;
            case ANN_COOKING_REQUEST_DISH_PANCAKES:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishPancakes);
                break;
            case ANN_COOKING_REQUEST_DISH_STEW:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishStew);
                break;
        }
        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_InitialRequestedDishAnnouncement);
    }
    else
    {
        var_1 = (VarGet(VAR_ANN_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case ANN_COOKING_REQUEST_DISH_CHEESE_FONDUE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishCheeseFondue);
                break;
            case ANN_COOKING_REQUEST_DISH_TRUFFLE_RICE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishTruffleRice);
                break;
            case ANN_COOKING_REQUEST_DISH_CAKE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishCake);
                break;
            case ANN_COOKING_REQUEST_DISH_PANCAKES:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishPancakes);
                break;
            case ANN_COOKING_REQUEST_DISH_STEW:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishStew);
                break;
        }
        if (VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
        {
            SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
            ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_PraisesPreviouslyDeliveredDish);
            SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_GESTURE);
        }
        else
        {
            if (IsPlayerHoldingNothing() == TRUE || IsPlayerHoldingNothing() == FALSE && GetPlayerHeldItemKind() != HELD_ITEM_KIND_FOOD)
            {
                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RequestedDishReminderAndAbandonPrompt);
                var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_ChoiceAbandonRequest);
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
                if (GetPlayerHeldFoodId() == ITEM_FOOD_CHEESE_FONDUE && var_1 == ANN_COOKING_REQUEST_DISH_CHEESE_FONDUE || GetPlayerHeldFoodId() == ITEM_FOOD_TRUFFLE_RICE && var_1 == ANN_COOKING_REQUEST_DISH_TRUFFLE_RICE || GetPlayerHeldFoodId() == ITEM_FOOD_CAKE && var_1 == ANN_COOKING_REQUEST_DISH_CAKE || GetPlayerHeldFoodId() == ITEM_FOOD_PANCAKES && var_1 == ANN_COOKING_REQUEST_DISH_PANCAKES || GetPlayerHeldFoodId() == ITEM_FOOD_STEW && var_1 == ANN_COOKING_REQUEST_DISH_STEW)
                {
                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_AcceptsRequestedDish);
                    CloseTalkWindow();
                    VarSet(VAR_ANN_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_COMPLETED);
                    AddNpcFriendship(ENTITY_ANN, 10);
                    UsePlayerHeldItem();
                    switch (var_1)
                    {
                        case ANN_COOKING_REQUEST_DISH_CHEESE_FONDUE:
                            CreateEventIcon(EVENT_ICON_SLOT_2, X(288), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_CHEESE_FONDUE));
                            break;
                        case ANN_COOKING_REQUEST_DISH_TRUFFLE_RICE:
                            CreateEventIcon(EVENT_ICON_SLOT_2, X(288), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_TRUFFLE_RICE));
                            break;
                        case ANN_COOKING_REQUEST_DISH_CAKE:
                            CreateEventIcon(EVENT_ICON_SLOT_2, X(288), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_CAKE));
                            break;
                        case ANN_COOKING_REQUEST_DISH_PANCAKES:
                            CreateEventIcon(EVENT_ICON_SLOT_2, X(288), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_PANCAKES));
                            break;
                        case ANN_COOKING_REQUEST_DISH_STEW:
                            CreateEventIcon(EVENT_ICON_SLOT_2, X(288), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_STEW));
                            break;
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_ANN);
                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_TastesRequestedDish);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_GESTURE);
                    if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
                    {
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                        RemoveEventIcon(EVENT_ICON_SLOT_2);
                        RemoveEventIcon(EVENT_ICON_SLOT_3);
                        RemoveEventIcon(EVENT_ICON_SLOT_4);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_ANN);
                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_FinishesMealAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_ANN);
                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_ThanksPlayerAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_ANN);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_LeavesAfterCookingRequest);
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
                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_RejectsWrongDishAndOffersAbandonChoice);
                    var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_ChoiceAbandonRequest);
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
        SetTalkNameplateCharacter(ENTITY_ANN);
        SetTalkPortrait(TALK_PORTRAIT_ANN_AFRAID);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_AcceptsAbandoningRequestAndEndsEvent);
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
        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ANN);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_LeavesAfterCookingRequest);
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
        SetTalkNameplateCharacter(ENTITY_ANN);
        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice_EncouragesPlayerToCompleteRequest);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_ANN, FACING_RIGHT);
}
