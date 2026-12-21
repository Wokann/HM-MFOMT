#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1007_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupMaryDialogue.h"

void EventScript_1007_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupMaryDialogue(void)
{
    if (HasMetNpc(ENTITY_MARY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MARY);
    }
    if (WasNpcSpokenToJustNow(ENTITY_MARY) == FALSE)
    {
        SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MARY_WEDDING);
        SetTalkNameplateCharacter(ENTITY_MARY);
        ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupMaryDialogue_MaryDescribesGrayAsBluntAndHonestUnlikeAnyoneSheKnew);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_MARY, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_MARY);
    }
    else
    {
        SetEntityFacing(ENTITY_MARY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MARY_WEDDING);
        SetTalkNameplateCharacter(ENTITY_MARY);
        ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupMaryDialogue_MaryValuesGraysGentlenessAndWasHappyHeProposed);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_MARY, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_MARY);
    }
}
