#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0473_LocationInteraction_InspectShipmentBoxInstructions.h"

void EventScript_0473_LocationInteraction_InspectShipmentBoxInstructions(void)
{
    if (IsPlayerHoldingNothing())
    {
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_InspectShipmentBoxInstructions);
        CloseTalkWindow();
    }
    else
    {
        if (TryShipPlayerHeldItem())
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_SHIPMENT_DEPOSIT);
            StartShipmentBoxDepositAnimation();
        }
    }
}
