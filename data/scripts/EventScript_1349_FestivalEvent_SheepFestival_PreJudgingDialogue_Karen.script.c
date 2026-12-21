#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1349_FestivalEvent_SheepFestival_PreJudgingDialogue_Karen.h"

void EventScript_1349_FestivalEvent_SheepFestival_PreJudgingDialogue_Karen(void)
{
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAREN);
    }
    SetEntityFacing(ENTITY_KAREN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAREN);
    if (VarGet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PreJudgingDialogue_Karen_CameToLookAtTheSheep);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PreJudgingDialogue_Karen_IBetYourSheepWillWin);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_KAREN) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAREN, 5);
    }
    MarkNpcSpokenTo(ENTITY_KAREN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
}
