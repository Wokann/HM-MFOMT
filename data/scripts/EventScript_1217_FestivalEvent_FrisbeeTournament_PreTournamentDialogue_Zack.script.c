#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1217_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Zack.h"

void EventScript_1217_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Zack(void)
{
    if (HasMetNpc(ENTITY_ZACK) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ZACK);
    }
    SetEntityFacing(ENTITY_ZACK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    if (VarGet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ZACK);
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Zack_NoPlayerEntryComment);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ZACK);
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PreTournamentDialogue_Zack_EncouragesPlayerEntry);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ZACK) == FALSE)
    {
        AddNpcFriendship(ENTITY_ZACK, 5);
    }
    MarkNpcSpokenTo(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
}
