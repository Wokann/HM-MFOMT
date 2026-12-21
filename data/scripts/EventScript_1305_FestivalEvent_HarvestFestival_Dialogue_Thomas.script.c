#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1305_FestivalEvent_HarvestFestival_Dialogue_Thomas.h"

void EventScript_1305_FestivalEvent_HarvestFestival_Dialogue_Thomas(void)
{
    if (HasMetNpc(ENTITY_THOMAS) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_THOMAS);
    }
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToToday(ENTITY_THOMAS) == FALSE)
    {
        AddNpcFriendship(ENTITY_THOMAS, 5);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    if (VarGet(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED) == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Thomas_CommentsAfterAcceptedPlayerContribution);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_THOMAS);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_HarvestFestival_Dialogue_Thomas_CommentsWithoutAcceptedPlayerContribution);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_THOMAS);
    }
    SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
}
