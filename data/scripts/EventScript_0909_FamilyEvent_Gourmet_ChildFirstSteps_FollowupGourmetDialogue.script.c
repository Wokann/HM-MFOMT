#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0909_FamilyEvent_Gourmet_ChildFirstSteps_FollowupGourmetDialogue.h"

void EventScript_0909_FamilyEvent_Gourmet_ChildFirstSteps_FollowupGourmetDialogue(void)
{
    SetEntityFacing(ENTITY_GOURMET, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkHeartIndicator(ENTITY_GOURMET);
    ShowTalkMessage(gText_FamilyEvent_Gourmet_ChildFirstSteps_FollowupGourmetDialogue_GourmetOffersToCookForChild);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GOURMET);
    SetEntityFacing(ENTITY_GOURMET, FACING_LEFT);
}
