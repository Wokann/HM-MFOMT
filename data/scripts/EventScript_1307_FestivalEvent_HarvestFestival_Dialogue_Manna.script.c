#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1307_FestivalEvent_HarvestFestival_Dialogue_Manna.h"

void EventScript_1307_FestivalEvent_HarvestFestival_Dialogue_Manna(void)
{
    if (HasMetNpc(ENTITY_MANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_MANNA) == FALSE)
    {
        AddNpcFriendship(ENTITY_MANNA, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_MANNA);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
        ShowSlowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Manna_PlayerDoYouHaveAnyWater);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
        ShowSlowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Manna_ItWasAnnaWhoPutIn);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
}
