#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0226_LocationInteraction_InspectChickenCoopFeedStorageEmptyNotice.h"

void EventScript_0226_LocationInteraction_InspectChickenCoopFeedStorageEmptyNotice(void)
{
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped() && GetPlayerHeldArticleId() == ITEM_ARTICLE_CHICKEN_FEED)
    {
        UsePlayerHeldItem();
        VarSet(VAR_COOP_STORED_CHICKEN_FEED, VarGet(VAR_COOP_STORED_CHICKEN_FEED) + 1);
    }
    else
    {
        if (VarGet(VAR_COOP_STORED_CHICKEN_FEED) == 0)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectChickenCoopFeedStorageEmptyNotice);
            CloseTalkWindow();
        }
        else
        {
            SetPlayerHeldArticle(ITEM_ARTICLE_CHICKEN_FEED);
            VarSet(VAR_COOP_STORED_CHICKEN_FEED, VarGet(VAR_COOP_STORED_CHICKEN_FEED) - 1);
        }
    }
}
