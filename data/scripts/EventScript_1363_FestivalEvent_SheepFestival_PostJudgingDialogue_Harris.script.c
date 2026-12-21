#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1363_FestivalEvent_SheepFestival_PostJudgingDialogue_Harris.h"

void EventScript_1363_FestivalEvent_SheepFestival_PostJudgingDialogue_Harris(void)
{
    if (HasMetNpc(ENTITY_HARRIS) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_HARRIS);
    }
    SetEntityFacing(ENTITY_HARRIS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_HARRIS);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Harris_AllTheSheepHereSeemSo);
    }
    else
    {
        if (VarGet(VAR_SHEEP_FESTIVAL_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Harris_WinningIsSuchAGreatAccomplishment);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Harris_AllTheSheepThisYearHave);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_HARRIS) == FALSE)
    {
        AddNpcFriendship(ENTITY_HARRIS, 5);
    }
    MarkNpcSpokenTo(ENTITY_HARRIS);
    SetEntityFacing(ENTITY_HARRIS, FACING_DOWN);
}
