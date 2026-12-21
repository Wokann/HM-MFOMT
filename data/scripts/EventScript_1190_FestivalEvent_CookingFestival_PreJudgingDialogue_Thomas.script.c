#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1190_FestivalEvent_CookingFestival_PreJudgingDialogue_Thomas.h"

void EventScript_1190_FestivalEvent_CookingFestival_PreJudgingDialogue_Thomas(void)
{
    if (HasMetNpc(ENTITY_THOMAS) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_THOMAS);
    }
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_PreJudgingDialogue_Thomas);
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_THOMAS) == FALSE)
    {
        AddNpcFriendship(ENTITY_THOMAS, 5);
    }
    SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_THOMAS);
}
