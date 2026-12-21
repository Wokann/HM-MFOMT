#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0767_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupAnnaDialogue.h"

void EventScript_0767_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupAnnaDialogue(void)
{
    if (HasMetNpc(ENTITY_ANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_ANNA);
    }
    if (VarGet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_ANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        if (WasNpcSpokenToJustNow(ENTITY_ANNA) == FALSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_Anna_Followup_AnnaUnderstandsAjasDifficultAge);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_ANNA_AFRAID);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_Anna_Followup_AnnaUnderstandsMannasLongingAsAMother);
        }
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ANNA);
        SetEntityFacing(ENTITY_ANNA, FACING_LEFT);
    }
}
