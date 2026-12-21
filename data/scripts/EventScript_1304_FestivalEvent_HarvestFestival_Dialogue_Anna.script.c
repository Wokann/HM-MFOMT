#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1304_FestivalEvent_HarvestFestival_Dialogue_Anna.h"

void EventScript_1304_FestivalEvent_HarvestFestival_Dialogue_Anna(void)
{
    if (HasMetNpc(ENTITY_ANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANNA);
    }
    SetEntityFacing(ENTITY_ANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_ANNA) == FALSE)
    {
        AddNpcFriendship(ENTITY_ANNA, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ANNA);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_ANNA_AFRAID);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Anna_CommentsAfterAcceptedPlayerContribution);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ANNA);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Anna_CommentsWithoutAcceptedPlayerContribution);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ANNA);
    }
    SetEntityFacing(ENTITY_ANNA, FACING_DOWN);
}
