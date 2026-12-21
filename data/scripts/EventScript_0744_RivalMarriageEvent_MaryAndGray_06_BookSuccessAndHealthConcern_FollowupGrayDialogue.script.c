#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0744_RivalMarriageEvent_MaryAndGray_06_BookSuccessAndHealthConcern_FollowupGrayDialogue.h"

void EventScript_0744_RivalMarriageEvent_MaryAndGray_06_BookSuccessAndHealthConcern_FollowupGrayDialogue(void)
{
    SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
    ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_06_BookSuccessAndHealthConcern_FollowupGrayDialogue_GrayHidesEmbarrassment);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GRAY);
    SetEntityFacing(ENTITY_GRAY, FACING_LEFT);
    return;
}
