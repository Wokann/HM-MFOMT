#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1152_FestivalEvent_NewYearsDayFestivalDialogue_May.h"

void EventScript_1152_FestivalEvent_NewYearsDayFestivalDialogue_May(void)
{
    if (HasMetNpc(ENTITY_MAY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MAY);
    }
    SetEntityFacing(ENTITY_MAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MAY);
    ShowTalkMessage(gText_FestivalEvent_NewYearsDayFestivalDialogue_May);
    ClearTalkPortrait();
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MAY) == FALSE)
    {
        AddNpcFriendship(ENTITY_MAY, 5);
    }
    MarkNpcSpokenTo(ENTITY_MAY);
    SetEntityFacing(ENTITY_MAY, FACING_DOWN);
}
