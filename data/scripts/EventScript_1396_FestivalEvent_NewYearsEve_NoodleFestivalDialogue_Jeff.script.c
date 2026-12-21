#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1396_FestivalEvent_NewYearsEve_NoodleFestivalDialogue_Jeff.h"

void EventScript_1396_FestivalEvent_NewYearsEve_NoodleFestivalDialogue_Jeff(void)
{
    if (HasMetNpc(ENTITY_JEFF) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_JEFF);
    }
    SetEntityFacing(ENTITY_JEFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_FestivalEvent_NewYearsEve_NoodleFestivalDialogue_Jeff);
    ClearTalkPortrait();
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_JEFF) == FALSE)
    {
        AddNpcFriendship(ENTITY_JEFF, 5);
    }
    MarkNpcSpokenTo(ENTITY_JEFF);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
}
