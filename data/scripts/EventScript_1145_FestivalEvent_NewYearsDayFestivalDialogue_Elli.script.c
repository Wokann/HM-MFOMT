#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1145_FestivalEvent_NewYearsDayFestivalDialogue_Elli.h"

void EventScript_1145_FestivalEvent_NewYearsDayFestivalDialogue_Elli(void)
{
    if (HasMetNpc(ENTITY_ELLI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_FestivalEvent_NewYearsDayFestivalDialogue_Elli);
    ClearTalkPortrait();
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ELLI) == FALSE)
    {
        AddNpcFriendship(ENTITY_ELLI, 5);
    }
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_UP);
}
