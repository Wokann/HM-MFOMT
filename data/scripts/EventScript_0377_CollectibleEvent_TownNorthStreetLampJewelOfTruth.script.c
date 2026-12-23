#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0377_CollectibleEvent_TownNorthStreetLampJewelOfTruth.h"

void EventScript_0377_CollectibleEvent_TownNorthStreetLampJewelOfTruth(void)
{
    if (VarGet(VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED) == TRUE)
    {
        JumpToScript(EventScript_0376_LocationInteraction_InspectStreetLamp);
    }
    else
    {
        if (VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE)
        {
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetPlayerHeldArticle(ITEM_ARTICLE_JEWEL_OF_TRUTH);
                OpenTalkWindow();
                ShowTalkMessage(gText_CollectibleEvent_TownNorthStreetLampJewelOfTruth_JewelFound);
                VarSet(VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED, TRUE);
                VarSet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT, VarGet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT) + 1);
            }
            else
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_CollectibleEvent_TownNorthStreetLampJewelOfTruth_InventoryFull);
            }
        }
        else
        {
            JumpToScript(EventScript_0376_LocationInteraction_InspectStreetLamp);
        }
    }
    CloseTalkWindow();
}
