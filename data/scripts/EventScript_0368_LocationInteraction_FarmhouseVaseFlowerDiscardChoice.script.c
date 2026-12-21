#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0368_LocationInteraction_FarmhouseVaseFlowerDiscardChoice.h"

void EventScript_0368_LocationInteraction_FarmhouseVaseFlowerDiscardChoice(void)
{
    int var_0, var_1, var_2;
    var_1 = FALSE;
    if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && !IsPlayerHeldItemWrapped())
    {
        var_2 = GetPlayerHeldArticleId();
        switch (var_2)
        {
            case ITEM_ARTICLE_FLOWER_MOON_DROP:
            case ITEM_ARTICLE_FLOWER_PINK_CAT:
            case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
            case ITEM_ARTICLE_FLOWER_MAGIC_RED:
            case ITEM_ARTICLE_FLOWER_TOY:
                var_1 = TRUE;
                break;
        }
    }
    if (var_1)
    {
        if (IsPlayerHeldItemWrapped() == TRUE)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationInteraction_FarmhouseVaseFlowerDiscardChoice_VaseInspection);
            CloseTalkWindow();
            return;
        }
        else
        {
            if (GetVaseArticleId() != NEG(-ITEM_ARTICLE_NOT_PRESENT))
            {
                OpenTalkWindow();
                var_0 = ShowTalkPromptWith2Choices(gText_LocationInteraction_FarmhouseVaseFlowerDiscardChoice_ConfirmDiscardFlowers, gText_LocationInteraction_FarmhouseVaseFlowerDiscardChoice_Yes, gText_LocationInteraction_FarmhouseVaseFlowerDiscardChoice_No);
                CloseTalkWindow();
                switch (var_0)
                {
                    case PROMPT_CHOICE_OPTION_1:
                        UsePlayerHeldItem();
                        SetVaseArticleId(var_2);
                        break;
                    case PROMPT_CHOICE_OPTION_2:
                        return;
                    script_dead_jump:
                }
            }
            else
            {
                UsePlayerHeldItem();
                SetVaseArticleId(var_2);
            }
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_FarmhouseVaseFlowerDiscardChoice_VaseInspection);
        CloseTalkWindow();
    }
}
