#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1147_FestivalEvent_NewYearsDayFestivalDialogue_Duke.h"

void EventScript_1147_FestivalEvent_NewYearsDayFestivalDialogue_Duke(void)
{
    if (HasMetNpc(ENTITY_DUKE) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DUKE);
    }
    SetEntityFacing(ENTITY_DUKE, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_FestivalEvent_NewYearsDayFestivalDialogue_Duke);
    ClearTalkPortrait();
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_DUKE) == FALSE)
    {
        AddNpcFriendship(ENTITY_DUKE, 5);
    }
    MarkNpcSpokenTo(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
}
