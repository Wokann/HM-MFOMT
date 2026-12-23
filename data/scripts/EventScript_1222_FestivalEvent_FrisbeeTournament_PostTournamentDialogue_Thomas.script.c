#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1222_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Thomas.h"

void EventScript_1222_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Thomas(void)
{
    if (HasMetNpc(ENTITY_THOMAS) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_THOMAS);
    }
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    if (VarGet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_SELECTED)
    {
        if (VarGet(VAR_FRISBEE_TOURNAMENT_RESULT) == FESTIVAL_CONTEST_RESULT_NOT_WON)
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Thomas_BetterLuckNextTimeDogWas);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Thomas_CongratulationsPlayerIThoughtYoudWin);
        }
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Thomas_ThatWasFunThisIsMy);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_THOMAS) == FALSE)
    {
        AddNpcFriendship(ENTITY_THOMAS, 5);
    }
    MarkNpcSpokenTo(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
}
