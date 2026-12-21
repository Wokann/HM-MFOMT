#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0225_LocationInteraction_InspectChickenCoopChickenSlot08FeedBox.h"

void EventScript_0225_LocationInteraction_InspectChickenCoopChickenSlot08FeedBox(void)
{
    int var_0;
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped() && GetPlayerHeldArticleId() == ITEM_ARTICLE_CHICKEN_FEED)
    {
        var_0 = TRUE;
    }
    if (var_0 && !IsChickenFeedTroughFilled(CHICKEN_COOP_FEED_TROUGH_SLOT_08))
    {
        UsePlayerHeldItem();
        FillChickenFeedTrough(CHICKEN_COOP_FEED_TROUGH_SLOT_08);
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopChickenSlot08FeedBox);
        CloseTalkWindow();
    }
}
