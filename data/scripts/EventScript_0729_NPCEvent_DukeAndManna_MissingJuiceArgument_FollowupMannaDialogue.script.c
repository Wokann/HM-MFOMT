#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0729_NPCEvent_DukeAndManna_MissingJuiceArgument_FollowupMannaDialogue.h"

void EventScript_0729_NPCEvent_DukeAndManna_MissingJuiceArgument_FollowupMannaDialogue(void)
{
    SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_MANNA);
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    ShowTalkMessage(gText_NPCEvent_DukeAndManna_MissingJuiceArgument_MannaApologizesForArgumentBeforePlayer);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_MANNA);
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    return;
}
