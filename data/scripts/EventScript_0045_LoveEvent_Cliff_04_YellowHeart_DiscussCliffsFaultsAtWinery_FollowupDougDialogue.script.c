#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0045_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery_FollowupDougDialogue.h"

void EventScript_0045_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery_FollowupDougDialogue(void)
{
    if (VarGet(VAR_CLIFF_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
    }
    if (VarGet(VAR_CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_STATE) == CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_ASK_CARE_FOR_ANN)
    {
        SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery_FollowupDougDialogue_AnnCareStateDougAsksPlayerToCareForAnn);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DOUG, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
    else
    {
        SetEntityFacing(ENTITY_DOUG, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
        SetTalkNameplateCharacter(ENTITY_DOUG);
        ShowTalkMessage(gText_LoveEvent_Cliff_04_YellowHeart_DiscussCliffsFaultsAtWinery_FollowupDougDialogue_NormalStateDougOffersMeal);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_DOUG, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_DOUG);
    }
}
