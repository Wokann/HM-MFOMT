#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1200_FestivalEvent_CookingFestival_PostJudgingDialogue_Karen.h"

void EventScript_1200_FestivalEvent_CookingFestival_PostJudgingDialogue_Karen(void)
{
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PostJudgingDialogue_Karen);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_KAREN) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAREN, 5);
    }
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_KAREN);
}
