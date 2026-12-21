#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0978_RivalEvent_AnnAndCliff_02_BlueHeart_ChurchFriendshipRequest_FollowupCarterDialogue.h"

void EventScript_0978_RivalEvent_AnnAndCliff_02_BlueHeart_ChurchFriendshipRequest_FollowupCarterDialogue(void)
{
    SetEntityFacing(ENTITY_CARTER, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_RivalEvent_AnnAndCliff_02_BlueHeart_ChurchFriendshipRequest_FollowupCarterDialogue_CarterTrustsAnnToHelpCliff);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_CARTER);
}
