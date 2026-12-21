#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1302_FestivalEvent_HarvestFestival_Dialogue_Ann.h"

void EventScript_1302_FestivalEvent_HarvestFestival_Dialogue_Ann(void)
{
    if (HasMetNpc(ENTITY_ANN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_ANN) == FALSE)
    {
        AddNpcFriendship(ENTITY_ANN, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ANN);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_AFRAID);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Ann_MyStomachIsntFullYetI);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Ann_OhhhIAteTooMuchAgain);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
}
