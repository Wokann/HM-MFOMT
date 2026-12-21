#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1167_FestivalEvent_SpringHorseRace_SpectatorDialogue_Karen.h"

void EventScript_1167_FestivalEvent_SpringHorseRace_SpectatorDialogue_Karen(void)
{
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAREN);
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Karen_IHaveAKnackForPicking);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Karen_ImExpectingAGoodRaceFrom);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_KAREN) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAREN, 5);
    }
    MarkNpcSpokenTo(ENTITY_KAREN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
}
