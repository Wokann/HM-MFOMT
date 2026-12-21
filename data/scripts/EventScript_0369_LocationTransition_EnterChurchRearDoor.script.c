#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0369_LocationTransition_EnterChurchRearDoor(void)
{
    int var_0;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        var_0 = VarGet(VAR_HOUR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_CHURCH, X(308), Y(64));
        SetEntityPosition(ENTITY_PLAYER, X(308), Y(64), FACING_DOWN);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
        if (var_0 >= 22 && var_0 <= 23 || var_0 >= 0 && var_0 < 6)
        {
            VarSet(VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            JumpToScript(EventScript_0789_NPCEvent_Carter_PlayerSneaksPastSleepingCarter);
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
