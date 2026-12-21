#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0687_FamilyEvent_Gray_ChildFirstSteps_FollowupGrayDialogue.h"

void EventScript_0687_FamilyEvent_Gray_ChildFirstSteps_FollowupGrayDialogue(void)
{
    SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FamilyEvent_Gray_ChildFirstSteps_FollowupGrayDialogue_GrayPlansToSurpriseSaibara);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GRAY);
    SetEntityFacing(ENTITY_GRAY, FACING_LEFT);
}
