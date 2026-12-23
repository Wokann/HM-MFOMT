#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0233_CollectibleEvent_MountainCottageCalendarJewelOfTruth.h"

void EventScript_0233_CollectibleEvent_MountainCottageCalendarJewelOfTruth(void)
{
    if (VarGet(VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED) == TRUE)
    {
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenCalendar();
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
                ShowTalkMessage(gText_CollectibleEvent_MountainCottageCalendarJewelOfTruth_JewelFound);
                VarSet(VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED, TRUE);
                CloseTalkWindow();
                VarSet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT, VarGet(VAR_JEWELS_OF_TRUTH_FOUND_COUNT) + 1);
            }
            else
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_CollectibleEvent_MountainCottageCalendarJewelOfTruth_InventoryFull);
                CloseTalkWindow();
            }
        }
        else
        {
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenCalendar();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
    }
}
