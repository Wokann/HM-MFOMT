#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0732_NPCEvent_Manna_FlattersJeff_FollowupMannaDialogue.h"

void EventScript_0732_NPCEvent_Manna_FlattersJeff_FollowupMannaDialogue(void)
{
    SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_MANNA);
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaRevealsJeffWasEasyToManipulate);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_MANNA);
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    return;
}
