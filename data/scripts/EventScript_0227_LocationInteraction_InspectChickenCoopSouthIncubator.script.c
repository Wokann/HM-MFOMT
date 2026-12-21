#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0227_LocationInteraction_InspectChickenCoopSouthIncubator.h"

void EventScript_0227_LocationInteraction_InspectChickenCoopSouthIncubator(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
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
    if (IsIncubatorOccupied(CHICKEN_COOP_INCUBATOR_SOUTH))
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopSouthIncubator_InspectChickenCoopSouthIncubatorEggAlreadyPresent);
        CloseTalkWindow();
    }
    else
    {
        if (!var_0)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopSouthIncubator_InspectChickenCoopSouthIncubatorInstructions);
            CloseTalkWindow();
        }
        else
        {
            var_2 = VarGet(VAR_COOP_UPGRADE_LEVEL);
            if (var_2 == FARM_BUILDING_STANDARD)
            {
                var_3 = 4;
            }
            else
            {
                var_3 = 8;
            }
            var_4 = GetChickenCount();
            var_5 = FALSE;
            if (var_2 == FARM_BUILDING_UPGRADED)
            {
                if (IsIncubatorOccupied(CHICKEN_COOP_INCUBATOR_NORTH))
                {
                    var_5 = TRUE;
                }
            }
            if (var_4 + var_5 == var_3)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_InspectChickenCoopSouthIncubator_InspectChickenCoopSouthIncubatorCannotPlaceEgg);
                CloseTalkWindow();
            }
            else
            {
                UsePlayerHeldItem();
                BeginEggIncubation(CHICKEN_COOP_INCUBATOR_SOUTH);
            }
        }
    }
}
