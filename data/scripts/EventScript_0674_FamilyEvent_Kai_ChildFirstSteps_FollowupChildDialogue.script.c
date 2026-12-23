#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0674_FamilyEvent_Kai_ChildFirstSteps_FollowupChildDialogue.h"

void EventScript_0674_FamilyEvent_Kai_ChildFirstSteps_FollowupChildDialogue(void)
{
    SetEntityFacing(ENTITY_CHILD, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CHILD);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_FollowupChildDialogue_ChildCallsPlayerMama);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_CHILD);
    SetEntityFacing(ENTITY_CHILD, FACING_RIGHT);
}
