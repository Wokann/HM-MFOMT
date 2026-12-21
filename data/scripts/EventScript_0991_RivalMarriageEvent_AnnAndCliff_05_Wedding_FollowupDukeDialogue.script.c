#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0991_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDukeDialogue.h"

void EventScript_0991_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDukeDialogue(void)
{
    if (HasMetNpc(ENTITY_DUKE) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DUKE);
    }
    if (WasNpcSpokenToJustNow(ENTITY_DUKE) == FALSE)
    {
        SetEntityFacing(ENTITY_DUKE, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DUKE);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDukeDialogue_DukeRegardsCliffAsHisOwnSon);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
        MarkNpcSpokenTo(ENTITY_DUKE);
    }
    else
    {
        SetEntityFacing(ENTITY_DUKE, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DUKE);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDukeDialogue_DukeApprovesAnnAndRespectsDoug);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
        MarkNpcSpokenTo(ENTITY_DUKE);
    }
}
