#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0949_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupLilliaDialogue.h"

void EventScript_0949_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupLilliaDialogue(void)
{
    if (HasMetNpc(ENTITY_LILLIA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_LILLIA);
    }
    if (WasNpcSpokenToJustNow(ENTITY_LILLIA) == FALSE)
    {
        SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupLilliaDialogue_LilliaReflectsOnRickGrowingUp);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_LILLIA, FACING_RIGHT);
        MarkNpcSpokenTo(ENTITY_LILLIA);
    }
    else
    {
        SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_RivalMarriageEvent_RickAndKaren_05_Wedding_FollowupLilliaDialogue_LilliaHopesRecoveryWillBringRodHome);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_LILLIA, FACING_RIGHT);
        MarkNpcSpokenTo(ENTITY_LILLIA);
    }
}
