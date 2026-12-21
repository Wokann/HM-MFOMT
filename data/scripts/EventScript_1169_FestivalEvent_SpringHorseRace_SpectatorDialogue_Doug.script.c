#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1169_FestivalEvent_SpringHorseRace_SpectatorDialogue_Doug.h"

void EventScript_1169_FestivalEvent_SpringHorseRace_SpectatorDialogue_Doug(void)
{
    if (HasMetNpc(ENTITY_DOUG) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Doug_IAlwaysGetExcitedAboutThe);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Doug_IfYoureGoingToCompeteYou);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_DOUG) == FALSE)
    {
        AddNpcFriendship(ENTITY_DOUG, 5);
    }
    MarkNpcSpokenTo(ENTITY_DOUG);
    SetEntityFacing(ENTITY_DOUG, FACING_LEFT);
}
