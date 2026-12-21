#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1010_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupGrayDialogue.h"

void EventScript_1010_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupGrayDialogue(void)
{
    if (HasMetNpc(ENTITY_GRAY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_GRAY);
    }
    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
    {
        SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_GRAY_WEDDING);
        SetTalkNameplateCharacter(ENTITY_GRAY);
        ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupGrayDialogue_GrayAnnouncesWeddingToMary);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_GRAY);
    }
    else
    {
        SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_GRAY_WEDDING);
        SetTalkNameplateCharacter(ENTITY_GRAY);
        ShowTalkMessage(gText_RivalMarriageEvent_MaryAndGray_05_Wedding_FollowupGrayDialogue_GrayInvitesPlayerToAttendIfFree);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
        MarkNpcSpokenTo(ENTITY_GRAY);
    }
}
