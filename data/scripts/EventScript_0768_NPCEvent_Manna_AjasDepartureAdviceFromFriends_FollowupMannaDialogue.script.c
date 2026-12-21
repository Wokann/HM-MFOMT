#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0768_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupMannaDialogue.h"

void EventScript_0768_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupMannaDialogue(void)
{
    if (HasMetNpc(ENTITY_MANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    if (VarGet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        if (WasNpcSpokenToJustNow(ENTITY_MANNA) == FALSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_Manna_Followup_MannaAppreciatesHerFriends);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_Manna_Followup_MannaHopesAjaReturnsHome);
        }
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_MANNA);
        SetEntityFacing(ENTITY_MANNA, FACING_UP);
    }
}
