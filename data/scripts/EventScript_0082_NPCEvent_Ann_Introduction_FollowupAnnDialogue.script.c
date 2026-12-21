#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0082_NPCEvent_Ann_Introduction_FollowupAnnDialogue.h"

void EventScript_0082_NPCEvent_Ann_Introduction_FollowupAnnDialogue(void)
{
    if (VarGet(VAR_ANN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_Ann_Introduction_FollowupAnnDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ANN, FACING_RIGHT);
    MarkNpcSpokenTo(ENTITY_ANN);
}
