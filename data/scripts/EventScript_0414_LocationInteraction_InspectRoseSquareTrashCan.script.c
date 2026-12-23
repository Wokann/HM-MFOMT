#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0414_LocationInteraction_InspectRoseSquareTrashCan.h"

void EventScript_0414_LocationInteraction_InspectRoseSquareTrashCan(void)
{
    int var_0;
    if (IsPlayerHoldingNothing() == TRUE)
    {
        var_0 = TRUE;
    }
    else
    {
        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_BASKET || GetPlayerHeldItemKind() == HELD_ITEM_KIND_DOG)
        {
            var_0 = TRUE;
        }
        else
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
            {
                if (!CanDiscardPlayerHeldArticle())
                {
                    var_0 = TRUE;
                }
                else
                {
                    var_0 = FALSE;
                }
            }
            else
            {
                var_0 = FALSE;
            }
        }
    }
    if (var_0 == TRUE)
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectRoseSquareTrashCan);
        CloseTalkWindow();
    }
    else
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROW_ITEM);
        UsePlayerHeldItem();
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_SHIPMENT_DEPOSIT);
    }
}
