#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0678_FamilyEvent_Cliff_ChildFirstSteps_FollowupCliffDialogue.h"

void EventScript_0678_FamilyEvent_Cliff_ChildFirstSteps_FollowupCliffDialogue(void)
{
    SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FamilyEvent_Cliff_ChildFirstSteps_FollowupCliffDialogue_CliffPlansFamilyWineryVisit);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_CLIFF);
    SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
}
