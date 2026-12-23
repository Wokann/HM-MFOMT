#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1262_FestivalEvent_CowFestival_PostJudgingDialogue_Mary.h"

void EventScript_1262_FestivalEvent_CowFestival_PostJudgingDialogue_Mary(void)
{
    if (HasMetNpc(ENTITY_MARY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MARY);
    }
    SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_MARY);
    if (VarGet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Mary_CowsLoveBeingBrushedYouKnow);
    }
    else
    {
        if (VarGet(VAR_COW_FESTIVAL_PLAYER_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Mary_CongratulationsOnWinning);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Mary_DontBeHardOnYourselfAll);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MARY) == FALSE)
    {
        AddNpcFriendship(ENTITY_MARY, 5);
    }
    MarkNpcSpokenTo(ENTITY_MARY);
    SetEntityFacing(ENTITY_MARY, FACING_LEFT);
}
