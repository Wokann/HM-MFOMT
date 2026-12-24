#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0357_LocationInteraction_OpenFarmhouseDiary(void)
{
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenDiary();
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
