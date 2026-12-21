#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0228_LocationInteraction_InspectChickenCoopNorthIncubator.h"

void EventScript_0228_LocationInteraction_InspectChickenCoopNorthIncubator(void)
{
    int var_0, var_1, var_2, var_3, var_4;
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
    if (IsIncubatorOccupied(CHICKEN_COOP_INCUBATOR_NORTH))
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopNorthIncubator_InspectChickenCoopNorthIncubatorEggAlreadyPresent);
        CloseTalkWindow();
    }
    else
    {
        if (!var_0)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopNorthIncubator_InspectChickenCoopNorthIncubatorInstructions);
            CloseTalkWindow();
        }
        else
        {
            var_2 = 8;
            var_3 = GetChickenCount();
            var_4 = FALSE;
            if (IsIncubatorOccupied(CHICKEN_COOP_INCUBATOR_SOUTH))
            {
                var_4 = TRUE;
            }
            if (var_3 + var_4 == var_2)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_InspectChickenCoopNorthIncubator_InspectChickenCoopNorthIncubatorCannotPlaceEgg);
                CloseTalkWindow();
            }
            else
            {
                UsePlayerHeldItem();
                BeginEggIncubation(CHICKEN_COOP_INCUBATOR_NORTH);
            }
        }
    }
}
