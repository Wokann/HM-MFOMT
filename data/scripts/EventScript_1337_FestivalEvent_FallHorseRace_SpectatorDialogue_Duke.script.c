#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1337_FestivalEvent_FallHorseRace_SpectatorDialogue_Duke.h"

void EventScript_1337_FestivalEvent_FallHorseRace_SpectatorDialogue_Duke(void)
{
    if (HasMetNpc(ENTITY_DUKE) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DUKE);
    }
    SetEntityFacing(ENTITY_DUKE, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
        SetTalkNameplateCharacter(ENTITY_DUKE);
        ShowTalkMessage(gText_FestivalEvent_FallHorseRace_SpectatorDialogue_Duke_HaveYouPlacedYourBetWith);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
        SetTalkNameplateCharacter(ENTITY_DUKE);
        ShowTalkMessage(gText_FestivalEvent_FallHorseRace_SpectatorDialogue_Duke_IllBeBettingOnYouSo);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_DUKE) == FALSE)
    {
        AddNpcFriendship(ENTITY_DUKE, 5);
    }
    MarkNpcSpokenTo(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
}
