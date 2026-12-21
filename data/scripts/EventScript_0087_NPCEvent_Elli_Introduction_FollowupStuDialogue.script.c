#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0087_NPCEvent_Elli_Introduction_FollowupStuDialogue.h"

void EventScript_0087_NPCEvent_Elli_Introduction_FollowupStuDialogue(void)
{
    if (VarGet(VAR_ELLI_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Elli_Introduction_FollowupStuDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_ELLI);
}
