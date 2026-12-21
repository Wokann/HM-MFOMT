#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1238_FestivalEvent_ChickenFestival_PostTournamentDialogue_Duke.h"

void EventScript_1238_FestivalEvent_ChickenFestival_PostTournamentDialogue_Duke(void)
{
    if (HasMetNpc(ENTITY_DUKE) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DUKE);
    }
    SetEntityFacing(ENTITY_DUKE, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED) == FESTIVAL_PLAYER_ENTRY_NOT_SELECTED)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
        SetTalkNameplateCharacter(ENTITY_DUKE);
        ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PostTournamentDialogue_Duke_IGotTiredJustWatching);
    }
    else
    {
        if (VarGet(VAR_CHICKEN_FESTIVAL_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PostTournamentDialogue_Duke_ThatWasFantasticHowDidYou);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
            SetTalkNameplateCharacter(ENTITY_DUKE);
            ShowTalkMessage(gText_FestivalEvent_ChickenFestival_PostTournamentDialogue_Duke_MaybeYouShouldSpendMoreTime);
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_DUKE) == FALSE)
    {
        AddNpcFriendship(ENTITY_DUKE, 5);
    }
    MarkNpcSpokenTo(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
}
