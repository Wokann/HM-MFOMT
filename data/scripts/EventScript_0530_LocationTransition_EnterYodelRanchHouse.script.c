#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0530_LocationTransition_EnterYodelRanchHouse(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_YODEL_RANCH_HOUSE_1F, X(40), Y(208));
        SetEntityPosition(ENTITY_PLAYER, X(40), Y(208), FACING_UP);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
