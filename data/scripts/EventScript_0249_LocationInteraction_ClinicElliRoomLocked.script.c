#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0249_LocationInteraction_ClinicElliRoomLocked.h"

void EventScript_0249_LocationInteraction_ClinicElliRoomLocked(void)
{
    int var_0;
    var_0 = FALSE;
    if (GetNpcFriendship(ENTITY_ELLI) <= 100)
    {
        var_0 = FALSE;
    }
    else
    {
        if (GetNpcFriendship(ENTITY_ELLI) > 100)
        {
            var_0 = FALSE;
            if (GetNpcFriendship(ENTITY_ELLI) > 200)
            {
                var_0 = TRUE;
            }
        }
    }
    if (var_0 == TRUE)
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        OpenDoor(DOOR_CLINIC_ELLI_ROOM);
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_ClinicElliRoomLocked);
        CloseTalkWindow();
    }
}
