#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0472_LocationInteraction_InspectYarnMakerPlaceWoolInHere.h"

void EventScript_0472_LocationInteraction_InspectYarnMakerPlaceWoolInHere(void)
{
    int var_0, var_1;
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped())
    {
        var_1 = GetPlayerHeldArticleId();
        switch (var_1)
        {
            case ITEM_ARTICLE_WOOL_S:
            case ITEM_ARTICLE_WOOL_M:
            case ITEM_ARTICLE_WOOL_L:
            case ITEM_ARTICLE_WOOL_G:
            case ITEM_ARTICLE_WOOL_P:
            case ITEM_ARTICLE_WOOL_X:
                var_0 = TRUE;
                break;
        }
    }
    if (var_0)
    {
        UsePlayerHeldItem();
        switch (var_1)
        {
            case ITEM_ARTICLE_WOOL_S:
                SetPlayerHeldArticle(ITEM_ARTICLE_YARN_S);
                break;
            case ITEM_ARTICLE_WOOL_M:
                SetPlayerHeldArticle(ITEM_ARTICLE_YARN_M);
                break;
            case ITEM_ARTICLE_WOOL_L:
                SetPlayerHeldArticle(ITEM_ARTICLE_YARN_L);
                break;
            case ITEM_ARTICLE_WOOL_G:
                SetPlayerHeldArticle(ITEM_ARTICLE_YARN_G);
                break;
            case ITEM_ARTICLE_WOOL_P:
                SetPlayerHeldArticle(ITEM_ARTICLE_YARN_P);
                break;
            case ITEM_ARTICLE_WOOL_X:
                SetPlayerHeldArticle(ITEM_ARTICLE_YARN_X);
                break;
        }
    }
    else
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectYarnMakerPlaceWoolInHere);
        CloseTalkWindow();
    }
}
