#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0077_NPCEvent_Karen_Introduction_FollowupJeffDialogue.h"

void EventScript_0077_NPCEvent_Karen_Introduction_FollowupJeffDialogue(void)
{
    if (VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_JEFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Karen_Introduction_FollowupJeffDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_JEFF);
}
