#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1047_MineEvent_ReturnToSurfaceChoice.h"

void EventScript_1047_MineEvent_ReturnToSurfaceChoice(void)
{
    int var_0;
    OpenTalkWindow();
    var_0 = ShowTalkPromptWith2Choices(gText_MineEvent_ReturnToSurfaceChoice_ChoiceReturnToSurface, gText_MineEvent_ReturnToSurfaceChoice_Yes, gText_MineEvent_ReturnToSurfaceChoice_No);
    CloseTalkWindow();
    switch (var_0)
    {
        case PROMPT_CHOICE_OPTION_1:
            JumpToScript(EventScript_1045_LocationTransition_ReturnToMothersHillWithRivalEventDispatch);
            break;
        case PROMPT_CHOICE_OPTION_2:
            break;
    }
}
