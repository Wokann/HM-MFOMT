#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1301_FestivalEvent_HarvestFestival_Dialogue_Doug.h"

void EventScript_1301_FestivalEvent_HarvestFestival_Dialogue_Doug(void)
{
    if (HasMetNpc(ENTITY_DOUG) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_DOUG) == FALSE)
    {
        AddNpcFriendship(ENTITY_DOUG, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOUG);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Doug_ThatsStrangeITastedItA);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Doug_MmmAnythingIMakeIsBound);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    SetEntityFacing(ENTITY_DOUG, FACING_LEFT);
}
