#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0711_NPCEvent_Lillia_ReadsRodsLetter_FollowupLilliaDialogue.h"

void EventScript_0711_NPCEvent_Lillia_ReadsRodsLetter_FollowupLilliaDialogue(void)
{
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Lillia_ReadsRodsLetter_LilliaRemainsHappyAfterLetter);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    return;
}
