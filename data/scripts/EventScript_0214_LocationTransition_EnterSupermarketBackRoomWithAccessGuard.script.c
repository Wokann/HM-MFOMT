#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0214_LocationTransition_EnterSupermarketBackRoomWithAccessGuard.h"

void EventScript_0214_LocationTransition_EnterSupermarketBackRoomWithAccessGuard(void)
{
    int var_0;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        if (VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            var_0 = FALSE;
        }
        else
        {
            if (GetEntityMapId(ENTITY_SASHA) == MAP_SUPERMARKET_BACK_ROOM)
            {
                if (GetNpcFriendship(ENTITY_SASHA) <= 100)
                {
                    var_0 = FALSE;
                }
                else
                {
                    if (GetNpcFriendship(ENTITY_SASHA) > 100)
                    {
                        var_0 = TRUE;
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            OpenDoor(DOOR_SUPERMARKET_BACK_ROOM);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_SUPERMARKET_BACK_ROOM, X(92), Y(320));
            SetEntityPosition(ENTITY_PLAYER, X(92), Y(320), FACING_UP);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterSupermarketBackRoomWithAccessGuard_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
