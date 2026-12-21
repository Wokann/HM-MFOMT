#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1189_FestivalEvent_CookingFestival_PreJudgingDialogue_Ann.h"

void EventScript_1189_FestivalEvent_CookingFestival_PreJudgingDialogue_Ann(void)
{
    if (HasMetNpc(ENTITY_ANN) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PreJudgingDialogue_Ann);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_ANN) == FALSE)
    {
        AddNpcFriendship(ENTITY_ANN, 5);
    }
    SetEntityFacing(ENTITY_ANN, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_ANN);
}
