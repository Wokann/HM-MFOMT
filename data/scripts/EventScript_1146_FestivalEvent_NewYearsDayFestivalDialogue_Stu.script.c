#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1146_FestivalEvent_NewYearsDayFestivalDialogue_Stu.h"

void EventScript_1146_FestivalEvent_NewYearsDayFestivalDialogue_Stu(void)
{
    if (HasMetNpc(ENTITY_STU) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_STU);
    }
    SetEntityFacing(ENTITY_STU, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_FestivalEvent_NewYearsDayFestivalDialogue_Stu);
    ClearTalkPortrait();
    CloseTalkWindow();
    if (WasNpcSpokenToToday(ENTITY_STU) == FALSE)
    {
        AddNpcFriendship(ENTITY_STU, 5);
    }
    MarkNpcSpokenTo(ENTITY_STU);
    SetEntityFacing(ENTITY_STU, FACING_RIGHT);
}
