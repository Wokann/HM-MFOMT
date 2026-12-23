#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1267_FestivalEvent_CowFestival_PostJudgingDialogue_May.h"

void EventScript_1267_FestivalEvent_CowFestival_PostJudgingDialogue_May(void)
{
    if (HasMetNpc(ENTITY_MAY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MAY);
    }
    SetEntityFacing(ENTITY_MAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_MAY);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_May_ILikeCowsBecauseTheyreSo);
    }
    else
    {
        if (VarGet(VAR_COW_FESTIVAL_PLAYER_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MAY);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_May_ImSoHappyForYou);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MAY_AFRAID);
            SetTalkNameplateCharacter(ENTITY_MAY);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_May_ImSorryIThoughtYourCow);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_MAY) == FALSE)
    {
        AddNpcFriendship(ENTITY_MAY, 5);
    }
    MarkNpcSpokenTo(ENTITY_MAY);
    SetEntityFacing(ENTITY_MAY, FACING_LEFT);
}
