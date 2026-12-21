#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1196_FestivalEvent_CookingFestival_PostJudgingDialogue_Lillia.h"

void EventScript_1196_FestivalEvent_CookingFestival_PostJudgingDialogue_Lillia(void)
{
    if (HasMetNpc(ENTITY_LILLIA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_LILLIA);
    }
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PostJudgingDialogue_Lillia);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_LILLIA) == FALSE)
    {
        AddNpcFriendship(ENTITY_LILLIA, 5);
    }
    SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_LILLIA);
}
