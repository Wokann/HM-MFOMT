#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1176_FestivalEvent_SpringHorseRace_SpectatorDialogue_May.h"

void EventScript_1176_FestivalEvent_SpringHorseRace_SpectatorDialogue_May(void)
{
    if (HasMetNpc(ENTITY_MAY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MAY);
    }
    SetEntityFacing(ENTITY_MAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_MAY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_May_ThereAreSoManyPrettyHorses);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MAY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_MAY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_May_HorseIsGoingToRunToo);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MAY) == FALSE)
    {
        AddNpcFriendship(ENTITY_MAY, 5);
    }
    MarkNpcSpokenTo(ENTITY_MAY);
    SetEntityFacing(ENTITY_MAY, FACING_RIGHT);
}
