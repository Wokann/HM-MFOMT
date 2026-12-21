#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1294_FestivalEvent_MusicFestival_Dialogue_May.h"

void EventScript_1294_FestivalEvent_MusicFestival_Dialogue_May(void)
{
    if (HasMetNpc(ENTITY_MAY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MAY);
    }
    SetEntityFacing(ENTITY_MAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MAY);
    ShowTalkMessage(gText_FestivalEvent_MusicFestival_Dialogue_May);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MAY) == FALSE)
    {
        AddNpcFriendship(ENTITY_MAY, 5);
    }
    SetEntityFacing(ENTITY_MAY, FACING_UP);
    MarkNpcSpokenTo(ENTITY_MAY);
}
