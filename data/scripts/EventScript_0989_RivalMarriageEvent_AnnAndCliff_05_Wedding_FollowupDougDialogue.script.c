#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0989_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDougDialogue.h"

void EventScript_0989_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDougDialogue(void)
{
    if (HasMetNpc(ENTITY_DOUG) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    if (WasNpcSpokenToJustNow(ENTITY_DOUG) == FALSE)
    {
        SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDougDialogue_DougFeelsLonelyAfterAnnMarries);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DOUG, FACING_LEFT);
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    else
    {
        SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupDougDialogue_DougIsGladAnnWillRemainNearby);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DOUG, FACING_LEFT);
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
}
