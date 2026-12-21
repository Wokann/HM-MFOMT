#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0229_LocationInteraction_InspectMayonnaiseMaker.h"

void EventScript_0229_LocationInteraction_InspectMayonnaiseMaker(void)
{
    int var_0, var_1;
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD && !IsPlayerHeldItemWrapped())
    {
        var_1 = GetPlayerHeldFoodId();
        switch (var_1)
        {
            case ITEM_FOOD_REGULAR_QUALITY_EGG:
            case ITEM_FOOD_GOOD_QUALITY_EGG:
            case ITEM_FOOD_HIGH_QUALITY_EGG:
            case ITEM_FOOD_GOLDEN_EGG:
            case ITEM_FOOD_P_EGG:
            case ITEM_FOOD_X_EGG:
                var_0 = TRUE;
                break;
        }
    }
    if (var_0)
    {
        UsePlayerHeldItem();
        switch (var_1)
        {
            case ITEM_FOOD_REGULAR_QUALITY_EGG:
                SetPlayerHeldFood(ITEM_FOOD_MAYONNAISE_S);
                break;
            case ITEM_FOOD_GOOD_QUALITY_EGG:
                SetPlayerHeldFood(ITEM_FOOD_MAYONNAISE_M);
                break;
            case ITEM_FOOD_HIGH_QUALITY_EGG:
                SetPlayerHeldFood(ITEM_FOOD_MAYONNAISE_L);
                break;
            case ITEM_FOOD_GOLDEN_EGG:
                SetPlayerHeldFood(ITEM_FOOD_MAYONNAISE_G);
                break;
            case ITEM_FOOD_P_EGG:
                SetPlayerHeldFood(ITEM_FOOD_MAYONNAISE_P);
                break;
            case ITEM_FOOD_X_EGG:
                SetPlayerHeldFood(ITEM_FOOD_MAYONNAISE_X);
                break;
        }
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectMayonnaiseMaker);
        CloseTalkWindow();
    }
}
