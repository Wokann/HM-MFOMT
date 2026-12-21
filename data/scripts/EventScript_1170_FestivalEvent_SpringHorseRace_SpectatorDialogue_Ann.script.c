#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1170_FestivalEvent_SpringHorseRace_SpectatorDialogue_Ann.h"

void EventScript_1170_FestivalEvent_SpringHorseRace_SpectatorDialogue_Ann(void)
{
    if (HasMetNpc(ENTITY_ANN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ANN);
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Ann_HorsesFromYodelFarmAreRacing);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Ann_AnnCheersForTheRace);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ANN) == FALSE)
    {
        AddNpcFriendship(ENTITY_ANN, 5);
    }
    MarkNpcSpokenTo(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
}
