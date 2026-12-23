#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0163_CollectibleEvent_FarmDoghouseJewelOfTruth.h"

void EventScript_0163_CollectibleEvent_FarmDoghouseJewelOfTruth(void)
{
    if (IsPlayerRidingHorse())
    {
        return;
    }
    if (VarGet(VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED) == TRUE)
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_CollectibleEvent_FarmDoghouseJewelOfTruth_Description);
    }
    else
    {
        if (VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE)
        {
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetPlayerHeldArticle(ITEM_ARTICLE_JEWEL_OF_TRUTH);
                OpenTalkWindow();
                ShowTalkMessage(gText_CollectibleEvent_FarmDoghouseJewelOfTruth_JewelFound);
                VarSet(VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED, TRUE);
                VarSet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT, VarGet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT) + 1);
            }
            else
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_CollectibleEvent_FarmDoghouseJewelOfTruth_AfterCollection);
            }
        }
        else
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_CollectibleEvent_FarmDoghouseJewelOfTruth_Description);
        }
    }
    CloseTalkWindow();
}
