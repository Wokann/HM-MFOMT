#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0268_LocationInteraction_InnDougRoomLocked.h"

void EventScript_0268_LocationInteraction_InnDougRoomLocked(void)
{
    int var_0;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        if (GetNpcFriendship(ENTITY_DOUG) <= 100)
        {
            var_0 = FALSE;
        }
        else
        {
            if (GetNpcFriendship(ENTITY_DOUG) > 100)
            {
                var_0 = FALSE;
                if (GetNpcFriendship(ENTITY_DOUG) > 200)
                {
                    var_0 = TRUE;
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            OpenDoor(DOOR_INN_DOUG_ROOM);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationInteraction_InnDougRoomLocked);
            CloseTalkWindow();
        }
    }
}
