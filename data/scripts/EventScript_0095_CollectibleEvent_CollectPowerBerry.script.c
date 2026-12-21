#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0095_CollectibleEvent_CollectPowerBerry.h"

void EventScript_0095_CollectibleEvent_CollectPowerBerry(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_COLLECT_POWER_BERRY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_CollectibleEvent_CollectPowerBerry_YouFoundAPowerBerry);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                CloseTalkWindow();
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                ObtainPowerBerry();
                VarSet(VAR_COLLECT_POWER_BERRY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            }
            else
            {
                ShowTalkMessage(gText_CollectibleEvent_CollectPowerBerry_ButYourHandsAreAlreadyFull);
                CloseTalkWindow();
            }
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_CollectibleEvent_CollectPowerBerry_AlreadyCollected);
            CloseTalkWindow();
        }
    }
}
