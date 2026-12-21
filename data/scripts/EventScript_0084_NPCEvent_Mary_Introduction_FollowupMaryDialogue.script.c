#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0084_NPCEvent_Mary_Introduction_FollowupMaryDialogue.h"

void EventScript_0084_NPCEvent_Mary_Introduction_FollowupMaryDialogue(void)
{
    if (VarGet(VAR_MARY_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Mary_Introduction_FollowupMaryDialogue);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MARY, FACING_LEFT);
    MarkNpcSpokenTo(ENTITY_MARY);
}
