#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1361_FestivalEvent_SheepFestival_PostJudgingDialogue_Anna.h"

void EventScript_1361_FestivalEvent_SheepFestival_PostJudgingDialogue_Anna(void)
{
    if (HasMetNpc(ENTITY_ANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANNA);
    }
    SetEntityFacing(ENTITY_ANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_ANNA);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Anna_JustLookingAtSheepMakesMe);
    }
    else
    {
        if (VarGet(VAR_SHEEP_FESTIVAL_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Anna_CongratulationsIBetThatSheepOf);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_AFRAID);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_PostJudgingDialogue_Anna_AndIThoughtYourSheepWas);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ANNA) == FALSE)
    {
        AddNpcFriendship(ENTITY_ANNA, 5);
    }
    MarkNpcSpokenTo(ENTITY_ANNA);
    SetEntityFacing(ENTITY_ANNA, FACING_UP);
}
