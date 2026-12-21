#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1240_FestivalEvent_ChickenFestival_PostTournamentDialogue_Barley.h"

void EventScript_1240_FestivalEvent_ChickenFestival_PostTournamentDialogue_Barley(void)
{
    if (HasMetNpc(ENTITY_BARLEY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_BARLEY);
    }
    SetEntityFacing(ENTITY_BARLEY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PostTournamentDialogue_Barley_HmmmThatWasAGreatMatch);
    }
    else
    {
        if (VarGet(VAR_CHICKEN_FESTIVAL_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PostTournamentDialogue_Barley_GoodJobItWasFunTo);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PostTournamentDialogue_Barley_IsYourChickenOK);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
    {
        AddNpcFriendship(ENTITY_BARLEY, 5);
    }
    MarkNpcSpokenTo(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
}
