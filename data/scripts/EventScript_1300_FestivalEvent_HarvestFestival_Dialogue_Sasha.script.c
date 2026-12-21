#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1300_FestivalEvent_HarvestFestival_Dialogue_Sasha.h"

void EventScript_1300_FestivalEvent_HarvestFestival_Dialogue_Sasha(void)
{
    if (HasMetNpc(ENTITY_SASHA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_SASHA) == FALSE)
    {
        AddNpcFriendship(ENTITY_SASHA, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_SASHA);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Sasha_IBetItsKarensFaultAgain);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Sasha_ThankGoodnessNoOnePutIn);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    SetEntityFacing(ENTITY_SASHA, FACING_LEFT);
}
