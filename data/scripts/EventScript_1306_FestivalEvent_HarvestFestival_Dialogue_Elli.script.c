#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1306_FestivalEvent_HarvestFestival_Dialogue_Elli.h"

void EventScript_1306_FestivalEvent_HarvestFestival_Dialogue_Elli(void)
{
    if (HasMetNpc(ENTITY_ELLI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_ELLI) == FALSE)
    {
        AddNpcFriendship(ENTITY_ELLI, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ELLI);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Elli_CommentsAfterAcceptedPlayerContribution);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Elli_CommentsWithoutAcceptedPlayerContribution);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
}
