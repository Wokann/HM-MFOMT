#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0814_NPCEvent_Zack_VisitsSickLillia_FollowupLilliaDialogue.h"

void EventScript_0814_NPCEvent_Zack_VisitsSickLillia_FollowupLilliaDialogue(void)
{
    SetEntityFacing(ENTITY_LILLIA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    if (WasNpcSpokenToJustNow(ENTITY_LILLIA) == FALSE)
    {
        ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_FollowupLilliaDialogue_LilliaWondersWhyZackLookedSad);
    }
    else
    {
        ShowTalkMessage(gText_NPCEvent_Zack_VisitsSickLillia_FollowupLilliaDialogue_LilliaWondersWhyZackIsNervousAroundHer);
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_LILLIA);
    SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
    return;
}
