#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0362_SystemMenu_OpenShelf(void)
{
    PrepareRecipeMenuTransition();
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenShelf();
    PrepareRecipeMenuTransition();
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RestoreAfterRecipeMenu();
}
