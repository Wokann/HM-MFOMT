#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0812_NPCEvent_GotzAndHarris_PatrolDiscussion_FollowupGotzDialogue.h"

void EventScript_0812_NPCEvent_GotzAndHarris_PatrolDiscussion_FollowupGotzDialogue(void)
{
    SetEntityFacing(ENTITY_GOTZ, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOTZ);
    if (WasNpcSpokenToJustNow(ENTITY_GOTZ) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
        ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_FollowupGotzDialogue_GotzWarnsPlayerToBeCarefulOnMountain);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_GOTZ_AFRAID);
        ShowTalkMessage(gText_NPCEvent_GotzAndHarris_PatrolDiscussion_FollowupGotzDialogue_GotzFallsSilentRememberingFamily);
    }
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GOTZ);
    SetEntityFacing(ENTITY_GOTZ, FACING_LEFT);
    return;
}
