#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0766_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupSashaDialogue.h"

void EventScript_0766_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupSashaDialogue(void)
{
    if (HasMetNpc(ENTITY_SASHA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_SASHA);
    }
    if (VarGet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        if (WasNpcSpokenToJustNow(ENTITY_SASHA) == FALSE)
        {
            SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_Sasha_Followup_AjaLeftAfterArgumentWithDuke);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_Sasha_Followup_SashaPlansToCallAja);
        }
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_SASHA);
        SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    }
}
