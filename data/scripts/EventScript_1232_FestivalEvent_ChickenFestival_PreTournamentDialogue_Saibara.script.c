#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1232_FestivalEvent_ChickenFestival_PreTournamentDialogue_Saibara.h"

void EventScript_1232_FestivalEvent_ChickenFestival_PreTournamentDialogue_Saibara(void)
{
    if (HasMetNpc(ENTITY_SAIBARA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SAIBARA);
    }
    SetEntityFacing(ENTITY_SAIBARA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_SAIBARA);
        ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PreTournamentDialogue_Saibara_NoPlayerEntryComment);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_SAIBARA);
        ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PreTournamentDialogue_Saibara_EncouragesPlayersEnteredChicken);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_SAIBARA) == FALSE)
    {
        AddNpcFriendship(ENTITY_SAIBARA, 5);
    }
    MarkNpcSpokenTo(ENTITY_SAIBARA);
    SetEntityFacing(ENTITY_SAIBARA, FACING_DOWN);
}
