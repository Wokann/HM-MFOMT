#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0468_LocationInteraction_InspectBarnNorthPregnantAnimalFeedBox.h"

void EventScript_0468_LocationInteraction_InspectBarnNorthPregnantAnimalFeedBox(void)
{
    int var_0;
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped() && GetPlayerHeldArticleId() == ITEM_ARTICLE_ANIMAL_FODDER)
    {
        var_0 = TRUE;
    }
    if (var_0 && !IsBarnFeedTroughFilled(BARN_PREGNANCY_FEED_TROUGH_NORTH))
    {
        UsePlayerHeldItem();
        FillBarnFeedTrough(BARN_PREGNANCY_FEED_TROUGH_NORTH);
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectBarnNorthPregnantAnimalFeedBox);
        CloseTalkWindow();
    }
}
