#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1318_FestivalEvent_HarvestFestival_PreCookingDialogue_Manna.h"

void EventScript_1318_FestivalEvent_HarvestFestival_PreCookingDialogue_Manna(void)
{
    if (HasMetNpc(ENTITY_MANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_FestivalEvent_HarvestFestival_PreCookingDialogue_Manna);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MANNA) == FALSE)
    {
        AddNpcFriendship(ENTITY_MANNA, 5);
    }
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    MarkNpcSpokenTo(ENTITY_MANNA);
}
