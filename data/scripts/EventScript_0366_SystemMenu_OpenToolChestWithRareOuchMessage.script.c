#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0366_SystemMenu_OpenToolChestWithRareOuchMessage.h"

void EventScript_0366_SystemMenu_OpenToolChestWithRareOuchMessage(void)
{
    int var_0;
    PrepareToolChestMenuTransition();
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenToolChest();
    PrepareToolChestMenuTransition();
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RestoreAfterToolChestMenu();
    var_0 = RandomIntInclusive(0, 65535);
    if (var_0 == 0)
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_SystemMenu_OpenToolChestWithRareOuchMessage);
    }
}
