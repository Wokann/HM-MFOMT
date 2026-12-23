#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0358_SystemMenu_Kitchen.h"

void EventScript_0358_SystemMenu_Kitchen(void)
{
    int var_0;
    OpenTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        if (VarGet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEATHER_TODAY) != WEATHER_TYPHOON && VarGet(VAR_SEASON) == SEASON_SUMMER && VarGet(VAR_HOUR) >= 8 && VarGet(VAR_HOUR) <= 21 && VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_SECOND_EXTENSION && VarGet(VAR_FARMHOUSE_HAS_KITCHEN) == TRUE && VarGet(VAR_KITCHEN_HAS_KNIFE) == TRUE && VarGet(VAR_KITCHEN_HAS_FRYING_PAN) == TRUE && VarGet(VAR_KITCHEN_HAS_POT) == TRUE && VarGet(VAR_KITCHEN_HAS_MIXER) == TRUE && VarGet(VAR_KITCHEN_HAS_WHISK) == TRUE && VarGet(VAR_KITCHEN_HAS_ROLLING_PIN) == TRUE && VarGet(VAR_KITCHEN_HAS_OVEN) == TRUE && VarGet(VAR_KITCHEN_HAS_SEASONING_SET) == TRUE && VarGet(VAR_COOKING_FESTIVAL_WINS) >= 1 && GetNpcFriendship(ENTITY_POPURI) >= 100 && GetNpcFriendship(ENTITY_MARY) >= 100 && GetNpcFriendship(ENTITY_KAREN) >= 100 && GetNpcFriendship(ENTITY_ELLI) >= 100 && GetNpcFriendship(ENTITY_ANN) >= 100 && GetEntityMapId(ENTITY_RICK) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_GRAY) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_DOCTOR) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_CLIFF) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_KAI) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_WON) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_GOURMET) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_KAPPA) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_FARM_DOG) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_1) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_2) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_3) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_4) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_5) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_6) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_7) != MAP_FARMHOUSE && GetEntityMapId(ENTITY_ANIMAL_CHICKEN_SLOT_8) != MAP_FARMHOUSE)
        {
            JumpToScript(EventScript_0925_NPCEvent_VillageGirlsCookingRequest_InvitationChoice);
        }
        var_0 = Show3TalkChoices(gText_SystemMenu_Kitchen_MenuCook, gText_SystemMenu_Kitchen_MenuViewRecipes, gText_SystemMenu_Kitchen_Exit);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenCookingMenu();
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                break;
            case CHOICE_OPTION_2:
                if (GetKnownRecipeCount())
                {
                    CloseTalkWindow();
                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    OpenRecipeList();
                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                }
                else
                {
                    ShowTalkMessage(gText_SystemMenu_Kitchen_YouHaventMadeAnything);
                }
                break;
            case CHOICE_OPTION_3:
                break;
        }
        if (IsPlayerHoldingNothing() == FALSE)
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
            {
                if (GetPlayerHeldFoodId() != ITEM_FOOD_FAILED_DISH && GetPlayerHeldFoodId() != ITEM_FOOD_FAILED_DRINK && GetPlayerHeldFoodId() != ITEM_FOOD_FAILED_POT_DISH && GetPlayerHeldFoodId() != ITEM_FOOD_FAILED_DESSERT && GetPlayerHeldFoodId() != ITEM_FOOD_FAILED_BREAD && GetPlayerHeldFoodId() != ITEM_FOOD_FAILED_NOODLES)
                {
                    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                    {
                        if (WasNpcSpokenToToday(ENTITY_GOURMET) == FALSE)
                        {
                            AddMarriageCandidateLove(ENTITY_GOURMET, 300);
                        }
                    }
                }
            }
            MarkNpcSpokenTo(ENTITY_GOURMET);
        }
    }
    else
    {
        ShowTalkMessage(gText_SystemMenu_Kitchen_HoldingItemPreventsCooking);
    }
    CloseTalkWindow();
}
