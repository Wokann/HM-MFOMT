#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0329_LocationInteraction_InspectLibrary2FWestBookshelf.h"

void EventScript_0329_LocationInteraction_InspectLibrary2FWestBookshelf(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ShowReferencePage(REFERENCE_PAGE_HARVEST_SPRITE_HELP);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_InspectLibrary2FWestBookshelf);
        CloseTalkWindow();
    }
}
