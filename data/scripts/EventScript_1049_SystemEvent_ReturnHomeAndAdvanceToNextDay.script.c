#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1049_SystemEvent_ReturnHomeAndAdvanceToNextDay(void)
{
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RelocateEntityToMap(ENTITY_PLAYER, MAP_FARMHOUSE, X(0), Y(0));
    ClearPreservedPlayerLocation();
    JumpToScript(EventScript_1048_SystemEvent_AdvanceToNextDay);
}
