#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0222_LocationInteraction_InspectChickenCoopChickenSlot05FeedBox.h"

void EventScript_0222_LocationInteraction_InspectChickenCoopChickenSlot05FeedBox(void)
{
    int var_0;
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped() && GetPlayerHeldArticleId() == ITEM_ARTICLE_CHICKEN_FEED)
    {
        var_0 = TRUE;
    }
    if (var_0 && !IsChickenFeedTroughFilled(CHICKEN_COOP_FEED_TROUGH_SLOT_05))
    {
        UsePlayerHeldItem();
        FillChickenFeedTrough(CHICKEN_COOP_FEED_TROUGH_SLOT_05);
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopChickenSlot05FeedBox);
        CloseTalkWindow();
    }
}
