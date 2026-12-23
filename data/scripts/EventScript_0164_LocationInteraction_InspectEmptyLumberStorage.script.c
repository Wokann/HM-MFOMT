#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0164_LocationInteraction_InspectEmptyLumberStorage.h"

void EventScript_0164_LocationInteraction_InspectEmptyLumberStorage(void)
{
    int var_0;
    var_0 = VarGet(VAR_FARM_STORED_LUMBER);
    if (IsPlayerRidingHorse())
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectEmptyLumberStorage_Label);
        CloseTalkWindow();
        return;
    }
    if (IsPlayerHoldingNothing())
    {
        if (var_0 == 0)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectEmptyLumberStorage_TheresNoLumberInTheWoodbin);
            CloseTalkWindow();
        }
        else
        {
            SetPlayerHeldArticle(ITEM_ARTICLE_LUMBER);
            VarSet(VAR_FARM_STORED_LUMBER, var_0 - 1);
        }
    }
    else
    {
        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && GetPlayerHeldArticleId() == ITEM_ARTICLE_LUMBER)
        {
            if (IsPlayerHeldItemWrapped() == TRUE)
            {
                return;
            }
            else
            {
                UsePlayerHeldItem();
                VarSet(VAR_FARM_STORED_LUMBER, var_0 + 1);
            }
        }
        else
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationInteraction_InspectEmptyLumberStorage_Label);
            CloseTalkWindow();
        }
    }
}
