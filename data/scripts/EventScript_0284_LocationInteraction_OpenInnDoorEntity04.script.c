#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0284_LocationInteraction_OpenInnDoorEntity04(void)
{
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    OpenDoor(DOOR_INN_2F_EAST);
}
