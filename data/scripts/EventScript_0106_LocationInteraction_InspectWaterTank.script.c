#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0106_LocationInteraction_InspectWaterTank.h"

void EventScript_0106_LocationInteraction_InspectWaterTank(void)
{
    if (IsPlayerRidingHorse())
    {
        return;
    }
    if (VarGet(VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED) == TRUE)
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectWaterTank_Label);
    }
    else
    {
        if (VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE)
        {
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetPlayerHeldArticle(ITEM_ARTICLE_JEWEL_OF_TRUTH);
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_InspectWaterTank_JewelOfTruthFound);
                VarSet(VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED, TRUE);
                VarSet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT, VarGet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT) + 1);
            }
            else
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_InspectWaterTank_JewelOfTruthFoundButHandsFull);
            }
        }
        else
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectWaterTank_Label);
        }
    }
    CloseTalkWindow();
}
