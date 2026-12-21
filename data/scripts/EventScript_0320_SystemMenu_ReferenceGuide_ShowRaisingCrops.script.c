#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0320_SystemMenu_ReferenceGuide_ShowRaisingCrops(void)
{
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowReferencePage(REFERENCE_PAGE_RAISING_CROPS);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
