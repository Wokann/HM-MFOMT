#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0752_NPCEvent_Ellen_WhiteFlowerLegend_FollowupEllenDialogue.h"

void EventScript_0752_NPCEvent_Ellen_WhiteFlowerLegend_FollowupEllenDialogue(void)
{
    if (VarGet(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ELLEN);
        ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_FollowupEllenDialogue_EllenWantsToSeeFlowerBeforeSheDies);
        SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Ellen_WhiteFlowerLegend_FollowupEllenDialogue_EllenAcceptsHerWishMayNotComeTrue);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_ELLEN);
    }
}
