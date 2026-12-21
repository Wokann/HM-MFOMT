#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0675_FamilyEvent_Kai_ChildFirstSteps_FollowupKaiDialogue.h"

void EventScript_0675_FamilyEvent_Kai_ChildFirstSteps_FollowupKaiDialogue(void)
{
    SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_FamilyEvent_Kai_ChildFirstSteps_FollowupKaiDialogue_KaiPlansFamilyBeachVisit);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_KAI);
    SetEntityFacing(ENTITY_KAI, FACING_LEFT);
}
