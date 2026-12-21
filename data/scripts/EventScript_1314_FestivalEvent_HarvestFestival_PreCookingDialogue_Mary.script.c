#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1314_FestivalEvent_HarvestFestival_PreCookingDialogue_Mary.h"

void EventScript_1314_FestivalEvent_HarvestFestival_PreCookingDialogue_Mary(void)
{
    if (HasMetNpc(ENTITY_MARY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MARY);
    }
    SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_ANGRY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_FestivalEvent_HarvestFestival_PreCookingDialogue_Mary);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MARY) == FALSE)
    {
        AddNpcFriendship(ENTITY_MARY, 5);
    }
    SetEntityFacing(ENTITY_MARY, FACING_UP);
    MarkNpcSpokenTo(ENTITY_MARY);
}
