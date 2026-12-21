#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1351_FestivalEvent_SheepFestival_PreJudgingDialogue_Thomas.h"

void EventScript_1351_FestivalEvent_SheepFestival_PreJudgingDialogue_Thomas(void)
{
    if (HasMetNpc(ENTITY_THOMAS) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_THOMAS);
    }
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PreJudgingDialogue_Thomas_TheseSheepAllLookSoWell);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PreJudgingDialogue_Thomas_IHopeYourSheepWins);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_THOMAS) == FALSE)
    {
        AddNpcFriendship(ENTITY_THOMAS, 5);
    }
    MarkNpcSpokenTo(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
}
