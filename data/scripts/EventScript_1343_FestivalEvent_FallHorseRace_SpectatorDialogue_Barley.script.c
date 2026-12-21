#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1343_FestivalEvent_FallHorseRace_SpectatorDialogue_Barley.h"

void EventScript_1343_FestivalEvent_FallHorseRace_SpectatorDialogue_Barley(void)
{
    if (HasMetNpc(ENTITY_BARLEY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_BARLEY);
    }
    SetEntityFacing(ENTITY_BARLEY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_FallHorseRace_SpectatorDialogue_Barley_ILookForwardToThisDay);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_FallHorseRace_SpectatorDialogue_Barley_YoureRacingMyAdviceIsTo);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
    {
        AddNpcFriendship(ENTITY_BARLEY, 5);
    }
    MarkNpcSpokenTo(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
}
