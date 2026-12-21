#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0988_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupCliffDialogue.h"

void EventScript_0988_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupCliffDialogue(void)
{
    if (HasMetNpc(ENTITY_CLIFF) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_CLIFF);
    }
    if (WasNpcSpokenToJustNow(ENTITY_CLIFF) == FALSE)
    {
        SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_WEDDING);
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupCliffDialogue_CliffSaysHeIsMarryingAnn);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_CLIFF);
    }
    else
    {
        SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_WEDDING);
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupCliffDialogue_CliffSaysHeWillStayInTownWithHisFamily);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_CLIFF, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_CLIFF);
    }
}
