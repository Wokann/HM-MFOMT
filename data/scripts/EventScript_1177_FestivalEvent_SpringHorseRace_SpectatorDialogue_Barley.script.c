#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1177_FestivalEvent_SpringHorseRace_SpectatorDialogue_Barley.h"

void EventScript_1177_FestivalEvent_SpringHorseRace_SpectatorDialogue_Barley(void)
{
    if (HasMetNpc(ENTITY_BARLEY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_BARLEY);
    }
    SetEntityFacing(ENTITY_BARLEY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Barley_IWaitForThisDayThe);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_SpringHorseRace_SpectatorDialogue_Barley_SoYoureCompetingJustRelaxAnd);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
    {
        AddNpcFriendship(ENTITY_BARLEY, 5);
    }
    MarkNpcSpokenTo(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
}
