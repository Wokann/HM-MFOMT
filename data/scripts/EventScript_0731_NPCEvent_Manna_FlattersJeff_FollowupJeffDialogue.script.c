#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0731_NPCEvent_Manna_FlattersJeff_FollowupJeffDialogue.h"

void EventScript_0731_NPCEvent_Manna_FlattersJeff_FollowupJeffDialogue(void)
{
    SetEntityFacing(ENTITY_JEFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_JEFF);
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffAdmiresMannasFlattery);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_JEFF);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    return;
}
