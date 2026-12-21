#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1207_FestivalEvent_CookingFestival_PostJudgingDialogue_Gotz.h"

void EventScript_1207_FestivalEvent_CookingFestival_PostJudgingDialogue_Gotz(void)
{
    if (HasMetNpc(ENTITY_GOTZ) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_GOTZ);
    }
    SetEntityFacing(ENTITY_GOTZ, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PostJudgingDialogue_Gotz);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_GOTZ) == FALSE)
    {
        AddNpcFriendship(ENTITY_GOTZ, 5);
    }
    SetEntityFacing(ENTITY_GOTZ, FACING_UP);
    MarkNpcSpokenTo(ENTITY_GOTZ);
}
