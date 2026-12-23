#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0926_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice.h"

void EventScript_0926_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice(void)
{
    int var_0, var_1, var_2;
    var_2 = GIRLS_COOKING_REQUEST_RESPONSE_PENDING;
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_POPURI);
    if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_INACTIVE)
    {
        VarSet(VAR_POPURI_COOKING_REQUEST_STATE, RandomIntInclusive(
            GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_1, GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_2));
        var_1 = (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case POPURI_COOKING_REQUEST_DISH_JAPANESE_OMELET:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishJapaneseOmelet);
                break;
            case POPURI_COOKING_REQUEST_DISH_OMELET:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishOmelet);
                break;
            case POPURI_COOKING_REQUEST_DISH_OMELET_RICE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishOmeletRice);
                break;
            case POPURI_COOKING_REQUEST_DISH_BOILED_EGG:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishBoiledEgg);
                break;
            case POPURI_COOKING_REQUEST_DISH_EGG_BOWL:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishEggBowl);
                break;
        }
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_InitialRequestedDishAnnouncement);
    }
    else
    {
        var_1 = (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) + VarGet(VAR_MINUTE)) % 5;
        switch (var_1)
        {
            case POPURI_COOKING_REQUEST_DISH_JAPANESE_OMELET:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishJapaneseOmelet);
                break;
            case POPURI_COOKING_REQUEST_DISH_OMELET:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishOmelet);
                break;
            case POPURI_COOKING_REQUEST_DISH_OMELET_RICE:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishOmeletRice);
                break;
            case POPURI_COOKING_REQUEST_DISH_BOILED_EGG:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishBoiledEgg);
                break;
            case POPURI_COOKING_REQUEST_DISH_EGG_BOWL:
                SetTextVariableToString(TEXT_VARIABLE_1, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishEggBowl);
                break;
        }
        if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
        {
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
            ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_PraisesPreviouslyDeliveredDish);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_GESTURE);
        }
        else
        {
            if (IsPlayerHoldingNothing() == TRUE || IsPlayerHoldingNothing() == FALSE && GetPlayerHeldItemKind() != HELD_ITEM_KIND_FOOD)
            {
                SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RequestedDishReminderAndAbandonPrompt);
                var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_ChoiceAbandonRequest);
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
                if (GetPlayerHeldFoodId() == ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET && var_1 == POPURI_COOKING_REQUEST_DISH_JAPANESE_OMELET || GetPlayerHeldFoodId() == ITEM_FOOD_OMELET && var_1 == POPURI_COOKING_REQUEST_DISH_OMELET || GetPlayerHeldFoodId() == ITEM_FOOD_OMELET_RICE && var_1 == POPURI_COOKING_REQUEST_DISH_OMELET_RICE || GetPlayerHeldFoodId() == ITEM_FOOD_BOILED_EGG && var_1 == POPURI_COOKING_REQUEST_DISH_BOILED_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL && var_1 == POPURI_COOKING_REQUEST_DISH_EGG_BOWL)
                {
                    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_AcceptsRequestedDish);
                    CloseTalkWindow();
                    VarSet(VAR_POPURI_COOKING_REQUEST_STATE, GIRLS_COOKING_REQUEST_STATE_COMPLETED);
                    AddNpcFriendship(ENTITY_POPURI, 10);
                    UsePlayerHeldItem();
                    switch (var_1)
                    {
                        case POPURI_COOKING_REQUEST_DISH_JAPANESE_OMELET:
                            CreateEventIcon(EVENT_ICON_SLOT_0, X(304), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET));
                            break;
                        case POPURI_COOKING_REQUEST_DISH_OMELET:
                            CreateEventIcon(EVENT_ICON_SLOT_0, X(304), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_OMELET));
                            break;
                        case POPURI_COOKING_REQUEST_DISH_OMELET_RICE:
                            CreateEventIcon(EVENT_ICON_SLOT_0, X(304), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_OMELET_RICE));
                            break;
                        case POPURI_COOKING_REQUEST_DISH_BOILED_EGG:
                            CreateEventIcon(EVENT_ICON_SLOT_0, X(304), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_BOILED_EGG));
                            break;
                        case POPURI_COOKING_REQUEST_DISH_EGG_BOWL:
                            CreateEventIcon(EVENT_ICON_SLOT_0, X(304), Y(128), EVENT_ICON_PRIORITY_LOW, GetFoodIconId(ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL));
                            break;
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_POPURI);
                    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_TastesRequestedDish);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_GESTURE);
                    if (VarGet(VAR_POPURI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_KAREN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ANN_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_MARY_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED && VarGet(VAR_ELLI_COOKING_REQUEST_STATE) == GIRLS_COOKING_REQUEST_STATE_COMPLETED)
                    {
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                        RemoveEventIcon(EVENT_ICON_SLOT_2);
                        RemoveEventIcon(EVENT_ICON_SLOT_3);
                        RemoveEventIcon(EVENT_ICON_SLOT_4);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_POPURI);
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_FinishesMealAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_POPURI);
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_ThanksPlayerAfterAllRequestsCompleted);
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_POPURI);
                        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_LeavesAfterCookingRequest);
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
                        SetGameTime(VarGet(VAR_HOUR) + 1, VarGet(VAR_MINUTE));
                        ClearEntityEventScript(ENTITY_POPURI);
                        ClearEntityEventScript(ENTITY_KAREN);
                        ClearEntityEventScript(ENTITY_ANN);
                        ClearEntityEventScript(ENTITY_MARY);
                        ClearEntityEventScript(ENTITY_ELLI);
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        DisableScriptedNpcControl();
                        return;
                    }
                }
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_RejectsWrongDishAndOffersAbandonChoice);
                    var_0 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_ChoiceContinueCooking, gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_ChoiceAbandonRequest);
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
        SetTalkNameplateCharacter(ENTITY_POPURI);
        SetTalkPortrait(TALK_PORTRAIT_POPURI_AFRAID);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_AcceptsAbandoningRequestAndEndsEvent);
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
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_LeavesAfterCookingRequest);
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
        SetTalkNameplateCharacter(ENTITY_POPURI);
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice_EncouragesPlayerToCompleteRequest);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
}
