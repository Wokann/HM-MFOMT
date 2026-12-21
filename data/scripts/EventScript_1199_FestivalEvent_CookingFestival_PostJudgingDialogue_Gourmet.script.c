#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1199_FestivalEvent_CookingFestival_PostJudgingDialogue_Gourmet.h"

void EventScript_1199_FestivalEvent_CookingFestival_PostJudgingDialogue_Gourmet(void)
{
    if (HasMetNpc(ENTITY_GOURMET) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_GOURMET);
    }
    SetEntityFacing(ENTITY_GOURMET, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PostJudgingDialogue_Gourmet);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_GOURMET) == FALSE)
    {
        AddNpcFriendship(ENTITY_GOURMET, 5);
    }
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_GOURMET);
}
