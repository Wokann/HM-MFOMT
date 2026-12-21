#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1299_FestivalEvent_HarvestFestival_Dialogue_Karen.h"

void EventScript_1299_FestivalEvent_HarvestFestival_Dialogue_Karen(void)
{
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_KAREN) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAREN, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAREN);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Karen_ItWasntMeIDecidedNot);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Karen_IAccidentallyDroppedTheWholeJar);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
}
