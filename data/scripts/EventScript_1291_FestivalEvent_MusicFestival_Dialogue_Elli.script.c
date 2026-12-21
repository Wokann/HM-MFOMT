#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1291_FestivalEvent_MusicFestival_Dialogue_Elli.h"

void EventScript_1291_FestivalEvent_MusicFestival_Dialogue_Elli(void)
{
    if (HasMetNpc(ENTITY_ELLI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_FestivalEvent_MusicFestival_Dialogue_Elli);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ELLI) == FALSE)
    {
        AddNpcFriendship(ENTITY_ELLI, 5);
    }
    SetEntityFacing(ENTITY_ELLI, FACING_UP);
    MarkNpcSpokenTo(ENTITY_ELLI);
}
