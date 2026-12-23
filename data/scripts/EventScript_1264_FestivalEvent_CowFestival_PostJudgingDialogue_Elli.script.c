#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1264_FestivalEvent_CowFestival_PostJudgingDialogue_Elli.h"

void EventScript_1264_FestivalEvent_CowFestival_PostJudgingDialogue_Elli(void)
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
        SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
        ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Elli_StuCausesTroubleNoMatterWhere);
    }
    else
    {
        if (VarGet(VAR_COW_FESTIVAL_PLAYER_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Elli_CongratulationsItsBecauseYouTreatYour);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_CowFestival_PostJudgingDialogue_Elli_IfYouGiveYourAnimalsMore);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ELLI) == FALSE)
    {
        AddNpcFriendship(ENTITY_ELLI, 5);
    }
    MarkNpcSpokenTo(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
}
