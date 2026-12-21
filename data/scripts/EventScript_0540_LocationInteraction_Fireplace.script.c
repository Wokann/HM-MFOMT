#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0540_LocationInteraction_Fireplace.h"

void EventScript_0540_LocationInteraction_Fireplace(void)
{
    int var_0, var_1, var_2;
    var_1 = VarGet(VAR_SEASON);
    var_2 = GetEntityMapId(ENTITY_PLAYER);
    var_0 = FALSE;
    if (!IsPlayerHoldingNothing())
    {
        if (IsFireplaceLitOnMap(var_2))
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
            {
                if (CanDiscardPlayerHeldArticle())
                {
                    var_0 = TRUE;
                }
            }
            else
            {
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    var_0 = TRUE;
                }
            }
        }
        else
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
            {
                if (GetPlayerHeldArticleId() == ITEM_ARTICLE_LUMBER || GetPlayerHeldArticleId() == ITEM_ARTICLE_BRANCHES)
                {
                    if (IsPlayerHeldItemWrapped() == TRUE)
                    {
                        var_0 = FALSE;
                    }
                    else
                    {
                        var_0 = TRUE;
                    }
                }
            }
        }
    }
    if (var_0)
    {
        UsePlayerHeldItem();
        if (IsFireplaceLitOnMap(var_2))
        {
            if (var_1 == SEASON_WINTER)
            {
                ChangePlayerStaminaAndFatigue(0, NEG(2));
            }
            else
            {
                if (var_1 == SEASON_SUMMER)
                {
                    ChangePlayerStaminaAndFatigue(0, 5);
                }
            }
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ADD_ITEM_TO_FIRE);
        }
        else
        {
            if (var_1 == SEASON_WINTER)
            {
                ChangePlayerStaminaAndFatigue(0, NEG(5));
            }
            else
            {
                if (var_1 == SEASON_SUMMER)
                {
                    ChangePlayerStaminaAndFatigue(0, 5);
                }
            }
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_LIGHT_FIREPLACE);
        }
        LightFireplaceOnMap(var_2);
        if (RandomIntInclusive(0, 255) == 0)
        {
            WaitFrames(30);
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationInteraction_Fireplace_ItsHot);
            CloseTalkWindow();
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_Fireplace_FireplaceLabel);
        CloseTalkWindow();
    }
}
