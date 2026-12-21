#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0761_NPCEvent_Jeff_WonOffersToBuyPainting_FollowupSashaDialogue.h"

void EventScript_0761_NPCEvent_Jeff_WonOffersToBuyPainting_FollowupSashaDialogue(void)
{
    if (VarGet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        SetEntityFacing(ENTITY_SASHA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_SASHA);
        ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_FollowupSashaDialogue_SashaPraisesJeffsPaintingTalent);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_SASHA);
        SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
    }
}
