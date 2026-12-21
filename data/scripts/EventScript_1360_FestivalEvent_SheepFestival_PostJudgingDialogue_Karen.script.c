#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1360_FestivalEvent_SheepFestival_PostJudgingDialogue_Karen.h"

void EventScript_1360_FestivalEvent_SheepFestival_PostJudgingDialogue_Karen(void)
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
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Karen_SheepAreSoCute);
    }
    else
    {
        if (VarGet(VAR_SHEEP_FESTIVAL_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Karen_CongratulationsItsAllTheAttentionYou);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Karen_DontGetTooSadJustWork);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_KAREN) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAREN, 5);
    }
    MarkNpcSpokenTo(ENTITY_KAREN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
}
