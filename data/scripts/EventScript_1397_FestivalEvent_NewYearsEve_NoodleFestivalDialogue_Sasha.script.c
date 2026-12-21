#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1397_FestivalEvent_NewYearsEve_NoodleFestivalDialogue_Sasha.h"

void EventScript_1397_FestivalEvent_NewYearsEve_NoodleFestivalDialogue_Sasha(void)
{
    if (HasMetNpc(ENTITY_SASHA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_FestivalEvent_NewYearsEve_NoodleFestivalDialogue_Sasha);
    ClearTalkPortrait();
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_SASHA) == FALSE)
    {
        AddNpcFriendship(ENTITY_SASHA, 5);
    }
    MarkNpcSpokenTo(ENTITY_SASHA);
    SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
}
