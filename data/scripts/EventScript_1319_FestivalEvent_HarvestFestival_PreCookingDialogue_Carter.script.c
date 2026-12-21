#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1319_FestivalEvent_HarvestFestival_PreCookingDialogue_Carter.h"

void EventScript_1319_FestivalEvent_HarvestFestival_PreCookingDialogue_Carter(void)
{
    if (HasMetNpc(ENTITY_CARTER) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_CARTER);
    }
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_FestivalEvent_HarvestFestival_PreCookingDialogue_Carter);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_CARTER) == FALSE)
    {
        AddNpcFriendship(ENTITY_CARTER, 5);
    }
    SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_CARTER);
}
