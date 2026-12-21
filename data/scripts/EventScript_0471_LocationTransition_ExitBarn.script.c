#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0471_LocationTransition_ExitBarn(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARM, X(504), Y(120));
        SetEntityPosition(ENTITY_PLAYER, X(504), Y(120), FACING_DOWN);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
