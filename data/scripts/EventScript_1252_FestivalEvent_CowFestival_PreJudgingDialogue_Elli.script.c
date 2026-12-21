#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1252_FestivalEvent_CowFestival_PreJudgingDialogue_Elli.h"

void EventScript_1252_FestivalEvent_CowFestival_PreJudgingDialogue_Elli(void)
{
    if (HasMetNpc(ENTITY_ELLI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ELLI);
    if (VarGet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PreJudgingDialogue_Elli_AllTheCowsAreSoCute);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PreJudgingDialogue_Elli_IBetThatCowOfYours);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ELLI) == FALSE)
    {
        AddNpcFriendship(ENTITY_ELLI, 5);
    }
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
}
