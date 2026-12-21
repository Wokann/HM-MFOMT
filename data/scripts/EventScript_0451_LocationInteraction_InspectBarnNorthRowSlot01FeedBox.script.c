#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0451_LocationInteraction_InspectBarnNorthRowSlot01FeedBox.h"

void EventScript_0451_LocationInteraction_InspectBarnNorthRowSlot01FeedBox(void)
{
    int var_0;
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped() && GetPlayerHeldArticleId() == ITEM_ARTICLE_ANIMAL_FODDER)
    {
        var_0 = TRUE;
    }
    if (var_0 && !IsBarnFeedTroughFilled(BARN_FEED_TROUGH_NORTH_ROW_SLOT_01))
    {
        UsePlayerHeldItem();
        FillBarnFeedTrough(BARN_FEED_TROUGH_NORTH_ROW_SLOT_01);
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectBarnNorthRowSlot01FeedBox);
        CloseTalkWindow();
    }
}
