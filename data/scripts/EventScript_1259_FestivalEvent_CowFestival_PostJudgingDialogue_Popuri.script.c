#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1259_FestivalEvent_CowFestival_PostJudgingDialogue_Popuri.h"

void EventScript_1259_FestivalEvent_CowFestival_PostJudgingDialogue_Popuri(void)
{
    int var_0;
    var_0 = GetContestAnimalIndex(ANIMAL_KIND_COW);
    SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_COW, var_0);
    if (HasMetNpc(ENTITY_POPURI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Popuri_NoPlayerEntryComment);
    }
    else
    {
        if (VarGet(VAR_COW_FESTIVAL_PLAYER_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Popuri_CongratulatesPlayerVictory);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Popuri_ConsolesPlayerOverSelectedCowLoss);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_POPURI) == FALSE)
    {
        AddNpcFriendship(ENTITY_POPURI, 5);
    }
    MarkNpcSpokenTo(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
}
