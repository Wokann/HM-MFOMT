#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1311_FestivalEvent_HarvestFestival_PreCookingDialogue_Sasha.h"

void EventScript_1311_FestivalEvent_HarvestFestival_PreCookingDialogue_Sasha(void)
{
    if (HasMetNpc(ENTITY_SASHA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_ANGRY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_FestivalEvent_HarvestFestival_PreCookingDialogue_Sasha);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_SASHA) == FALSE)
    {
        AddNpcFriendship(ENTITY_SASHA, 5);
    }
    SetEntityFacing(ENTITY_SASHA, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_SASHA);
}
