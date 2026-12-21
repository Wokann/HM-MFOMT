#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0683_FamilyEvent_Rick_ChildFirstSteps_FollowupRickDialogue.h"

void EventScript_0683_FamilyEvent_Rick_ChildFirstSteps_FollowupRickDialogue(void)
{
    SetEntityFacing(ENTITY_RICK, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_FamilyEvent_Rick_ChildFirstSteps_FollowupRickDialogue_RickPlansToShowChildTheChickens);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_LEFT);
}
