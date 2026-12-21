#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1201_FestivalEvent_CookingFestival_PostJudgingDialogue_Sasha.h"

void EventScript_1201_FestivalEvent_CookingFestival_PostJudgingDialogue_Sasha(void)
{
    if (HasMetNpc(ENTITY_SASHA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PostJudgingDialogue_Sasha);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_SASHA) == FALSE)
    {
        AddNpcFriendship(ENTITY_SASHA, 5);
    }
    SetEntityFacing(ENTITY_SASHA, FACING_UP);
    MarkNpcSpokenTo(ENTITY_SASHA);
}
