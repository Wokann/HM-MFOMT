#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1220_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Jeff.h"

void EventScript_1220_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Jeff(void)
{
    if (HasMetNpc(ENTITY_JEFF) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_JEFF);
    }
    SetEntityFacing(ENTITY_JEFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    if (VarGet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_SELECTED)
    {
        if (VarGet(VAR_FRISBEE_TOURNAMENT_RESULT) == FESTIVAL_CONTEST_RESULT_NOT_WON)
        {
            SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Jeff_YouDidAGreatJobI);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Jeff_CongratulationsYouAndDogWereFantastic);
        }
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
        SetTalkNameplateCharacter(ENTITY_JEFF);
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_PostTournamentDialogue_Jeff_JeffPraisesDogs);
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_JEFF) == FALSE)
    {
        AddNpcFriendship(ENTITY_JEFF, 5);
    }
    MarkNpcSpokenTo(ENTITY_JEFF);
    SetEntityFacing(ENTITY_JEFF, FACING_RIGHT);
}
