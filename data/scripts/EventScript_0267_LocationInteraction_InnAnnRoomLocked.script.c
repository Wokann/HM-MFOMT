#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0267_LocationInteraction_InnAnnRoomLocked.h"

void EventScript_0267_LocationInteraction_InnAnnRoomLocked(void)
{
    int var_0;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        if (GetNpcFriendship(ENTITY_ANN) <= 100)
        {
            var_0 = FALSE;
        }
        else
        {
            if (GetNpcFriendship(ENTITY_ANN) > 100)
            {
                var_0 = FALSE;
                if (GetNpcFriendship(ENTITY_ANN) > 200)
                {
                    var_0 = TRUE;
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            OpenDoor(DOOR_INN_ANN_ROOM);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationInteraction_InnAnnRoomLocked);
            CloseTalkWindow();
        }
    }
}
