#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0348_MineEvent_ReturnToMothersHillDispatcher(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        JumpToScript(EventScript_1045_LocationTransition_ReturnToMothersHillWithRivalEventDispatch);
    }
}
