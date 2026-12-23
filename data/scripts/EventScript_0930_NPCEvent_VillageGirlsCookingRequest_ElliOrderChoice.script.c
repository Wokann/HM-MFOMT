#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0930_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice.h"

void EventScript_0930_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice(void)
{
    int var_0, var_1, var_2;
    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_PENDING;
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ELLI);
    if (VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_INACTIVE)
    {
        VarSet(VAR_ELLI_COOKING_REQUEST_STATE, RandomIntInclusive(
            GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_1, GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_2));
        var_1 = (VarGet(VAR_ELLI_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case ELLI_COOKING_REQUEST_DISH_HOT_MILK:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishHotMilk);
                break;
            case ELLI_COOKING_REQUEST_DISH_MOON_DUMPLINGS:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishMoonDumplings);
                break;
            case ELLI_COOKING_REQUEST_DISH_STRAWBERRY_MILK:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishStrawberryMilk);
                break;
            case ELLI_COOKING_REQUEST_DISH_SALAD:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishSalad);
                break;
            case ELLI_COOKING_REQUEST_DISH_SANDWICH:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishSandwich);
                break;
        }
        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_InitialRequestedDishAnnouncement);
    }
    else
    {
        var_1 = (VarGet(VAR_ELLI_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case ELLI_COOKING_REQUEST_DISH_HOT_MILK:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishHotMilk);
                break;
            case ELLI_COOKING_REQUEST_DISH_MOON_DUMPLINGS:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishMoonDumplings);
                break;
            case ELLI_COOKING_REQUEST_DISH_STRAWBERRY_MILK:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishStrawberryMilk);
                break;
            case ELLI_COOKING_REQUEST_DISH_SALAD:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishSalad);
                break;
            case ELLI_COOKING_REQUEST_DISH_SANDWICH:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishSandwich);
                break;
        }
        if (VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
        {
            SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_PraisesPreviouslyDeliveredDish);
            SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_GESTURE);
        }
        else
        {
            if (IsPlayerHoldingNothing() == TRUE || IsPlayerHoldingNothing() == FALSE && GetPlayerHeldItemKind() != HELD_ITEM_KIND_FOOD)
            {
                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RequestedDishReminderAndAbandonPrompt);
                var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_ChoiceAbandonRequest);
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
                if (GetPlayerHeldFoodId() == ITEM_FOOD_HOT_MILK && var_1 == ELLI_COOKING_REQUEST_DISH_HOT_MILK || GetPlayerHeldFoodId() == ITEM_FOOD_MOON_DUMPLINGS && var_1 == ELLI_COOKING_REQUEST_DISH_MOON_DUMPLINGS || GetPlayerHeldFoodId() == ITEM_FOOD_STRAWBERRY_MILK && var_1 == ELLI_COOKING_REQUEST_DISH_STRAWBERRY_MILK || GetPlayerHeldFoodId() == ITEM_FOOD_SALAD && var_1 == ELLI_COOKING_REQUEST_DISH_SALAD || GetPlayerHeldFoodId() == ITEM_FOOD_SANDWICH && var_1 == ELLI_COOKING_REQUEST_DISH_SANDWICH)
                {
                    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_AcceptsRequestedDish);
                    CloseTalkWindow();
                    VarSet(VAR_ELLI_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_COMPLETED);
                    AddNpcFriendship(ENTITY_ELLI, 10);
                    UsePlayerHeldItem();
                    switch (var_1)
                    {
                        case ELLI_COOKING_REQUEST_DISH_HOT_MILK:
                            CreateEventIcon(EVENT_ICON_SLOT_4, X(288), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_HOT_MILK));
                            break;
                        case ELLI_COOKING_REQUEST_DISH_MOON_DUMPLINGS:
                            CreateEventIcon(EVENT_ICON_SLOT_4, X(288), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_MOON_DUMPLINGS));
                            break;
                        case ELLI_COOKING_REQUEST_DISH_STRAWBERRY_MILK:
                            CreateEventIcon(EVENT_ICON_SLOT_4, X(288), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_STRAWBERRY_MILK));
                            break;
                        case ELLI_COOKING_REQUEST_DISH_SALAD:
                            CreateEventIcon(EVENT_ICON_SLOT_4, X(288), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_SALAD));
                            break;
                        case ELLI_COOKING_REQUEST_DISH_SANDWICH:
                            CreateEventIcon(EVENT_ICON_SLOT_4, X(288), Y(112), EVENT_ICON_PRIORITY_HIGH, GetFoodIconId(ITEM_FOOD_SANDWICH));
                            break;
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_ELLI);
                    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_TastesRequestedDish);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_GESTURE);
                    if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
                    {
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                        RemoveEventIcon(EVENT_ICON_SLOT_2);
                        RemoveEventIcon(EVENT_ICON_SLOT_3);
                        RemoveEventIcon(EVENT_ICON_SLOT_4);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_ELLI);
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_FinishesMealAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_ELLI);
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_ThanksPlayerAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_ELLI);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_LeavesAfterCookingRequest);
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
                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_RejectsWrongDishAndOffersAbandonChoice);
                    var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_ChoiceAbandonRequest);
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
        SetTalkNameplateCharacter(ENTITY_ELLI);
        SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_AcceptsAbandoningRequestAndEndsEvent);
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
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ELLI);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_LeavesAfterCookingRequest);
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
        SetTalkNameplateCharacter(ENTITY_ELLI);
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice_EncouragesPlayerToCompleteRequest);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
}
