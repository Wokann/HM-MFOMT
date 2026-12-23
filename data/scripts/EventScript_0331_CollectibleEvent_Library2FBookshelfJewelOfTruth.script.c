#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0331_CollectibleEvent_Library2FBookshelfJewelOfTruth.h"

void EventScript_0331_CollectibleEvent_Library2FBookshelfJewelOfTruth(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (VarGet(VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED) == TRUE)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ShowReferencePage(REFERENCE_PAGE_SHIPPING_PRICES);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            if (VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE)
            {
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetPlayerHeldArticle(ITEM_ARTICLE_JEWEL_OF_TRUTH);
                    OpenTalkWindow();
                    ShowTalkMessage(gText_CollectibleEvent_Library2FBookshelfJewelOfTruth_JewelFound);
                    CloseTalkWindow();
                    VarSet(VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED, TRUE);
                    VarSet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT, VarGet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT) + 1);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_CollectibleEvent_Library2FBookshelfJewelOfTruth_InventoryFull);
                    CloseTalkWindow();
                }
            }
            else
            {
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(REFERENCE_PAGE_SHIPPING_PRICES);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            }
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_CollectibleEvent_Library2FBookshelfJewelOfTruth_AfterCollection);
        CloseTalkWindow();
    }
}
