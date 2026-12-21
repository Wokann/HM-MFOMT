#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0330_LocationInteraction_InspectLibrary2FEastBookshelf.h"

void EventScript_0330_LocationInteraction_InspectLibrary2FEastBookshelf(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ShowReferencePage(REFERENCE_PAGE_STAMINA_AND_FATIGUE);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_InspectLibrary2FEastBookshelf);
        CloseTalkWindow();
    }
}
