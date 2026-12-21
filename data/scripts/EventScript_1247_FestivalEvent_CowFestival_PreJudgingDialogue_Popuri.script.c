#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1247_FestivalEvent_CowFestival_PreJudgingDialogue_Popuri.h"

void EventScript_1247_FestivalEvent_CowFestival_PreJudgingDialogue_Popuri(void)
{
    if (HasMetNpc(ENTITY_POPURI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PreJudgingDialogue_Popuri_NoPlayerEntryComment);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PreJudgingDialogue_Popuri_EncouragesPlayerEntry);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_POPURI) == FALSE)
    {
        AddNpcFriendship(ENTITY_POPURI, 5);
    }
    MarkNpcSpokenTo(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
}
