#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1029_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupStuDialogue.h"

void EventScript_1029_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupStuDialogue(void)
{
    if (HasMetNpc(ENTITY_STU) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_STU);
    }
    if (WasNpcSpokenToJustNow(ENTITY_STU) == FALSE)
    {
        SetEntityFacing(ENTITY_STU, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
        SetTalkNameplateCharacter(ENTITY_STU);
        ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupStuDialogue_StuPraisesEllisWeddingAppearance);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_STU, FACING_LEFT);
        MarkNpcSpokenTo(ENTITY_STU);
    }
    else
    {
        SetEntityFacing(ENTITY_STU, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
        SetTalkNameplateCharacter(ENTITY_STU);
        ShowTalkMessage(gText_RivalMarriageEvent_ElliAndDoctor_05_Wedding_FollowupStuDialogue_StuExpectsDoctorToBeSurprisedByEllisCooking);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_STU, FACING_LEFT);
        MarkNpcSpokenTo(ENTITY_STU);
    }
}
