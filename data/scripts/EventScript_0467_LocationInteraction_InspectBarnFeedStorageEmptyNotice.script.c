#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0467_LocationInteraction_InspectBarnFeedStorageEmptyNotice.h"

void EventScript_0467_LocationInteraction_InspectBarnFeedStorageEmptyNotice(void)
{
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped() && GetPlayerHeldArticleId() == ITEM_ARTICLE_ANIMAL_FODDER)
    {
        UsePlayerHeldItem();
        VarSet(VAR_BARN_STORED_FODDER, VarGet(VAR_BARN_STORED_FODDER) + 1);
    }
    else
    {
        if (VarGet(VAR_BARN_STORED_FODDER) == 0)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectBarnFeedStorageEmptyNotice);
            CloseTalkWindow();
        }
        else
        {
            SetPlayerHeldArticle(ITEM_ARTICLE_ANIMAL_FODDER);
            VarSet(VAR_BARN_STORED_FODDER, VarGet(VAR_BARN_STORED_FODDER) - 1);
        }
    }
}
