#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1313_FestivalEvent_HarvestFestival_PreCookingDialogue_Ann.h"

void EventScript_1313_FestivalEvent_HarvestFestival_PreCookingDialogue_Ann(void)
{
    if (HasMetNpc(ENTITY_ANN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FestivalEvent_HarvestFestival_PreCookingDialogue_Ann);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ANN) == FALSE)
    {
        AddNpcFriendship(ENTITY_ANN, 5);
    }
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_ANN);
}
